#ifndef PACKET_HEADER_H
#define PACKET_HEADER_H

#include <cstdint>
#include <functional>

namespace Minecraft{

namespace Network {


struct Packet {

    using HandleFunction = void(*)(int);

    HandleFunction function;
    size_t id, packetVersion;
};

template <typename PacketType>
inline constexpr Packet generate_packet{&PacketType::function};

template<size_t Version = 0, typename ...PacketTypes>
struct SinglePacketVersionList {

    static constexpr size_t version = Version;
    static constexpr std::array<Packet, sizeof...(PacketTypes)> PACKETS{generate_packet<PacketTypes>...};

    static const Packet* find(std::size_t id) {
        return id < PACKETS.size() ? &PACKETS[id] : nullptr;
    }
    
};

template<typename ...PacketLists>
struct MultiplePacketVersionList {

    static constexpr auto total_size()
    {
        return (PacketLists::PACKETS.size() + ...);
    }
 
    static constexpr std::array<Packet, total_size()> combine() {
        std::array<Packet, total_size()> out{};
        std::size_t i = 0;

        ([&] {
            for (const auto& packet : PacketLists::PACKETS)
                out[++i] = packet;
        }(), ...);

        return out;
    }

    static const Packet* find(std::size_t id, std::size_t packetVersion) {
        return id < PACKETS.size() ? &PACKETS[id] : nullptr;
    }

    static constexpr size_t m_version = 0;
    static constexpr std::array<Packet, total_size()> PACKETS = combine();
};

}

}
#endif