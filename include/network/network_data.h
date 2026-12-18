#ifndef NETWORK_DATA_H
#define NETWORK_DATA_H

#include "network/packet/universal_packet_info.h"
#include "utils/minecrafttypes.h"
#include <cstring>

namespace Minecraft {

namespace Network {

/**
 *  @brief  io_uring operation identifiers. 
 */
enum ContextState : uint8_t {
    ACCEPT_TAG,
    RECEIVE_TAG,
    SEND_TAG,
    DISCONNECT_TAG
};

/**
 *  @brief  Representation of a client connection.
 */
struct Connection {

    UniversalPacketName m_expectedPacket{NONE_PACKET_NAME};
    UniversalPacketStatus m_status{HANDSHAKE};

    // UUID of the user.
    UUID m_uuid;

    // Client's socket file descriptor.
    int m_fd{-1};

    // Memory Pool variable
    bool inUse{false};
};

/**
 *  @brief  Represents the context of a client connection.
 */
struct ConnectionContext {

    Connection* m_userConnection{nullptr};

    // State Control
    ContextState tag{ACCEPT_TAG};

    // A packet wants to reuse the context to perform another send.
    bool doNotRecycle{false};
    
    // Data buffer
    char data[1024];

    uint32_t size{1024};

    const uint16_t originalSize{1024};

    // Memory Pool variable
    bool inUse{false};

    void reset()
    {
        // TODO: Determine which member variables need to be resetted.
        memset(data, 0, originalSize);
        size = originalSize;
        tag = RECEIVE_TAG;
    }
};

}

}

#endif