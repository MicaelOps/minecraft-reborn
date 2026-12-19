
#ifndef PACKET_TRAITS_H
#define PACKET_TRAITS_H

#include "network/packet/packet.h"
#include "network/packet/universal_packet_info.h"

#include <concepts>
#include <type_traits>

namespace Minecraft {

namespace Network {
    
template<typename P>
concept PacketDefinition =
    std::default_initializable<P> &&
    requires(P& p, ConnectionContext* ctx, NetworkCore* core,
             Network::PacketDecoder& dec, Network::PacketEncoder& enc) {
        typename std::integral_constant<size_t, P::id>;
        typename std::integral_constant<size_t, P::version>;
        typename std::integral_constant<UniversalPacketName, P::name>;
        typename std::integral_constant<PacketDirection, P::direction>;
        typename std::integral_constant<UniversalPacketStatus, P::status_type>;

        { p.Handle(ctx, core) } -> std::same_as<StatusCode>;
        { p.Decode(dec) }       -> std::same_as<StatusCode>;
        { p.Encode(enc) }       -> std::same_as<StatusCode>;
    };
}

}

#endif