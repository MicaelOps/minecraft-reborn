#ifndef PACKET_HEADER_H
#define PACKET_HEADER_H

#include "network/datavars_processor.h"
#include "network/network.h"
#include "network/network_data.h"
#include "utils/statuscode.h"
#include "utils/utils.h"
#include <concepts>
#include <cstdint>
#include <functional>

namespace Minecraft{

namespace Network {

struct Packet {

    using HandleFunction = StatusCode(*)(ConnectionContext* context, PacketDecoder& decoder, NetworkCore* networkCore);

    // Read packet fn
    HandleFunction m_handleFn;

    // General Info.
    size_t m_id, m_packetVersion;
    UniversalPacketName m_name;
};

template<typename P>
concept PacketDefinition =
    std::default_initializable<P> &&
    requires {
        typename std::integral_constant<size_t, P::id>;
        typename std::integral_constant<size_t, P::version>;
        typename std::integral_constant<UniversalPacketName, P::name>;

        requires std::same_as<
            decltype(&P::Handle),
            StatusCode(*)(P&, ConnectionContext*, NetworkCore*)
        >;

        requires std::same_as<
            decltype(&P::Decode),
            StatusCode(*)(P&, Network::PacketDecoder&)
        >;

        requires std::same_as<
            decltype(&P::Encode),
            StatusCode(*)(P&, Network::PacketEncoder&)
        >;
    };

template <PacketDefinition P>
inline constexpr Packet generate_packet{ [](ConnectionContext* context, PacketDecoder& decoder, NetworkCore* networkCore) -> StatusCode
{
    P packet;

    // TODO: Insert this line in an appropriate place. Feels out of place to have network logic here.
    context->expectedPacket = NONE;

    RETURN_IF_MESSAGE(P::Decode(packet, decoder), "Packet did not like the values it received");

    // Corrupted message detected.
    if (!decoder.ok())  {
        DEBUG_ONLY(LogMessage(LOG_TYPE_ERROR, "Packet decode failed"));
        return STATUS_CODE_FAILURE;
    }

    RETURN_IF_MESSAGE(P::Handle(packet, context, networkCore), "Unable to process packet");
    return STATUS_CODE_SUCCESS;
}, P::id, P::version, P::name};

template<size_t Version = 0, PacketDefinition ...PacketTypes>
struct SinglePacketVersionList {

    static constexpr size_t VERSION = Version;
    static inline std::array<Packet, sizeof...(PacketTypes)> PACKETS{generate_packet<PacketTypes>...};

    static constexpr Packet* Find(std::size_t id, std::size_t packetVersion) {
        return id < PACKETS.size() ? &PACKETS[id] : nullptr;
    }

    static constexpr Packet* Find(UniversalPacketName name, std::size_t id, std::size_t packetVersion) {  
        for (auto& packet : PACKETS)
        {
            if (packet.m_name == name && packet.m_id == id)
                return &packet;
        }

        return nullptr;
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
                out[i++] = packet;
        }(), ...);

        return out;
    }

    static constexpr Packet* Find(std::size_t id, std::size_t packetVersion) {
        return id < PACKETS.size() ? &PACKETS[id] : nullptr;
    }

    static constexpr Packet* Find(UniversalPacketName name, std::size_t id, std::size_t packetVersion) {  
        for(auto& packet : PACKETS)
        {
            if(packet.m_name == name && packet.m_id == id)
                return &packet;
        }

        return nullptr;
    }
    
    static constexpr size_t VERSION = 0;
    static inline std::array<Packet, total_size()> PACKETS = combine();
};

}

}
#endif