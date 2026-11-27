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
    StatusCode SendPacket(P& packet, ConnectionContext* context = nullptr, bool setTag = true) {

        ConnectionContext* contextToSend;

        if(context) {
            context->doNotRecycle = true;
            memset(context->data, 0, context->size);
            contextToSend = context;

        } else {
            if(!m_pool.AcquireContext(contextToSend)) {
                Utils::LogMessage(Utils::LOG_TYPE_ERROR, "Unable to acquire context to send.");
                return STATUS_CODE_FAILURE;
            }
        }

        PacketEncoder encoder{contextToSend->data, contextToSend->size};

        // Insert packet ID.
        encoder.EncodeVarInt(packet.id);
        
        RETURN_IF_MESSAGE(packet.Encode(packet, encoder), "Unable to encode packet");
        
        // Insert Length of the packet at the beginning.
        encoder.FinishFrame();
        encoder.EncodeByte(0);
        return SendPacket(encoder, contextToSend, context->fd, setTag);
    }

    StatusCode Start(NetworkCore::NetworkSettings settings);

private:

    StatusCode SendPacket(PacketEncoder& encoder, ConnectionContext* context, int socketfd, bool setTag);
    StatusCode SendPacket(PacketEncoder& encoder, int socketfd, bool setTag);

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
        m_networkCore.Start(settings);
    }

    static StatusCode CallPacket(PacketDecoder& packetDecoder, ConnectionContext* context, NetworkCore* networkCore, bool nameLookup) {

        const auto packetID = packetDecoder.readVarInt();

        DEBUG_ONLY(std::cout << "Packet with id " << packetID << " arrived \n");

        // TODO: Cache the protocol version to allow multi version.
        auto* pPacket = nameLookup ? Version::Find(context->expectedPacket, packetID, Version::VERSION) : Version::Find(packetID, Version::VERSION);

        if(!pPacket) {
            DEBUG_ONLY(std::cout << "Unable to find packet");
            return STATUS_CODE_NOT_FOUND;
        }

        DEBUG_ONLY(std::cout << "Processing packet " << static_cast<int>(pPacket->m_name) << "\n");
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