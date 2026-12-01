#ifndef NETWORK_DATA_H
#define NETWORK_DATA_H

#include <cstdint>
#include <cstring>
#include <string>

namespace Minecraft {

/**
 *  @brief  Universal serverbound packets name from all versions.
 */
enum UniversalPacketName : uint8_t {
    STATUS_REQUEST_OR_PING_REQUEST, // Sometimes they skip status request.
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
    std::string uuid{};
    int fd{-1};

    void reset()
    {
        // TODO: Determine which member variables need to be resetted.
        memset(data, 0, 1024);
    }
};

}

#endif