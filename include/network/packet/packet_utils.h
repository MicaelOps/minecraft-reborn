#ifndef PACKET_UTILS_H
#define PACKET_UTILS_H

#include "network/packet/packet.h"
#include "network/packet/packettraits.h"

namespace Minecraft {

namespace Network {

template<size_t ArraySize, size_t PacketStatus, PacketDefinition... Packets>
static constexpr std::array<PacketPair, ArraySize> LoadList() {
    
    std::array<PacketPair, ArraySize> outputArray{};

    ([&] {
        if constexpr (PacketStatus == Packets::PacketType) {
            static_assert(Packets::id < ArraySize, "packet ID out of range");

            if constexpr (Packets::direction == INBOUND)
                outputArray[Packets::id].first = generate_packet<Packets>;
            else
                outputArray[Packets::id].second = generate_packet<Packets>;
        }

    }(), ...);

    return outputArray;
}

}

}
#endif
