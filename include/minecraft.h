#ifndef MINECRAFT_H
#define MINECRAFT_H

#include "utils/statuscode.h"

#include "network/network.h"

#include "settings.h"

#define APPLICATION_VERSION 0.1

namespace Minecraft {

class MinecraftCore {

public:

    class CoreSettings : public Settings{ 
    public:
        std::string hostname;
        std::string servername;
        std::string motd;
        uint8_t port;
        uint8_t poolsize;
        
        CoreSettings();
    };
    
    MinecraftCore();

    NetworkManager& GetNetworkManager();
    CoreSettings& GetSettings();

private:
    CoreSettings settings;
    NetworkManager networkManager;
};

extern MinecraftCore* instance;

inline MinecraftCore* GetCore() {
    return instance;
}

inline MinecraftCore::CoreSettings& MinecraftCore::GetSettings() {
    return settings;
}

inline NetworkManager& MinecraftCore::GetNetworkManager() {
    return networkManager;
}

}
#endif
