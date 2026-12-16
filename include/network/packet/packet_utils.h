#ifndef PACKET_UTILS_H
#define PACKET_UTILS_H

#include "network/packet/packet.h"
#include "network/packet/packettraits.h"

namespace Minecraft {

namespace Network {

template<size_t arraySize, PacketDefinition auto... Packets>
static constexpr std::array<Packet, arraySize> LoadList(size_t packetStatusType) {
    
    std::array<Packet, arraySize> outputArray{};

    ([&]<PacketDefinition P>() {
        outputArray[P::m_id] == generate_packet<P>;
    }.template operator()<Packets>(), ...);

    return outputArray;
}

}

}
#endif
