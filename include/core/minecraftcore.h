
#ifndef MINECRAFT_H
#define MINECRAFT_H

#include "server.h"
#include "network/network.h"

namespace Minecraft {

template<typename Version>
class MinecraftCore {
public:

    explicit MinecraftCore();

    ~MinecraftCore();

    Network::NetworkManager<Version>& GetNetworkManager();

private:

    /** @brief Network manager associated with this core instance. */
    Network::NetworkManager<Version> m_networkManager;
};

template<typename Version>
inline MinecraftCore<Version>::MinecraftCore()
    : m_networkManager()
{
    Server::Init(m_networkManager.GetCore());
}

template<typename Version>
MinecraftCore<Version>::~MinecraftCore()
{
    Server::Shutdown();
}

/**
 * @brief Retrieves the network manager.
 *
 * @tparam Version Network protocol version used by the core.
 * @return Reference to the network manager.
 */
template<typename Version>
inline Network::NetworkManager<Version>& MinecraftCore<Version>::GetNetworkManager() {
    return m_networkManager;
}

}

#endif // MINECRAFT_H
