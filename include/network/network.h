
#ifndef NETWORK_H
#define NETWORK_H

#include "network/datavars_processor.h"
#include "network/memorypool_allocator.h"

#include "network/network_data.h"
#include "network/packet/packet.h"
#include "utils/statuscode.h"
#include "utils/utils.h"

#include <exception>
#include <string_view>
#include <thread>
#include <unordered_set>

// Hack: Avoid including liburing header.
struct io_uring;

namespace Minecraft {

namespace Network {

/**
 * @brief Provides core networking functionality.
 *
 * Handles network initialization, packet transmission, packet reception,
 * connection management and worker thread execution.
 */
class NetworkCore {
public:

    /**
     * @brief Callback function used to process incoming packets.
     *
     * @param packet Reference to the packet decoder.
     * @param context Pointer to the connection context.
     * @param networkCore Pointer to the network core instance.
     * @param nameLookup Whether packet lookup should use the expected packet state.
     *
     * @return Status code indicating the result of packet processing.
     */
    using ReadPacketFn = StatusCode (*)(
        PacketDecoder& packet,
        ConnectionContext* context,
        NetworkCore* networkCore,
        bool nameLookup
    );

    /**
     * @brief Exception thrown when a network operation fails.
     *
     * Extends std::exception with a custom error message.
     */
    class NetworkException : public std::exception {
    public:

        /**
         * @brief Constructs a NetworkException.
         *
         * @param message Error message associated with the exception.
         */
        NetworkException(std::string message);

        /** @brief Error message associated with the exception. */
        std::string_view m_message;

        /**
         * @brief Retrieves the exception message.
         *
         * @return Null-terminated error message.
         */
        virtual const char* what() const noexcept override;
    };

    /**
     * @brief Contains network configuration settings.
     *
     * Stores the server name, listening port and network pool size.
     */
    struct NetworkSettings {

        /** @brief Server hostname or network name. */
        std::string_view hostname;

        /** @brief Listening port and connection pool size. */
        int port, poolsize;

        bool isOnlineMode;
    };

    /**
     * @brief Constructs a NetworkCore instance.
     *
     * @param readFn Callback invoked when an incoming packet needs processing.
     */
    explicit NetworkCore(ReadPacketFn readFn)
        : m_readPacketFn(readFn) {}

    template<typename P>
    StatusCode SendPacket(P& packet, Connection* userConnection, bool isQueued = false);

    /**
     * @brief Starts the network core.
     *
     * Initializes networking using the supplied settings.
     *
     * @param settings Network configuration settings.
     *networkCore
     * @return Status code indicating whether initialization succeeded.
     */
    StatusCode Start(NetworkCore::NetworkSettings settings);

private:

    /**
     * @brief Handles sending and receiving data for a connection.
     *
     * @param context Connection context to process.
     * @param newCOntext If this is a new context that needs to be tracked or an already pre existing.
     *
     * @return Status code indicating the result of the operation.
     */
    StatusCode SendReceive(ConnectionContext* context, bool newContext = false);

    /**
     * @brief Sends an encoded packet.
     *
     * @param encoder Packet encoder containing the serialized packet.
     * @param context Connection context used for transmission.
     * @param isQueued Whether transmission should be queued.
     *
     * @return Status code indicating the result of the operation.
     */
    StatusCode SendPacket(
        PacketEncoder& encoder,
        ConnectionContext* context,
        bool isQueued = false
    );

    /**
     * @brief Executes the network worker.
     *
     * Handles network events for the listening socket.
     *
     * @param listen_fd Listening socket file descriptor.
     */
    void NetworkWorker(int listen_fd);

    /** @brief Callback used to process incoming packets. */
    ReadPacketFn m_readPacketFn;

    /** @brief Memory pool used to allocate connection contexts. */
    MemoryPool<ConnectionContext, 256> m_pool;

    /** @brief Pointer to the liburing instance. */
    io_uring* m_ring{nullptr};

    /** @brief Set of currently tracked connection file descriptors. */
    std::unordered_set<int> m_connections;

