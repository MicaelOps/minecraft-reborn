#ifndef MODERN_PACKETS_H
#define MODERN_PACKETS_H

#include "network/packet/packet.h"
#include "network/packet/packet_utils.h"
#include "utils/statuscode.h"

#include <array>
#include <cassert>
#include <cstdint>
namespace Minecraft {

namespace Network {

template<PacketDefinition... Packets>
struct ModernPacketList {

    static constexpr std::array<PacketPair, 1> HANDSHAKE_PACKET_LIST = LoadList<1,0,Packets...>();

    static constexpr std::array<PacketPair, 4> STATUS_PACKET_LIST = LoadList<4,1,Packets...>();

    static constexpr std::array<PacketPair, 9> LOGIN_PACKET_LIST = LoadList<9,2,Packets...>();

    static constexpr std::array<PacketPair, 29> CONFIGURATION_PACKET_LIST = LoadList<29,3,Packets...>();

    static constexpr std::array<PacketPair, 211> PLAY_PACKET_LIST = LoadList<211,4,Packets...>();

    static constexpr std::array<std::span<const PacketPair>, 5> PACKET_LISTS{
        HANDSHAKE_PACKET_LIST,
        STATUS_PACKET_LIST,
        LOGIN_PACKET_LIST,
        CONFIGURATION_PACKET_LIST,
        PLAY_PACKET_LIST,
    };

    static constexpr StatusCode FindPacketById(uint8_t status, std::uint8_t id, PacketDirection direction, const Packet*& packetOut) {

        if (status >= PACKET_LISTS.size())
            return STATUS_CODE_OUT_OF_BOUNDS;

        const auto packetList = PACKET_LISTS[status];

        if (id >= packetList.size())
            return STATUS_CODE_OUT_OF_BOUNDS;

        packetOut = direction == PacketDirection::INBOUND ? &packetList[id].first : &packetList[id].second;
        
        return STATUS_CODE_SUCCESS;
    }
};

}

}

#endif