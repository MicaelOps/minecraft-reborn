#include "versions/modern/modern_login_packets.h"

#include "core/events/eventids.h"
#include "network/network.h"
#include "network/network_data.h"
#include "server.h"
#include "utils/statuscode.h"
#include "utils/utils.h"
#include "versions/modern/modern_configuration_packets.h"

#include <glaze/glaze.hpp>
#include <glaze/json/generic_fwd.hpp>
#include <glaze/json/write.hpp>

namespace Minecraft {

namespace Packets {

using namespace Minecraft::Network;

// ---------------------------------------------------------------------------
// StatusRequestAndResponsePacket
// ---------------------------------------------------------------------------

StatusCode StatusRequestAndResponsePacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode StatusRequestAndResponsePacket::Encode(Network::PacketEncoder& encoder) {
    std::string json;

    auto errorCtx = glz::write_json(m_response, json);

    if (errorCtx)
        return STATUS_CODE_FAILURE;

    encoder.EncodeString(json);
    return STATUS_CODE_SUCCESS;
}

StatusCode StatusRequestAndResponsePacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    bool isCancelled = false;

    auto& server = Server::Instance();

    m_response.description.text = server->GetSettings().motd;
    m_response.favicon = server->GetSettings().favicon;
    m_response.enforcesSecureChat = false;

    m_response.players.list.clear();

    for (auto& players: server->GetAllPlayers()) {
        m_response.players.list.emplace_back(players.GetName(), "");
    }

    server->CallEvent(Events::SERVER_PING_EVENT_ID, m_response.description.text, m_response.favicon, m_response.players, isCancelled);

    if (isCancelled) {
        context->tag = Network::ContextOpIdentifier::DISCONNECT_TAG;
        return STATUS_CODE_SUCCESS;
    }

    return networkCore->SendPacket(*this, context->m_userConnection, true);
}

// ---------------------------------------------------------------------------
// HandshakePacket
// ---------------------------------------------------------------------------

StatusCode HandshakePacket::Decode(Network::PacketDecoder& decoder) {
    protocolVersion = decoder.readVarInt();
    serverAddress = decoder.readStringView(17);
    port = decoder.readShort();
    state = decoder.readVarInt();
    return STATUS_CODE_SUCCESS;
}

StatusCode HandshakePacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode HandshakePacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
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

// ---------------------------------------------------------------------------
// PingPongPacket
// ---------------------------------------------------------------------------

StatusCode PingPongPacket::Decode(Network::PacketDecoder& decoder) {
    ping = decoder.readLong();
    return STATUS_CODE_SUCCESS;
}

StatusCode PingPongPacket::Encode(Network::PacketEncoder& encoder) {
    encoder.EncodeLong(ping);
    return STATUS_CODE_SUCCESS;
}

StatusCode PingPongPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    networkCore->SendPacket(*this, context->m_userConnection, false);
    context->tag = ContextOpIdentifier::DISCONNECT_TAG;
    return STATUS_CODE_SUCCESS;
}

// ---------------------------------------------------------------------------
// LoginSuccessPacket
// ---------------------------------------------------------------------------

StatusCode LoginSuccessPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode LoginSuccessPacket::Encode(Network::PacketEncoder& encoder) {

    // Game profile uuid, username
    encoder.EncodeUUID(m_uuid);
    encoder.EncodeString(m_playerName);

    // zero properties.
    encoder.EncodeVarInt(0);

    // Weird error handling ?
    encoder.EncodeBool(false);
    return STATUS_CODE_SUCCESS;
}

StatusCode LoginSuccessPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    
    if(m_uuid != context->m_userConnection->m_uuid || m_playerName != context->m_userConnection->m_playerName) {
        LoginDisconnectPacket packet{"Value mismatch."};
        networkCore->SendPacket(packet, context->m_userConnection);
        context->tag = Network::ContextOpIdentifier::DISCONNECT_TAG;
        return STATUS_CODE_SUCCESS;
    }

    DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "Client LoginSuccess."));
    return STATUS_CODE_SUCCESS;
}

// ---------------------------------------------------------------------------
// LoginAcknowledgementPacket
// ---------------------------------------------------------------------------

StatusCode LoginAcknowledgementPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode LoginAcknowledgementPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode LoginAcknowledgementPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "User is logged in. Now Configuration packets will be processed."));
    context->m_userConnection->m_status = UniversalPacketStatus::CONFIGURATION;
    return STATUS_CODE_SUCCESS;
}

// ---------------------------------------------------------------------------
// LoginDisconnectPacket
// ---------------------------------------------------------------------------

StatusCode LoginDisconnectPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode LoginDisconnectPacket::Encode(Network::PacketEncoder& encoder) {
    encoder.EncodeString(glz::write_json(m_info).value());
    return STATUS_CODE_SUCCESS;
}

StatusCode LoginDisconnectPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---------------------------------------------------------------------------
// LoginStartPacket
// ---------------------------------------------------------------------------

StatusCode LoginStartPacket::Decode(Network::PacketDecoder& decoder) {
    playerName = decoder.readStringView(16);
    uuid = decoder.readUUID();
    return STATUS_CODE_SUCCESS;
}

StatusCode LoginStartPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode LoginStartPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {

    bool isCancelled = false;
    std::string disconnectReason;
    Server::Instance()->CallEvent(Events::LOGIN_START_EVENT_ID, playerName, uuid, disconnectReason, isCancelled);

    if(isCancelled) {

        if(!disconnectReason.empty()) {
            LoginDisconnectPacket packet{{disconnectReason}};
            networkCore->SendPacket(packet, context->m_userConnection, false);
        }

        context->tag = Network::ContextOpIdentifier::DISCONNECT_TAG;
    }
    else {

        context->m_userConnection->m_uuid = uuid;
        context->m_userConnection->m_playerName = playerName;
        
        if (Server::Instance()->GetSettings().onlineMode) {
            // TODO: everything.
        }

        else {
            LogMessage(LOG_TYPE_INFO, "Login attempt, {} ({})", playerName, UUIDToString(uuid));

            Player::Properties skinProperties;
            LoginSuccessPacket packet{playerName, uuid, skinProperties};
            return networkCore->SendPacket(packet, context->m_userConnection, true);
        }
    }

    return STATUS_CODE_SUCCESS;
}

// ---------------------------------------------------------------------------
// SetCompressionPacket
// ---------------------------------------------------------------------------

StatusCode SetCompressionPacket::Decode(Network::PacketDecoder& decoder) {
    threshold = decoder.readVarInt();
    return STATUS_CODE_SUCCESS;
}

StatusCode SetCompressionPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode SetCompressionPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

}

}