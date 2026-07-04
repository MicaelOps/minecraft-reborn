#ifndef MINECRAFT_H
#define MINECRAFT_H

#include "utils/statuscode.h"
#include <string_view>

namespace Minecraft {



class MinecraftCore {

public:

    struct Settings {
        std::string_view hostname;
        std::string_view servername;
        std::string_view motd;
        uint8_t port;
    };

    MinecraftCore();

    StatusCode run();

    Settings GetSettings();

private:

    StatusCode LoadBasicConfig();
    Settings settings;
};


extern MinecraftCore* instance;

inline MinecraftCore* GetCore() {
        return instance;
    }
}


#endif
