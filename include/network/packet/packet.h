
#ifndef PACKET_HEADER_H
#define PACKET_HEADER_H

#include "network/packet/packettraits.h"
#include "network/datavars_processor.h"
#include "network/network.h"
#include "network/network_data.h"
#include "utils/statuscode.h"
#include "utils/utils.h"

#include <array>
#include <cstddef>

namespace Minecraft {

namespace Network {

/**
 * @brief Represents a registered Minecraft packet.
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

struct InvalidPacket {
    static constexpr uint32_t id = 99;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = LOGIN_START_REQUEST;

    std::string playerName;
    UUID uuid;

    StatusCode Decode(Network::PacketDecoder& decoder) {
        playerName = decoder.readString(16);
        uuid = decoder.readUUID();
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Encode(Network::PacketEncoder& encoder) {
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {

        if (Server::Instance()->GetSettings().onlineMode) {

        } else {
            LogMessage(LOG_TYPE_INFO, std::format("Login attempt, {} ({})", playerName, UUIDToString(uuid)));

            Player::Properties skinProperties;
            LoginSuccessPacket packet{playerName, uuid, skinProperties};
            context->expectedPacket = LOGIN_ACKNOWLEDGE;
            return networkCore->SendPacket(packet, context->fd, true);
        }

        return STATUS_CODE_SUCCESS;
    }
};

/**
 * @brief Generates a packet registration entry for a packet type.
 *
 * Creates a Packet instance containing the packet's metadata and
 * a generated handler that performs decoding and dispatches the
 * packet to its Handle function.
 *
 * The generated handler also validates the decoder state before
 * invoking the packet handler.
 *
 * @tparam P Packet definition satisfying PacketDefinition.
 *
 * @return Compile-time Packet registration entry.
 */
template <PacketDefinition P>
inline constexpr Packet generate_packet{
    [](ConnectionContext* context, PacketDecoder& decoder, NetworkCore* networkCore) -> StatusCode
    {
        P packet;

        // TODO: Insert this line in an appropriate place. Feels out of place to have network logic here.
        context->expectedPacket = NONE;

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

/**
 * @brief Combines multiple packet version lists into a single registry.
 *
 * Provides unified packet registration and lookup across multiple
 * protocol version lists.
 *
 * @tparam PacketLists Packet version lists to combine.
 */
template<typename ...PacketLists>
struct MultiplePacketVersionList {

    /**
     * @brief Calculates the total number of registered packets.
     *
     * @return Total number of packets across all supplied version lists.
     */
    static constexpr auto total_size() {
        return (PacketLists::PACKETS.size() + ...);
    }

    /**
     * @brief Combines all packet lists into a single packet array.
     *
     * @return Array containing all registered packets.
     */
    static constexpr std::array<Packet, total_size()> combine() {
        std::array<Packet, total_size()> out{};
        std::size_t i = 0;

        ([&] {
            for (const auto& packet : PacketLists::PACKETS)
                out[i++] = packet;
        }(), ...);

        return out;
    }

    /**
     * @brief Finds a packet by its identifier.
     *
     * @param id Packet identifier.
     * @param packetVersion Protocol version to search for.
     *
     * @return Pointer to the matching packet, or nullptr if not found.
     */
    static constexpr Packet* Find(std::size_t id, std::size_t packetVersion) {
        return id < PACKETS.size() ? &PACKETS[id] : nullptr;
    }

    /**
     * @brief Finds a packet by its universal name and identifier.
     *
     * @param name Universal packet name.
     * @param id Packet identifier.
     * @param packetVersion Protocol version to search for.
     *
     * @return Pointer to the matching packet, or nullptr if not found.
     */
    static constexpr Packet* Find(
        UniversalPacketName name,
        std::size_t id,
        std::size_t packetVersion
    ) {
        for (auto& packet : PACKETS) {
            if (packet.m_name == name && packet.m_id == id)
                return &packet;
        }

        return nullptr;
    }

    /** @brief Default protocol version for the combined packet registry. */
    static constexpr size_t VERSION = 0;

    /** @brief Combined packet registry containing all supplied packet lists. */
    static inline std::array<Packet, total_size()> PACKETS = combine();
};

}

}

#endif // PACKET_HEADER_H
