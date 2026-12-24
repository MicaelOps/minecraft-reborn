#ifndef V1_20_6_H
#define V1_20_6_H

#include "versions/modern/modern_configuration_packets.h"
#include "versions/modern/modern_login_packets.h"
#include "versions/modern/modern_packets.h"

namespace Minecraft {

using namespace Minecraft::Network;

namespace Versions {

struct V1_20_6 {
    
    static constexpr size_t VERSION_NUMBER = 766;

    using PacketList = Network::ModernPacketList<

        // Handshake
        Packets::HandshakePacket,

        // Login
        Packets::LoginDisconnectPacket,
        Packets::PingPongPacket,
        Packets::StatusRequestAndResponsePacket,
        Packets::LoginStartPacket,
        Packets::LoginSuccessPacket,
        Packets::LoginAcknowledgementPacket,
        Packets::SetCompressionPacket,

        // Configuration
        Packets::ConfigClientInformationPacket,
        Packets::ConfigCookieRequestPacket,
        Packets::ConfigCookieResponsePacket,
        Packets::ConfigPluginMessageClientboundPacket,
        Packets::ConfigPluginMessageServerboundPacket,
        Packets::ConfigDisconnectPacket,
        Packets::ConfigFinishConfigurationPacket,
        Packets::ConfigKeepAlivePacket,
        Packets::ConfigPingPacket,
        Packets::ConfigPongPacket,
        Packets::ConfigResetChatPacket,
        Packets::ConfigResourcePackResponsePacket,
        Packets::ConfigRegistryDataPacket,
        Packets::ConfigKnownPacksServerboundPacket,
        Packets::ConfigRemoveResourcePackPacket,
        Packets::ConfigCustomClickActionPacket,
        Packets::ConfigAddResourcePackPacket,
        Packets::ConfigAcceptCodeOfConductPacket,
        Packets::ConfigPostEffectsPacket,
        Packets::ConfigStoreCookiePacket,
        Packets::ConfigTransferPacket,
        Packets::ConfigFeatureFlagsPacket,
        Packets::ConfigUpdateTagsPacket,
        Packets::ConfigKnownPacksClientboundPacket,
        Packets::ConfigCustomReportDetailsPacket,
        Packets::ConfigServerLinksPacket,
        Packets::ConfigClearDialogPacket,
        Packets::ConfigShowDialogPacket,
        Packets::ConfigCodeOfConductPacket
    >;
};

}

}

#endif