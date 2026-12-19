
#ifndef PACKET_NAMES_H
#define PACKET_NAMES_H

#include <cstdint>

namespace Minecraft {

namespace Network {

/**
 *  @brief  Universal serverbound packets name from all versions.
 */
enum class UniversalPacketName : uint8_t {
    STATUS_REQUEST_OR_PING_REQUEST_PACKET_NAME,
    LOGIN_START_REQUEST_PACKET_NAME,
    LOGIN_ACKNOWLEDGE_PACKET_NAME,
    LOGIN_SUCCESS_PACKET_NAME,
    ENCRYPT_REQUEST_PACKET_NAME,
    INVALID_PACKET_NAME,
    NONE_PACKET_NAME,
    HANDSHAKE_PACKET_NAME
};

/**
 *  @brief  State of the client connection; 
 */
enum class UniversalPacketStatus : uint8_t {
    HANDSHAKE,
    STATUS,
    LOGIN,
    CONFIGURATION,
    PLAY
};

}

}

#endif