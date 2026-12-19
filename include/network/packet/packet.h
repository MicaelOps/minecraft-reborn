
#ifndef PACKET_HEADER_H
#define PACKET_HEADER_H


#include "network/datavars_processor.h"
#include "network/network_data.h"
#include "network/packet/universal_packet_info.h"
#include "utils/statuscode.h"
#include "utils/utils.h"

#include <cstddef>
#include <cstdint>

namespace Minecraft {

namespace Network {

enum class PacketDirection : uint8_t {
    INBOUND,
    OUTBOUND,
    BOTH // Packets that share the same struct.
};

class NetworkCore;

/**
 * @brief Template of a registered packet.
 *
 * Stores packet metadata and a function pointer to the packet handler.
 * Used by packet version lists to identify and dispatch incoming packets.
 */
struct Packet {

    /**
     * @brief Function signature for packet handling callbacks.
     *
     * @param context Connection context associated with the packet.
     * @param decoder Decoder containing the incoming packet data.
     * @param networkCore Network core responsible for networking.
     *
     * @return Status code indicating the result of packet handling.
     */
    using HandleFunction = StatusCode(*)(
        ConnectionContext* context,
        PacketDecoder& decoder,
        NetworkCore* networkCore
    );

    /** @brief Function responsible for decoding and handling the packet. */
    HandleFunction m_handleFn;

    /** @brief Packet identifier and protocol version. */
    size_t m_id, m_packetVersion;

    /** @brief Universal identifier representing the packet type. */
    UniversalPacketName m_name;
};

// Inbound and Outbound packet pair.
using PacketPair = std::pair<Packet, Packet>;

struct InvalidPacket {
    static constexpr uint32_t id = 99;
    static constexpr uint32_t version = 99;
    static constexpr UniversalPacketName name = UniversalPacketName::INVALID_PACKET_NAME;
    static constexpr PacketDirection direction = PacketDirection::BOTH;

    StatusCode Decode(Network::PacketDecoder& decoder) {
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Encode(Network::PacketEncoder& encoder) {
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
        DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "Invalid packet called"));
        return STATUS_CODE_SUCCESS;
    }
};

template <typename P>
inline constexpr Packet generate_packet{
    [](ConnectionContext* context, PacketDecoder& decoder, NetworkCore* networkCore) -> StatusCode
    {
        P packet;

        // TODO: Insert this line in an appropriate place. Feels out of place to have network logic here.
        context->m_userConnection->m_expectedPacket = UniversalPacketName::NONE_PACKET_NAME;

        RETURN_IF_MESSAGE(packet.Decode(decoder), "Packet did not like the values it received");

        // Corrupted message detected.
        if (!decoder.ok()) {
            DEBUG_ONLY(LogMessage(LOG_TYPE_ERROR, "Packet decode failed"));
            return STATUS_CODE_FAILURE;
        }

        RETURN_IF_MESSAGE(packet.Handle(context, networkCore), "Unable to process packet");

        return STATUS_CODE_SUCCESS;
    },
    P::id,
    P::version,
    P::name
};

}

}

#endif // PACKET_HEADER_H
