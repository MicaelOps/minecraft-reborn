#ifndef V1_20_6_H
#define V1_20_6_H

#include "core/entity/player.h"
#include "core/events/eventids.h"
#include "network/network.h"
#include "network/network_data.h"
#include "network/packet/packet.h"
#include "network/packet/universal_packet_info.h"
#include "server.h"
#include "utils/statuscode.h"
#include "versions/modern/modern_packets.h"

#include <functional>
#include <glaze/glaze.hpp>

namespace Minecraft {

namespace Packets {

using namespace Minecraft::Network;

struct StatusRequestAndResponsePacket {
    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::STATUS_REQUEST_OR_PING_REQUEST_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::STATUS;
    static constexpr PacketDirection direction = PacketDirection::BOTH;

    struct Version {
        std::string name = "1.20.6";
        int protocol = 766;
    };

    struct SimplePlayer {
        std::string_view name;
        std::string_view id;
    };

    struct Players {
        int max = 30;
        int online = 1;
        std::vector<SimplePlayer> list;
    };

    struct ServerResponse {
        Version version{};
        Players players{};
        std::string motd{};
        std::string favicon{};
        bool enforcesSecureChat = false;
    };

    ServerResponse m_response;

    StatusRequestAndResponsePacket() = default;

    StatusCode Decode(Network::PacketDecoder& decoder) {
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Encode(Network::PacketEncoder& encoder) {
        std::string json;

        auto errorCtx = glz::write_json(m_response, json);

        if (errorCtx)
            return STATUS_CODE_FAILURE;

        encoder.EncodeString(json);
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
        bool isCancelled = false;

        auto& server = Server::Instance();

        m_response.motd = server->GetSettings().motd;
        m_response.favicon = server->GetSettings().favicon;
        m_response.enforcesSecureChat = false;
        
        m_response.players.list.clear();

        for(auto& players: server->GetAllPlayers()) {
            m_response.players.list.emplace_back(players.GetName(), "");
        }

        server->CallEvent(Events::SERVER_PING_EVENT_ID, m_response.motd, m_response.favicon, m_response.players, isCancelled);
        
        if(isCancelled)
            return STATUS_CODE_SUCCESS;

        return networkCore->SendPacket(*this, context->m_userConnection, true);
    }
};

struct HandshakePacket {

    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::HANDSHAKE_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::HANDSHAKE;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    static constexpr int STATUS_REQUEST_STATE = 1;
    static constexpr int LOGIN_REQUEST_STATE = 2;
    static constexpr int TRANSFER_REQUEST_STATE = 3;

    unsigned int protocolVersion{0};
    std::string serverAddress{};
    unsigned int port{0};
    unsigned int state{0};

    StatusCode Decode(Network::PacketDecoder& decoder) {
        protocolVersion = decoder.readVarInt();
        serverAddress = decoder.readString();
        port = decoder.readShort();
        state = decoder.readVarInt();
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Encode(Network::PacketEncoder& encoder) {
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
        if (state == STATUS_REQUEST_STATE) {
            context->m_userConnection->m_status = UniversalPacketStatus::STATUS;
            context->m_userConnection->m_expectedPacket = UniversalPacketName::STATUS_REQUEST_OR_PING_REQUEST_PACKET_NAME;
            return STATUS_CODE_SUCCESS;
        }
        else if (state == LOGIN_REQUEST_STATE || state == TRANSFER_REQUEST_STATE) {
            context->m_userConnection->m_status = UniversalPacketStatus::LOGIN;
            context->m_userConnection->m_expectedPacket = UniversalPacketName::LOGIN_START_REQUEST_PACKET_NAME;
            return STATUS_CODE_SUCCESS;
        }

        return STATUS_CODE_FAILURE;
    }
};

struct PingPongPacket {

    static constexpr uint32_t id = 1;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::STATUS_REQUEST_OR_PING_REQUEST_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::STATUS;
    static constexpr PacketDirection direction = PacketDirection::BOTH;

    int64_t ping{0};

    StatusCode Decode(Network::PacketDecoder& decoder) {
        ping = decoder.readLong();
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Encode(Network::PacketEncoder& encoder) {
        encoder.EncodeLong(ping);
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
        networkCore->SendPacket(*this, context->m_userConnection, false);
        context->tag = ContextOpIdentifier::DISCONNECT_TAG;
        return STATUS_CODE_SUCCESS;
    }
};

struct LoginSuccessPacket {
    static constexpr uint32_t id = 2;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::LOGIN_SUCCESS_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::LOGIN;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    std::string_view m_playerName;
    UUID m_uuid;
    Player::Properties m_playerProperties;

    LoginSuccessPacket(std::string_view playerName, UUID& uuid, Player::Properties& playerProperties) :
        m_playerName(playerName), m_uuid(uuid), m_playerProperties(playerProperties) {}

    LoginSuccessPacket() = default;

    StatusCode Decode(Network::PacketDecoder& decoder) {
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Encode(Network::PacketEncoder& encoder) {

        // Game profile uuid, username
        encoder.EncodeUUID(m_uuid);
        encoder.EncodeString(m_playerName);

        // zero properties.
        encoder.EncodeVarInt(0);

        // Weird error handling ?
        encoder.EncodeBool(false);
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
        DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "User logged in."));
        context->m_userConnection->m_status = UniversalPacketStatus::CONFIGURATION;
        return STATUS_CODE_SUCCESS;
    }
};

struct LoginAcknowledgementPacket {
    static constexpr uint32_t id = 3;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::LOGIN_ACKNOWLEDGE_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::LOGIN;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;


    StatusCode Decode(Network::PacketDecoder& decoder) {
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Encode(Network::PacketEncoder& encoder) {
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
        DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "User is logged in."));
        return STATUS_CODE_SUCCESS;
    }
};

struct LoginStartPacket {
    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::LOGIN_START_REQUEST_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::LOGIN;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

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
            context->m_userConnection->m_expectedPacket = UniversalPacketName::LOGIN_ACKNOWLEDGE_PACKET_NAME;
            return networkCore->SendPacket(packet, context->m_userConnection, true);
        }

        return STATUS_CODE_SUCCESS;
    }
};

struct EncryptionRequestPacket {
    static constexpr uint32_t id = 1;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::ENCRYPT_REQUEST_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::LOGIN;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder) {
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Encode(Network::PacketEncoder& encoder) {
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
        return STATUS_CODE_SUCCESS;
    }
};

}

namespace Versions {

struct V1_20_6 {
    
    static constexpr size_t VERSION_NUMBER = 766;

    using PacketList = Network::ModernPacketList<
        Packets::HandshakePacket,
        Packets::PingPongPacket,
        Packets::StatusRequestAndResponsePacket,
        Packets::LoginStartPacket,
        Packets::LoginSuccessPacket,
        Packets::LoginAcknowledgementPacket
    >;
};

}

}

#endif