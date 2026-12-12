
#ifndef MINECRAFT_H
#define MINECRAFT_H

#include "network/network.h"
#include "file_settings.h"

namespace Minecraft {

/**
 * @brief Stores the core configuration settings.
 *
 * Contains server configuration, including hostname, server name,
 * message of the day, network port and thread pool size.
 */
struct CoreSettings : public Settings {
public:

    /** @brief Server hostname or IP address. */
    std::string hostname;

    /** @brief Name of the Minecraft server. */
    std::string servername;

    /** @brief Server message of the day. */
    std::string motd;

    /** @brief Network port used by the server. */
    int port;

    /** @brief Number of threads allocated to the thread pool. */
    int poolsize;

    /**
     * @brief Constructs the default core settings.
     */
    CoreSettings();
};

/**
 * @brief Main Minecraft server core.
 *
 * Provides access to the server configuration and network manager.
 *
 * @tparam Version Network protocol version used by the core.
 */
template<typename Version>
class MinecraftCore {
public:

    /**
     * @brief Constructs a MinecraftCore instance.
     *
     * Initializes the network manager using the configured hostname
     * and port.
     */
    explicit MinecraftCore();

    /**
     * @brief Retrieves the network manager.
     *
     * @return Reference to the network manager.
     */
    Network::NetworkManager<Version>& GetNetworkManager();

    /**
     * @brief Retrieves the core settings.
     *
     * @return Mutable reference to the core settings.
     */
    CoreSettings& GetSettings();

private:

    /** @brief Core configuration settings. */
    CoreSettings settings;

    /** @brief Network manager associated with this core instance. */
    Network::NetworkManager<Version> networkManager;
};

/**
 * @brief Constructs a MinecraftCore instance.
 *
 * Initializes the network manager with the configured hostname,
 * port and a fixed value of 10.
 *
 * @tparam Version Network protocol version used by the core.
 */
template<typename Version>
inline MinecraftCore<Version>::MinecraftCore()
    : networkManager({settings.hostname, settings.port, 10})
{
}

/**
 * @brief Retrieves the core settings.
 *
 * @tparam Version Network protocol version used by the core.
 * @return Mutable reference to the core settings.
 */
template<typename Version>
inline CoreSettings& MinecraftCore<Version>::GetSettings() {
    return settings;
}

/**
 * @brief Retrieves the network manager.
 *
 * @tparam Version Network protocol version used by the core.
 * @return Reference to the network manager.
 */
template<typename Version>
inline Network::NetworkManager<Version>& MinecraftCore<Version>::GetNetworkManager() {
    return networkManager;
}

}

#endif // MINECRAFT_H
