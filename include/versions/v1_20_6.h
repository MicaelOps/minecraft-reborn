#ifndef V1_20_6_H
#define V1_20_6_H


#include "core/entity/player.h"
#include "network/network.h"
#include "network/network_data.h"
#include "network/packet/packet.h"
#include "server.h"
#include "versions/modern/modern_packets.h"

namespace Minecraft {

namespace Packets {

using namespace Minecraft::Network;

struct StatusResponsePacket {
    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = STATUS_REQUEST_OR_PING_REQUEST_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = STATUS;
    static constexpr PacketDirection direction = BOTH;

    std::string_view m_response;

    StatusResponsePacket() = default;

    StatusResponsePacket(std::string_view response)
        : m_response(response) {}

    StatusCode Decode(Network::PacketDecoder& decoder) {
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Encode(Network::PacketEncoder& encoder) {
        encoder.EncodeString(m_response);
        return STATUS_CODE_SUCCESS;
    }

    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
        m_response = R"({
            "version": {
                "name": "1.20.6",
                "protocol": 766
            },
            "players": {
                "max": 30,
                "online": 1,
                "sample": [
                    {
                        "name": "omegalul",
                        "id": "0541ed27-7595-4e6a-9101-6c07f879b7b5"
                    }
                ]
            },
            "description": {
                "text": "textlul"
            },
            "favicon": "",
            "enforcesSecureChat": false
        })";

        return networkCore->SendPacket(*this, context->m_userConnection, true);
    }
};

struct HandshakePacket {

    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = Network::HANDSHAKE_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = HANDSHAKE;
    static constexpr PacketDirection direction = INBOUND;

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
            context->m_userConnection->m_status = STATUS;
            context->m_userConnection->m_expectedPacket = STATUS_REQUEST_OR_PING_REQUEST_PACKET_NAME;
            return STATUS_CODE_SUCCESS;
        }
        else if (state == LOGIN_REQUEST_STATE || state == TRANSFER_REQUEST_STATE) {
            context->m_userConnection->m_status = LOGIN;
            context->m_userConnection->m_expectedPacket = LOGIN_START_REQUEST_PACKET_NAME;
            return STATUS_CODE_SUCCESS;
        }

        return STATUS_CODE_FAILURE;
    }
};

struct PingPongPacket {

    static constexpr uint32_t id = 1;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = STATUS_REQUEST_OR_PING_REQUEST_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = STATUS;
    static constexpr PacketDirection direction = BOTH;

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
        context->tag = DISCONNECT_TAG;
        return STATUS_CODE_SUCCESS;
    }
};

struct LoginSuccessPacket {
    static constexpr uint32_t id = 2;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = LOGIN_SUCCESS_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = LOGIN;
    static constexpr PacketDirection direction = OUTBOUND;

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
        context->m_userConnection->m_status = CONFIGURATION;
        return STATUS_CODE_SUCCESS;
    }
};

struct LoginAcknowledgementPacket {
    static constexpr uint32_t id = 3;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = LOGIN_ACKNOWLEDGE_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = LOGIN;
    static constexpr PacketDirection direction = INBOUND;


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
    static constexpr UniversalPacketName name = LOGIN_START_REQUEST_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = LOGIN;
    static constexpr PacketDirection direction = INBOUND;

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
            context->m_userConnection->m_expectedPacket = LOGIN_ACKNOWLEDGE_PACKET_NAME;
            return networkCore->SendPacket(packet, context->m_userConnection, true);
        }

        return STATUS_CODE_SUCCESS;
    }
};

struct EncryptionRequestPacket {
    static constexpr uint32_t id = 1;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = ENCRYPT_REQUEST_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = LOGIN;
    static constexpr PacketDirection direction = OUTBOUND;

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
        Packets::StatusResponsePacket,
        Packets::LoginStartPacket,
        Packets::LoginSuccessPacket,
        Packets::LoginAcknowledgementPacket
    >;
};

}

}

#endif