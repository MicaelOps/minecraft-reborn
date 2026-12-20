#ifndef STATUSCODE_H
#define STATUSCODE_H

#include <cstdint>

namespace Minecraft {

#define STATUS_CODE_LIST(d)                         \
    d(STATUS_CODE_SUCCESS)                          \
    d(STATUS_CODE_NOT_FOUND)                        \
    d(STATUS_CODE_OUT_OF_BOUNDS)                    \
    d(STATUS_CODE_INVALID_PACKET)                   \
    d(STATUS_CODE_BROKEN_DECODER)                   \
    d(STATUS_CODE_FAILURE)                          

#define DEFINE_STATUS_CODE(entry)   entry,


enum StatusCode : uint8_t {
    STATUS_CODE_LIST(DEFINE_STATUS_CODE)
    STATUS_CODE_COUNT
};

}
#endif