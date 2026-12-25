#include "versions/modern/modern_configuration_packets.h"

#include "network/network.h"
#include "network/packet/universal_packet_info.h"
#include "utils/utils.h"

namespace Minecraft::Packets {

// ---- ConfigClientInformationPacket ----
StatusCode ConfigClientInformationPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigClientInformationPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigClientInformationPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    
    // TODO: Actually implement the packet lol.
    ConfigFinishConfigurationPacket packet;
    return networkCore->SendPacket(packet, context->m_userConnection, true);
}

// ---- ConfigCookieRequestPacket ----
StatusCode ConfigCookieRequestPacket::Decode(Network::PacketDecoder& decoder) {
    cookieKey = decoder.readStringView(32767);
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigCookieRequestPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigCookieRequestPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {

    
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigCookieResponsePacket ----
StatusCode ConfigCookieResponsePacket::Decode(Network::PacketDecoder& decoder) {
    
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigCookieResponsePacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigCookieResponsePacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigPluginMessageClientboundPacket ----
StatusCode ConfigPluginMessageClientboundPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigPluginMessageClientboundPacket::Encode(Network::PacketEncoder& encoder) {
    encoder.EncodeString(channel);
    encoder.EncodeString(data);
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigPluginMessageClientboundPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigPluginMessageServerboundPacket ----
StatusCode ConfigPluginMessageServerboundPacket::Decode(Network::PacketDecoder& decoder) {
    channel = decoder.readStringView(32767);
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigPluginMessageServerboundPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigPluginMessageServerboundPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {

    if(channel == "minecraft:brand") {
        ConfigPluginMessageClientboundPacket packet = {"minecraft:brand", "Cplusplus67"};
        return networkCore->SendPacket(packet, context->m_userConnection, true);
    }
    std::cout << "Unknown channel " << channel;
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigDisconnectPacket ----
StatusCode ConfigDisconnectPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigDisconnectPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigDisconnectPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigFinishConfigurationPacket ----
StatusCode ConfigFinishConfigurationPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigFinishConfigurationPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigFinishConfigurationPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "Configuration finished, now play."));
    context->m_userConnection->m_status = UniversalPacketStatus::PLAY;
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigKeepAlivePacket ----
StatusCode ConfigKeepAlivePacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigKeepAlivePacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigKeepAlivePacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigPingPacket ----
StatusCode ConfigPingPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigPingPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigPingPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigPongPacket ----
StatusCode ConfigPongPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigPongPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigPongPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigResetChatPacket ----
StatusCode ConfigResetChatPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigResetChatPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigResetChatPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigResourcePackResponsePacket ----
StatusCode ConfigResourcePackResponsePacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigResourcePackResponsePacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigResourcePackResponsePacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigRegistryDataPacket ----
StatusCode ConfigRegistryDataPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigRegistryDataPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigRegistryDataPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigKnownPacksServerboundPacket ----
StatusCode ConfigKnownPacksServerboundPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigKnownPacksServerboundPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigKnownPacksServerboundPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigRemoveResourcePackPacket ----
StatusCode ConfigRemoveResourcePackPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigRemoveResourcePackPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigRemoveResourcePackPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigCustomClickActionPacket ----
StatusCode ConfigCustomClickActionPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigCustomClickActionPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigCustomClickActionPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigAddResourcePackPacket ----
StatusCode ConfigAddResourcePackPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigAddResourcePackPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigAddResourcePackPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigAcceptCodeOfConductPacket ----
StatusCode ConfigAcceptCodeOfConductPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigAcceptCodeOfConductPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigAcceptCodeOfConductPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigPostEffectsPacket ----
StatusCode ConfigPostEffectsPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigPostEffectsPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigPostEffectsPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigStoreCookiePacket ----
StatusCode ConfigStoreCookiePacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigStoreCookiePacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigStoreCookiePacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigTransferPacket ----
StatusCode ConfigTransferPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigTransferPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigTransferPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigFeatureFlagsPacket ----
StatusCode ConfigFeatureFlagsPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigFeatureFlagsPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigFeatureFlagsPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigUpdateTagsPacket ----
StatusCode ConfigUpdateTagsPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigUpdateTagsPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigUpdateTagsPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigKnownPacksClientboundPacket ----
StatusCode ConfigKnownPacksClientboundPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigKnownPacksClientboundPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigKnownPacksClientboundPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigCustomReportDetailsPacket ----
StatusCode ConfigCustomReportDetailsPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigCustomReportDetailsPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigCustomReportDetailsPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigServerLinksPacket ----
StatusCode ConfigServerLinksPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigServerLinksPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigServerLinksPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigClearDialogPacket ----
StatusCode ConfigClearDialogPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigClearDialogPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigClearDialogPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigShowDialogPacket ----
StatusCode ConfigShowDialogPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigShowDialogPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigShowDialogPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

// ---- ConfigCodeOfConductPacket ----
StatusCode ConfigCodeOfConductPacket::Decode(Network::PacketDecoder& decoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigCodeOfConductPacket::Encode(Network::PacketEncoder& encoder) {
    return STATUS_CODE_SUCCESS;
}

StatusCode ConfigCodeOfConductPacket::Handle(ConnectionContext* context, Network::NetworkCore* networkCore) {
    return STATUS_CODE_SUCCESS;
}

}