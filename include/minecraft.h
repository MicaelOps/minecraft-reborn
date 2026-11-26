#ifndef MINECRAFT_H
#define MINECRAFT_H

#include "network/network.h"

#include "file_settings.h"

#define APPLICATION_VERSION 0.1

namespace Minecraft {

struct CoreSettings : public Settings { 
public:
    std::string hostname;
    std::string servername;
    std::string motd;
    uint8_t port;
    uint8_t poolsize;
        
    CoreSettings();
};

template<typename Version>
class MinecraftCore {
public:

    MinecraftCore();

    Network::NetworkManager<Version>& GetNetworkManager();
    CoreSettings& GetSettings();

private:
    CoreSettings settings;
    Network::NetworkManager<Version> networkManager;
};

template<typename Version>
inline MinecraftCore<Version>::MinecraftCore()
{
    networkManager.Start({settings.hostname, settings.port, 10});
}

template<typename Version>
inline CoreSettings& MinecraftCore<Version>::GetSettings() {
    return settings;
}

template<typename Version>
inline Network::NetworkManager<Version>& MinecraftCore<Version>::GetNetworkManager() {
    return networkManager;
}

}
#endif
