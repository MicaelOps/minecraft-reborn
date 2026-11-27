#ifndef NETWORK_DATA_H
#define NETWORK_DATA_H

#include <cstdint>
#include <string>

namespace Minecraft {

/*
 *  Universal serverbound packets name from all versions.
 */
enum UniversalPacketName : uint8_t {
    STATUS_REQUEST,
    PING_REQUEST,
    NONE,
    HANDSHAKE
};


enum CONTEXT_STATE : uint8_t {
    ACCEPT_TAG,
    RECEIVE_TAG,
    SEND_TAG,

    // Implies that the server should do a name lookup because it is expecting a specific packet.
    PACKETNAME_LOOKUP_TAG,

    // Implies the client is successfully logged in and the server should expect any packet id.
    ANY_TAG,

    // Disconnect.
    CLOSE_TAG,
};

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

    }
};

}

#endif