#ifndef CONFIGURATION_PACKETS_H
#define CONFIGURATION_PACKETS_H

#include "network/packet/packet.h"
#include "utils/statuscode.h"

#include <cstdint>
#include <string>

namespace Minecraft {

// Forward declarations: only pointers/references are used in this header.
// Adjust the namespaces if these live elsewhere in your project.

namespace Network { struct ConnectionContext; class NetworkCore; }

using namespace Minecraft::Network;

namespace Packets {

// Set this to the protocol version these definitions target.
inline constexpr uint32_t CONFIGURATION_PROTOCOL_VERSION = 766;

// INBOUND  = sent to the server (serverbound)
// OUTBOUND = sent to the client (clientbound)
// BOTH     = same id and layout in both directions
//
// Only the metadata and declarations live here. Bodies are in configuration_packets.cpp.

struct ConfigClientInformationPacket {
    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::CLIENT_INFORMATION_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Key(Identifier)
struct ConfigCookieRequestPacket {
    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::COOKIE_REQUEST_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    std::string cookieKey;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Key(Identifier), HasPayload(Bool), Payload(ByteArray)
struct ConfigCookieResponsePacket {
    static constexpr uint32_t id = 1;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::COOKIE_RESPONSE_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Channel(Identifier), Data(ByteArray)
struct ConfigPluginMessageClientboundPacket {
    static constexpr uint32_t id = 1;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::PLUGIN_MESSAGE_CLIENTBOUND_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    std::string_view channel;
    std::string_view data;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Channel(Identifier), Data(ByteArray)
struct ConfigPluginMessageServerboundPacket {
    static constexpr uint32_t id = 2;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::PLUGIN_MESSAGE_SERVERBOUND_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    std::string_view channel;
    
    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Reason(TextComponent)
struct ConfigDisconnectPacket {
    static constexpr uint32_t id = 2;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::DISCONNECT_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// no fields (clientbound: Finish Configuration, serverbound: Acknowledge Finish Configuration)
struct ConfigFinishConfigurationPacket {
    static constexpr uint32_t id = 3;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::FINISH_CONFIGURATION_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::BOTH;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// KeepAliveId(Long)
struct ConfigKeepAlivePacket {
    static constexpr uint32_t id = 4;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::KEEP_ALIVE_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::BOTH;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Id(Int)
struct ConfigPingPacket {
    static constexpr uint32_t id = 5;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::PING_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Id(Int)
struct ConfigPongPacket {
    static constexpr uint32_t id = 5;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::PONG_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// no fields
struct ConfigResetChatPacket {
    static constexpr uint32_t id = 6;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::RESET_CHAT_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Uuid(UUID), Result(VarInt)
struct ConfigResourcePackResponsePacket {
    static constexpr uint32_t id = 6;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::RESOURCE_PACK_RESPONSE_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// RegistryId(Identifier), Entries(Array of EntryId(Identifier) + optional NBT)
struct ConfigRegistryDataPacket {
    static constexpr uint32_t id = 7;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::REGISTRY_DATA_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Packs(Array of Namespace(String), Id(String), Version(String))
struct ConfigKnownPacksServerboundPacket {
    static constexpr uint32_t id = 7;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::KNOWN_PACKS_SERVERBOUND_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// HasUuid(Bool), Uuid(UUID)
struct ConfigRemoveResourcePackPacket {
    static constexpr uint32_t id = 8;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::REMOVE_RESOURCE_PACK_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Id(Identifier), Payload(optional NBT)
struct ConfigCustomClickActionPacket {
    static constexpr uint32_t id = 8;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::CUSTOM_CLICK_ACTION_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Uuid(UUID), Url(String), Hash(String), Forced(Bool), HasPrompt(Bool), Prompt(TextComponent)
struct ConfigAddResourcePackPacket {
    static constexpr uint32_t id = 9;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::ADD_RESOURCE_PACK_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// no fields
struct ConfigAcceptCodeOfConductPacket {
    static constexpr uint32_t id = 9;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::ACCEPT_CODE_OF_CONDUCT_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// see wiki for fields
struct ConfigPostEffectsPacket {
    static constexpr uint32_t id = 10;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::POST_EFFECTS_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Key(Identifier), Payload(ByteArray)
struct ConfigStoreCookiePacket {
    static constexpr uint32_t id = 11;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::STORE_COOKIE_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Host(String), Port(VarInt)
struct ConfigTransferPacket {
    static constexpr uint32_t id = 12;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::TRANSFER_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Features(Array of Identifier)
struct ConfigFeatureFlagsPacket {
    static constexpr uint32_t id = 13;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::FEATURE_FLAGS_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Registries(Array of RegistryId(Identifier) + Array of Tag)
struct ConfigUpdateTagsPacket {
    static constexpr uint32_t id = 14;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::UPDATE_TAGS_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Packs(Array of Namespace(String), Id(String), Version(String))
struct ConfigKnownPacksClientboundPacket {
    static constexpr uint32_t id = 15;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::KNOWN_PACKS_CLIENTBOUND_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Details(Array of Title(String), Description(String))
struct ConfigCustomReportDetailsPacket {
    static constexpr uint32_t id = 16;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::CUSTOM_REPORT_DETAILS_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Links(Array of IsBuiltIn(Bool), Label(TextComponent or VarInt), Url(String))
struct ConfigServerLinksPacket {
    static constexpr uint32_t id = 17;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::SERVER_LINKS_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// no fields
struct ConfigClearDialogPacket {
    static constexpr uint32_t id = 18;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::CLEAR_DIALOG_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Dialog(NBT)
struct ConfigShowDialogPacket {
    static constexpr uint32_t id = 19;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::SHOW_DIALOG_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

// Text(String)
struct ConfigCodeOfConductPacket {
    static constexpr uint32_t id = 20;
    static constexpr uint32_t version = CONFIGURATION_PROTOCOL_VERSION;
    static constexpr UniversalPacketName name = UniversalPacketName::CODE_OF_CONDUCT_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::CONFIGURATION;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

}

}

#endif