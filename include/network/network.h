#ifndef NETWORK_H
#define NETWORK_H

#include "network/datavars_processor.h"
#include "network/memorypool_allocator.h"
#include "network/network_data.h"

#include "utils/statuscode.h"

#include <exception>
#include <string_view>
#include <thread>
#include <unordered_set>

namespace Minecraft {

namespace Network {

class NetworkCore {
public:

    using ReadPacketFn = StatusCode (*) (PacketDecoder& packet);

    class NetworkException : public std::exception {

    public:
        NetworkException(std::string_view message);

        std::string_view m_message;

        virtual const char* what() const noexcept override;
    };

    struct NetworkSettings {
        std::string_view name;
        uint8_t port, poolsize;
    };

    explicit NetworkCore(ReadPacketFn readFn) : m_readPacketFn(readFn) {}

    StatusCode SendPacket(char* data, size_t size);

    StatusCode Start(NetworkCore::NetworkSettings settings);

    StatusCode CloseConnection(int fd);

private:

    void NetworkWorker(int listen_fd);

    ReadPacketFn m_readPacketFn;

    MemoryPool<ConnectionContext, 256> m_pool;
    
    std::unordered_set<int> m_connections;
    std::jthread m_worker;

};

template<typename Version>
class NetworkManager {
public:
    NetworkManager(NetworkCore::NetworkSettings settings) : m_networkCore(CallPacket) {
        m_networkCore.Start(settings);
    }

    StatusCode CallPacket(PacketDecoder packetDecoder) const {
        auto* pPacket = m_packetContainer.find(packetDecoder.readVarInt(), m_packetContainer.m_version);

        if(!pPacket)
            return STATUS_CODE_NOT_FOUND;

        RETURN_IF_MESSAGE(pPacket->Decode(packetDecoder), "Unable to decode packet");
        return pPacket->Handle(this);
    }

    const NetworkCore &GetCore() const {
        return m_networkCore;
    }

private:
    Version::PACKETS m_packetContainer;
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