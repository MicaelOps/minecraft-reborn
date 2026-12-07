#ifndef NETWORK_H
#define NETWORK_H

#include "network/datavars_processor.h"
#include "network/memorypool_allocator.h"

#include "network/network_data.h"
#include "utils/statuscode.h"
#include "utils/utils.h"

#include <cstring>
#include <exception>
#include <string_view>
#include <thread>
#include <unordered_set>

// Hack: Avoid including liburing header.
struct io_uring;

namespace Minecraft {

namespace Network {

class NetworkCore {
public:

    using ReadPacketFn = StatusCode (*) (PacketDecoder& packet, ConnectionContext* context, NetworkCore* networkCore, bool nameLookup);

    class NetworkException : public std::exception {

    public:
        NetworkException(std::string_view message);

        std::string_view m_message;

        virtual const char* what() const noexcept override;
    };

    struct NetworkSettings {
        std::string_view name;
        int port, poolsize;
    };

    explicit NetworkCore(ReadPacketFn readFn) : m_readPacketFn(readFn) {}

    template<typename P>
    StatusCode SendPacket(P& packet, ConnectionContext* context, bool isQueued=false) {

        if (!context) 
            return STATUS_CODE_FAILURE;

        ConnectionContext* sendCtx;

        if (!m_pool.AcquireContext(sendCtx)) {
            LogMessage(LOG_TYPE_ERROR, "Unable to acquire send context");
            return STATUS_CODE_FAILURE;
        }

        sendCtx->fd = context->fd;
    
        // TODO: Allow custom size buffers.
        PacketEncoder encoder{sendCtx->data, sendCtx->size};

        // Insert packet ID.
        encoder.EncodeVarInt(packet.id);
        
        RETURN_IF_MESSAGE(packet.Encode(packet, encoder), "Unable to encode packet");
        
        // Insert Length of the packet at the beginning.
        encoder.FinishFrame();

        return SendPacket(encoder, sendCtx, isQueued);
    }

    StatusCode Start(NetworkCore::NetworkSettings settings);

private:

    StatusCode SendReceive(ConnectionContext* context);
    StatusCode SendPacket(PacketEncoder& encoder, ConnectionContext* context, bool isQueued=false);

    void NetworkWorker(int listen_fd);

    ReadPacketFn m_readPacketFn;

    MemoryPool<ConnectionContext, 256> m_pool;
    
    io_uring* m_ring{nullptr};
    std::unordered_set<int> m_connections;
    std::jthread m_worker;

};

template<typename Version>
class NetworkManager {
public:
    NetworkManager(NetworkCore::NetworkSettings settings) : m_networkCore(&NetworkManager<Version>::CallPacket) {
        THROW_IF_MESSAGE(m_networkCore.Start(settings), "Failed to load network");
    }

    static StatusCode CallPacket(PacketDecoder& packetDecoder, ConnectionContext* context, NetworkCore* networkCore, bool nameLookup) {

        const auto packetID = packetDecoder.readVarInt();

        DEBUG_ONLY(LogMessage(LOG_TYPE_INFO,  "Packet with id {} arrived. Name lookup: {}", packetID, nameLookup));

        // TODO: Cache the protocol version to allow multi version.
        const auto* pPacket = nameLookup ? Version::Find(context->expectedPacket, packetID, Version::VERSION) : Version::Find(packetID, Version::VERSION);

        if (!pPacket) {
            DEBUG_ONLY(LogMessage(LOG_TYPE_INFO,  "Unable to find packet"));
            return STATUS_CODE_NOT_FOUND;
        }

        DEBUG_ONLY(LogMessage(LOG_TYPE_INFO,  "Processing packet {},", static_cast<int>(pPacket->m_name)));

        return pPacket->m_handleFn(context, packetDecoder, networkCore);
    }

    const NetworkCore &GetCore() const {
        return m_networkCore;
    }

private:
    NetworkCore m_networkCore;
};

//-----------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------

inline NetworkCore::NetworkException::NetworkException(std::string_view message) :
m_message(message)
{
}

//-----------------------------------------------------------------------------------------

inline const char* NetworkCore::NetworkException::what() const noexcept {
    return m_message.data();
}

}

}
#endif