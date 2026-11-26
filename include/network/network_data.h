#ifndef NETWORK_DATA_H
#define NETWORK_DATA_H

#include <cstdint>
#include <string>

namespace Minecraft {

enum CONTEXT_STATE : uint8_t {
    ACCEPT_TAG,
    RECEIVE_TAG,
    SEND_TAG,
};

struct ConnectionContext {
    CONTEXT_STATE tag{ACCEPT_TAG};
    char data[256];
    uint32_t size{256};

    // Owner
    std::string uuid{};

    void reset()
    {

    }
};

}

#endif