    /** @brief Network worker thread. */
    std::jthread m_worker;
};

/**
 * @brief Manages networking for a specific Minecraft protocol version.
 *
 * Provides version-specific packet lookup and dispatching while
 * delegating network operations to NetworkCore.
 *
 * @tparam Version Protocol version providing packet definitions and lookup.
 */
template<typename Version>
class NetworkManager {
public:

    NetworkManager()
        : m_networkCore(&NetworkManager<Version>::CallPacket) {}

    /**
     * @brief Dispatches an incoming packet to its registered handler.
     *
     * Reads the packet ID, searches for its corresponding packet
     * definition and invokes the registered packet handler.
     *
     * @param packetDecoder Decoder containing the incoming packet.S::Ins
     * @param context Connection context associated with the packet.
     * @param networkCore Network core responsible for networking.
     * @param nameLookup Whether to perform state-specific packet lookup.
     *
     * @return Status code indicating the result of packet dispatching.
     */
    static StatusCode CallPacket(PacketDecoder& packetDecoder, ConnectionContext* context, NetworkCore* networkCore, bool nameLookup) {

        if(!packetDecoder.ok()) {
            DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "Broken decoder arrived at CallPacket."));
            return STATUS_CODE_BROKEN_DECODER;   
        }

        const auto packetID = packetDecoder.readVarInt();

        DEBUG_ONLY(LogMessage(LOG_TYPE_INFO,
            "Packet with id {} arrived. Name lookup: {} Connection Status: {}",
            packetID, nameLookup, static_cast<int>(context->m_userConnection->m_status)));

        // TODO: Cache the protocol version to allow multi version.
        const Packet* pPacket;

        RETURN_IF_MESSAGE(Version::PacketList::FindPacketById(static_cast<uint8_t>(context->m_userConnection->m_status), packetID, PacketDirection::INBOUND, pPacket), "Unable to perform packet lookup");

        if (!pPacket) {
            DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "Unable to find packet"));
            return STATUS_CODE_NOT_FOUND;
        }

        if(nameLookup && pPacket->m_name != context->m_userConnection->m_expectedPacket){
            DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "Received unexpected packet."));
            return STATUS_CODE_INVALID_PACKET;
        }

        DEBUG_ONLY(LogMessage(LOG_TYPE_INFO,
            "Processing packet {},",
            static_cast<int>(pPacket->m_name)));

        return pPacket->m_handleFn(context, packetDecoder, networkCore);
    }

    /**
     * @brief Retrieves the underlying network core.
     *
     * @return Constant reference to the NetworkCore instance.
     */
    inline NetworkCore& GetCore() {
        return m_networkCore;
    }

private:

    /** @brief Network core managed by this instance. */
    NetworkCore m_networkCore;
};


template<typename P>
inline StatusCode NetworkCore::SendPacket(P& packet, Connection* userConnection, bool isQueued) {

    ConnectionContext* sendCtx;

    if (!m_pool.AcquireContext(sendCtx)) {
        LogMessage(LOG_TYPE_ERROR, "Unable to acquire send context");
        return STATUS_CODE_FAILURE;
    }

    sendCtx->m_userConnection = userConnection;

    // TODO: Allow custom size buffers.
    PacketEncoder encoder{sendCtx->data, sendCtx->originalSize};

    // Insert packet ID.
    encoder.EncodeVarInt(packet.id);

    RETURN_IF_MESSAGE(packet.Encode(encoder), "Unable to encode packet");

    // Insert Length of the packet at the beginning.
    encoder.FinishFrame();

    return SendPacket(encoder, sendCtx, isQueued);
}

//-----------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------

/**
 * @brief Constructs a NetworkException.
 *
 * @param message Error message associated with the exception.
 */
inline NetworkCore::NetworkException::NetworkException(std::string message)
    : m_message(message)
{
}

//-----------------------------------------------------------------------------------------

/**
 * @brief Retrieves the exception message.
 *
 * @return Null-terminated exception message.
 */
inline const char* NetworkCore::NetworkException::what() const noexcept {
    return m_message.data();
}

}

}

#endif // NETWORK_H
