#ifndef MINECRAFT_H
#define MINECRAFT_H

#include "utils/statuscode.h"

#include "settings.h"
#include <string_view>

namespace Minecraft {




class MinecraftCore {

public:

    class CoreSettings : public Settings{ 
    public:
        std::string_view hostname;
        std::string_view servername;
        std::string_view motd;
        uint8_t port;
        
        CoreSettings();
    };

    StatusCode run();

    CoreSettings& GetSettings();

private:

    CoreSettings settings;

};

extern MinecraftCore* instance;


inline MinecraftCore* GetCore() {
        return instance;
}


inline MinecraftCore::CoreSettings& MinecraftCore::GetSettings() {
        return settings;
}
}
#endif
