#ifndef V18_H
#define V18_H

#include "network/datavars_processor.h"
#include "network/network_data.h"
#include "network/packet.h"
#include "utils/statuscode.h"

#include <array>
#include <cstdint>
#include <string>

namespace Minecraft {

namespace Packets {

struct StatusResponsePacket {
    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = 47;
    static constexpr UniversalPacketName name = STATUS_REQUEST_OR_PING_REQUEST;

    std::string_view m_response;

    StatusResponsePacket() {}

    StatusResponsePacket(std::string_view response) : m_response(response) {}

    static StatusCode Decode(StatusResponsePacket& self, Network::PacketDecoder& decoder) {
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Encode(StatusResponsePacket& self, Network::PacketEncoder& encoder) {
        encoder.EncodeString(self.m_response);
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Handle(StatusResponsePacket& self, ConnectionContext* context, Network::NetworkCore* networkCore) {
        self.m_response = R"({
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
        return networkCore->SendPacket(self, context->fd, true);
    }
};

struct HandshakePacket {

    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = 47;
    static constexpr UniversalPacketName name = HANDSHAKE;

    static constexpr int STATUS_REQUEST_STATE = 1;
    static constexpr int LOGIN_REQUEST_STATE = 2;
    static constexpr int TRANSFER_REQUEST_STATE = 3;

    // Do not use these fields as member functions. See packet.h
    unsigned int protocolVersion{0};
    std::string serverAddress{};
    unsigned int port{0};
    unsigned int state{0};

    static StatusCode Decode(HandshakePacket& self, Network::PacketDecoder& decoder) {
        self.protocolVersion = decoder.readVarInt();
        self.serverAddress = decoder.readString();
        self.port = decoder.readShort();
        self.state = decoder.readVarInt();
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Encode(HandshakePacket& self, Network::PacketEncoder& encoder) {
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Handle(HandshakePacket& self, ConnectionContext* context, Network::NetworkCore* networkCore) {
        if (self.state == STATUS_REQUEST_STATE) {

            context->expectedPacket = STATUS_REQUEST_OR_PING_REQUEST;
            return STATUS_CODE_SUCCESS;

        } else if(self.state == LOGIN_REQUEST_STATE || self.state) {

            context->expectedPacket = LOGIN_START_REQUEST;
            return STATUS_CODE_SUCCESS;
        }
    
        return STATUS_CODE_FAILURE;
    }
};

/*
 *  @brief  Both ping and pong requests are handled here.
 *
 *          Client sends a Ping request after confirming the Status Response from the server.
 *          Server must responds with a pong packet for the client to calculate the latency.
 */
struct PingPongPacket {

    static constexpr uint32_t id = 1;
    static constexpr uint32_t version = 47;
    static constexpr UniversalPacketName name = STATUS_REQUEST_OR_PING_REQUEST;

    int64_t ping{0};

    // Receive Ping
    static StatusCode Decode(PingPongPacket& self, Network::PacketDecoder& decoder) {
        self.ping = decoder.readLong();
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Encode(PingPongPacket& self, Network::PacketEncoder& encoder) {
        encoder.EncodeLong(self.ping);
        return STATUS_CODE_SUCCESS;
    }

    // Send Pong
    static StatusCode Handle(PingPongPacket& self, ConnectionContext* context, Network::NetworkCore* networkCore) {
        networkCore->SendPacket(self, context->fd, false);
        context->tag = DISCONNECT_TAG;
        return STATUS_CODE_SUCCESS;
    }
};


struct LoginStartPacket {
    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = 47;
    static constexpr UniversalPacketName name = LOGIN_START_REQUEST;

    std::string playerName;
    std::array<uint8_t, 16> uuid;

    static StatusCode Decode(LoginStartPacket& self, Network::PacketDecoder& decoder) {
        self.playerName = decoder.readString(16);
        self.uuid = decoder.readUUID();
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Encode(LoginStartPacket& self, Network::PacketEncoder& encoder) {
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Handle(LoginStartPacket& self, ConnectionContext* context, Network::NetworkCore* networkCore) {
        return STATUS_CODE_SUCCESS;
    }
};


/*
 *  @brief  Encryption request and response are handled here.
 */
struct EncryptionRequestPacket {
    static constexpr uint32_t id = 1;
    static constexpr uint32_t version = 47;
    static constexpr UniversalPacketName name = ENCRYPT_REQUEST;

    // Decode Encryption Request.
    static StatusCode Decode(LoginStartPacket& self, Network::PacketDecoder& decoder) {
        self.playerName = decoder.readString(16);
        self.uuid = decoder.readUUID();
        return STATUS_CODE_SUCCESS;
    }

    // Encode Encryption Response.
    static StatusCode Encode(LoginStartPacket& self, Network::PacketEncoder& encoder) {
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Handle(LoginStartPacket& self, ConnectionContext* context, Network::NetworkCore* networkCore) {
        return STATUS_CODE_SUCCESS;
    }
};

/*
 *  @brief  Login Success
 */
struct LoginSuccessPacket {
    static constexpr uint32_t id = 2;
    static constexpr uint32_t version = 47;
    static constexpr UniversalPacketName name = ENCRYPT_REQUEST;

    // Decode Encryption Request.
    static StatusCode Decode(LoginSuccessPacket& self, Network::PacketDecoder& decoder) {
        return STATUS_CODE_SUCCESS;
    }

    // Encode Encryption Response.
    static StatusCode Encode(LoginSuccessPacket& self, Network::PacketEncoder& encoder) {
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Handle(LoginSuccessPacket& self, ConnectionContext* context, Network::NetworkCore* networkCore) {
        return STATUS_CODE_SUCCESS;
    }
};

}

namespace Versions {
    using V18_VERSION = Network::SinglePacketVersionList<47,Packets::HandshakePacket, Packets::PingPongPacket, Packets::StatusResponsePacket, Packets::LoginStartPacket>;
}


}
#endif