#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "utils/minecrafttypes.h"

#include <memory>
#include <vector>

namespace Minecraft {

class WorldProcessor {

};

class GlobalProcessor {
public:

    using Processors = std::vector<std::unique_ptr<WorldProcessor>>;

    GlobalProcessor() = default;

    PlayerList& GetPlayers();

private:
    
    PlayerList m_players;
    Processors m_processors;

};

inline PlayerList& GlobalProcessor::GetPlayers() {
    return m_players;
}

}
#endif
