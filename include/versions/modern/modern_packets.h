#ifndef MODERN_PACKETS_H
#define MODERN_PACKETS_H

#include "network/packet/packet_utils.h"

#include <array>
namespace Minecraft {

namespace Network {

template<PacketDefinition... packets>
struct ModernPacketList {

    static constexpr std::array<Packet, 1> HANDSHAKE_PACKET_LIST = LoadList<1>(0);

    static constexpr std::array<Packet, 4> STATUS_PACKET_LIST = LoadList<4>(1);

    static constexpr std::array<Packet, 9> LOGIN_PACKET_LIST = LoadList<9>(2);

    static constexpr std::array<Packet, 29> CONFIGURATION_PACKET_LIST = LoadList<29>(3);

    static constexpr std::array<Packet, 211> PLAY_PACKET_LIST = LoadList<211>(4);

};

}

}

#endif