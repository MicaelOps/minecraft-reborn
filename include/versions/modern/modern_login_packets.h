#ifndef MODERN_LOGIN_PACKETS_H
#define MODERN_LOGIN_PACKETS_H

#include "core/entity/player.h"
#include "network/packet/packet.h"
#include "network/packet/universal_packet_info.h"
#include "utils/statuscode.h"

#include <cstdint>
#include <string_view>
#include <vector>

namespace Minecraft {

// Forward declarations: only pointers are used in this header.
// Adjust the namespaces if these live elsewhere in your project.
namespace Network { struct ConnectionContext; class NetworkCore; }

namespace Packets {

using namespace Minecraft::Network;

// Only the metadata, data members and declarations live here.
// Function bodies are in modern_login_packets.cpp.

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

    struct Players {
        
        uint32_t max = 0;
        uint32_t online = 0;
        std::vector<SimplePlayer> list;
    };

    struct Description {
         std::string text{}; // motd
    };

    struct ServerResponse {
        Version version{};
        Players players{};
        Description description{};
        std::string favicon{};
        bool enforcesSecureChat = false;
    };

    ServerResponse m_response;

    StatusRequestAndResponsePacket() = default;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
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
    std::string_view serverAddress{};
    uint32_t port{0};
    uint32_t state{0};

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

struct PingPongPacket {
    static constexpr uint32_t id = 1;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::STATUS_REQUEST_OR_PING_REQUEST_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::STATUS;
    static constexpr PacketDirection direction = PacketDirection::BOTH;

    int64_t ping{0};

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

struct LoginSuccessPacket {
    static constexpr uint32_t id = 2;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::LOGIN_SUCCESS_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::LOGIN;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    std::string_view m_playerName;
    UUID m_uuid;
    Player::Properties m_playerProperties;

    LoginSuccessPacket(std::string_view playerName, UUID& uuid, Player::Properties& playerProperties) :
        m_playerName(playerName), m_uuid(uuid), m_playerProperties(playerProperties) {}

    LoginSuccessPacket() = default;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

struct LoginAcknowledgementPacket {
    static constexpr uint32_t id = 3;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::LOGIN_ACKNOWLEDGE_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::LOGIN;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

struct LoginDisconnectPacket {
    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::LOGIN_DISCONNECT_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::LOGIN;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    struct DisconnectInfo {
        std::string_view text;
    };

    DisconnectInfo m_info;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

struct LoginStartPacket {
    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::LOGIN_START_REQUEST_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::LOGIN;
    static constexpr PacketDirection direction = PacketDirection::INBOUND;

    std::string_view playerName;
    UUID uuid;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};

struct SetCompressionPacket {
    static constexpr uint32_t id = 3;
    static constexpr uint32_t version = 766;
    static constexpr UniversalPacketName name = UniversalPacketName::SET_COMPRESSION_PACKET_NAME;
    static constexpr UniversalPacketStatus status_type = UniversalPacketStatus::LOGIN;
    static constexpr PacketDirection direction = PacketDirection::OUTBOUND;

    int32_t threshold;

    StatusCode Decode(Network::PacketDecoder& decoder);
    StatusCode Encode(Network::PacketEncoder& encoder);
    StatusCode Handle(ConnectionContext* context, Network::NetworkCore* networkCore);
};


}

}

#endif