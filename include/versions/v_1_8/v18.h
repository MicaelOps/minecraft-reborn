#ifndef V18_H
#define V18_H

#include "network/packet.h"

namespace Minecraft {

namespace Packets {

struct MoveEntity {
    static void function(int a) {

    }
};

}

namespace Versions {
    using V18_VERSION = Network::SinglePacketVersionList<49,Packets::MoveEntity>;
}


}
#endif