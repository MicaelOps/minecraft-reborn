#ifndef MINECRAFT_SERVER_H
#define MINECRAFT_SERVER_H

#include "core/player.h"
#include "core/processor.h"
#include "network/network.h"
#include "utils/macroes.h"
#include "utils/minecrafttypes.h"

namespace Minecraft {

class MINECRAFT_API Server {
public:


    explicit Server(Network::NetworkCore& networkCore);


    MINECRAFT_API Player GetPlayer(UUID& uuid);

    MINECRAFT_API Player GetPlayer(std::string_view name);

private:

    Network::NetworkCore& m_networkCore;
    
    GlobalProcessor m_mainProcessor;

};

}

#endif