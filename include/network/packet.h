
#ifndef PACKET_HEADER_H
#define PACKET_HEADER_H

#include "network/datavars_processor.h"
#include "network/network.h"
#include "network/network_data.h"
#include "utils/statuscode.h"
#include "utils/utils.h"

#include <concepts>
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

/**
 * @brief Concept defining the requirements for a valid packet definition.
 *
 * A packet definition must be default-initializable and provide:
 * - A static packet identifier.
 * - A static protocol version.
 * - A static universal packet name.
 * - A static Handle function.
 * - A static Decode function.
 * - A static Encode function.
 *
 * @tparam P Packet type being validated.
 */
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

        RETURN_IF_MESSAGE(P::Decode(packet, decoder), "Packet did not like the values it received");

        // Corrupted message detected.
        if (!decoder.ok()) {
            DEBUG_ONLY(LogMessage(LOG_TYPE_ERROR, "Packet decode failed"));
            return STATUS_CODE_FAILURE;
        }

        RETURN_IF_MESSAGE(P::Handle(packet, context, networkCore), "Unable to process packet");

        return STATUS_CODE_SUCCESS;
    },
    P::id,
    P::version,
    P::name
};

/**
 * @brief Stores packet definitions for a single protocol version.
 *
 * Provides packet registration and lookup functionality for a
 * specific Minecraft protocol version.
 *
 * @tparam Version Protocol version represented by this list.
 * @tparam PacketTypes Packet definitions registered for this version.
 */
template<size_t Version = 0, PacketDefinition ...PacketTypes>
struct SinglePacketVersionList {

    /** @brief Protocol version represented by this packet list. */
    static constexpr size_t VERSION = Version;

    /** @brief Registered packets belonging to this protocol version. */
    static inline std::array<Packet, sizeof...(PacketTypes)> PACKETS{
        generate_packet<PacketTypes>...
    };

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
