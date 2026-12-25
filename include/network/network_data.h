#ifndef NETWORK_DATA_H
#define NETWORK_DATA_H

#include "network/packet/universal_packet_info.h"
#include "utils/minecrafttypes.h"
#include <cstring>
#include <string>
#include <vector>

namespace Minecraft {

namespace Network {

struct ConnectionContext;

/**
 *  @brief  io_uring operation identifiers. 
 */
enum class ContextOpIdentifier : uint8_t {
    ACCEPT_TAG,
    RECEIVE_TAG,
    SEND_TAG,
    DISCONNECT_TAG
};

/**
 *  @brief  Representation of a client connection.
 */
struct Connection {

    UniversalPacketName m_expectedPacket{UniversalPacketName::NONE_PACKET_NAME};
    UniversalPacketStatus m_status{UniversalPacketStatus::HANDSHAKE};

    Connection()
    {
        pendingOperations.reserve(30);
    }

    // UUID of the user.
    UUID m_uuid;

    std::string m_playerName;

    // Client's socket file descriptor.
    int m_fd{-1};

    // Memory Pool variable
    bool inUse{false};

    bool isDisconnecting{false};

    bool isCompressionEnabled{false};

    int32_t threshold{0};

    std::vector<ConnectionContext*> pendingOperations;

    void Reset() {
        m_expectedPacket = UniversalPacketName::NONE_PACKET_NAME;
        m_status = UniversalPacketStatus::HANDSHAKE;
        m_uuid.fill(0);
        isDisconnecting = false;
        m_fd = -1;
        pendingOperations.clear();
    }
    
    void RemoveOperation(ConnectionContext* operation) {
        std::erase(pendingOperations, operation);
    }

    void AddOperation(ConnectionContext* operation) {
        pendingOperations.emplace_back(operation);
    }
};

/**
 *  @brief  Represents the context of a client connection.
 */
struct ConnectionContext {

    Connection* m_userConnection{nullptr};

    ContextOpIdentifier tag{ContextOpIdentifier::ACCEPT_TAG};

    // A packet wants to reuse the context to perform another send.
    bool doNotRecycle{false};
    
    // Data buffer
    char data[1024];

    uint32_t size{1024};

    const uint16_t originalSize{1024};

    // Memory Pool variable
    bool inUse{false};

    void Reset()
    {
        // TODO: Determine which member variables need to be resetted.
        memset(data, 0, originalSize);
        size = originalSize;
        tag = ContextOpIdentifier::RECEIVE_TAG;
    }
};

}

}

#endif