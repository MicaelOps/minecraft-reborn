#ifndef PACKET_UTILS_H
#define PACKET_UTILS_H

#include "network/packet/packet.h"
#include "network/packet/packettraits.h"
#include <algorithm>
#include <utility>

namespace Minecraft {

namespace Network {

template<size_t ArraySize, size_t PacketStatus, PacketDefinition... Packets>
consteval std::array<PacketPair, ArraySize> LoadList() {
    
    std::array<PacketPair, ArraySize> outputArray{};

    std::ranges::generate(outputArray, [] { return std::make_pair(generate_packet<InvalidPacket>, generate_packet<InvalidPacket>); });

    ([&] {
        if constexpr (PacketStatus == static_cast<uint8_t>(Packets::status_type)) {

            static_assert(Packets::id < ArraySize, "packet ID out of range");

            switch(Packets::direction){

                case PacketDirection::INBOUND:
                    outputArray[Packets::id].first = generate_packet<Packets>;
                    break;

                case PacketDirection::OUTBOUND:
                    outputArray[Packets::id].second = generate_packet<Packets>;
                    break;

                case PacketDirection::BOTH:
                    outputArray[Packets::id].first = generate_packet<Packets>;
                    outputArray[Packets::id].second = generate_packet<Packets>;
                    break;
                default:
                    break;
            }
        }
    }(), ...);

    return outputArray;
}

}

}
#endif
