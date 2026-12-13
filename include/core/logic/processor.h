#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "core/entity/player.h"

#include <memory>
#include <vector>

namespace Minecraft {

class WorldProcessor {

};

class GlobalProcessor {
public:

    GlobalProcessor() = default;


private:

    using PlayerList = std::vector<Player>;
    
    PlayerList  m_players;
    std::vector<std::unique_ptr<WorldProcessor>> m_processors;

};

}
#endif
