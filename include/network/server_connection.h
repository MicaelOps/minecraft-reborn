#ifndef SERVER_CONNECTION_H
#define SERVER_CONNECTION_H

#include <cstdint>

namespace Minecraft {

enum CONTEXT_TAGS : uint8_t {

    ACCEPT_TAG,
    RECEIVE_TAG,
    SEND_TAG,
};

}

#endif