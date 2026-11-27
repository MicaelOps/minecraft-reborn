#ifndef V18_H
#define V18_H

#include "network/datavars_processor.h"
#include "network/network_data.h"
#include "network/packet.h"
#include "utils/statuscode.h"
#include "utils/utils.h"

#include <string>

namespace Minecraft {

namespace Packets {

struct StatusResponsePacket {
    static constexpr uint32_t id = 0;
    static constexpr uint32_t version = 47;
    static constexpr UniversalPacketName name = STATUS_REQUEST;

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
                "name": "1.8.8",
                "protocol": 47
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
        return networkCore->SendPacket(self, context, true);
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
    unsigned int  protocolVersion{0};
    std::string serverAddress{};
    unsigned int port{0};
    unsigned int state{0};

    static StatusCode Decode(HandshakePacket& self, Network::PacketDecoder& decoder) {
        self.protocolVersion = decoder.readVarInt();
        self.serverAddress = decoder.readString();
        self.port = decoder.readShort();
        self.state = decoder.readVarInt();

        return self.state < 3 ? STATUS_CODE_SUCCESS : STATUS_CODE_FAILURE;
    }

    static StatusCode Encode(HandshakePacket& self, Network::PacketEncoder& encoder) {
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Handle(HandshakePacket& self, ConnectionContext* context, Network::NetworkCore* networkCore) {
        if(self.state == STATUS_REQUEST_STATE) {
            context->tag = PACKETNAME_LOOKUP_TAG;
            context->expectedPacket = STATUS_REQUEST;
            return STATUS_CODE_SUCCESS;
        }
    
        return STATUS_CODE_SUCCESS;
    }
};

/*
 *  Both ping and pong requests are handled here.
 *
 *  Client sends a Ping request after the HandshakePacket is successfully handled.
 *  Server must responds with a pong packet for the client to calculate the latency.
 */
struct PingPongPacket {

    static constexpr uint32_t id = 1;
    static constexpr uint32_t version = 47;
    static constexpr UniversalPacketName name = PING_REQUEST;

    uint64_t ping{0};

    static StatusCode Decode(PingPongPacket& self, Network::PacketDecoder& decoder) {
        self.ping = decoder.readVarLong();
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Encode(PingPongPacket& self, Network::PacketEncoder& encoder) {
        encoder.EncodeVarLong(self.ping);
        return STATUS_CODE_SUCCESS;
    }

    static StatusCode Handle(PingPongPacket& self, ConnectionContext* context, Network::NetworkCore* networkCore) {
        // Pong packet
        return networkCore->SendPacket(self);
    }
};

}

namespace Versions {
    using V18_VERSION = Network::SinglePacketVersionList<47,Packets::HandshakePacket, Packets::PingPongPacket, Packets::StatusResponsePacket>;
}


}
#endif