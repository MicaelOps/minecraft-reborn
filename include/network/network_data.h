#ifndef NETWORK_DATA_H
#define NETWORK_DATA_H

#include <cstdint>
#include <cstring>

namespace Minecraft {

/**
 *  @brief  Universal serverbound packets name from all versions.
 */
enum UniversalPacketName : uint8_t {
    STATUS_REQUEST_OR_PING_REQUEST, // Sometimes they skip status request.
    LOGIN_START_REQUEST,
    LOGIN_ACKNOWLEDGE,
    LOGIN_SUCCESS,
    ENCRYPT_REQUEST,
    NONE,
    HANDSHAKE
};

/**
 *  @brief  State of the client connection; 
 */
enum CONTEXT_STATE : uint8_t {
    ACCEPT_TAG,
    RECEIVE_TAG,
    SEND_TAG,
    DISCONNECT_TAG
};

/**
 *  @brief  Represents the context of a client connection.
 */
struct ConnectionContext {

    // State Control
    CONTEXT_STATE tag{ACCEPT_TAG};
    UniversalPacketName expectedPacket{NONE};

    // A packet wants to reuse the context to perform another send.
    bool doNotRecycle{false};
    
    // Data buffer
    char data[1024];
    uint32_t size{1024};

    // Identifiers
    char uuid[16];
    int fd{-1};

    // Memory Pool variable
    bool inUse{false};

    void reset()
    {
        // TODO: Determine which member variables need to be resetted.
        memset(data, 0, 1024);
        memset(uuid, 0, 16);
        expectedPacket = NONE;
        fd = -1;
        size = 1024;
        tag = RECEIVE_TAG;
    }
};

}

#endif