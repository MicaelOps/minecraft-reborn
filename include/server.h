#ifndef MINECRAFT_SERVER_H
#define MINECRAFT_SERVER_H

#include "core/entity/player.h"
#include "core/logic/processor.h"
#include "utils/file_settings.h"
#include "network/network.h"
#include "utils/macros.h"
#include "utils/minecrafttypes.h"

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

    /** @brief Server is running in offline or online mode authentication. */
    bool onlineMode;

    /**
     * @brief Constructs the default core settings.
     */
    explicit CoreSettings();
};


class Server {
public:

    MINECRAFT_API Server(const Server&) = delete;

    MINECRAFT_API Server& operator=(const Server&) = delete;

    MINECRAFT_API Player* GetPlayer(UUID& uuid);

    MINECRAFT_API Player* GetPlayer(std::string_view name);

    MINECRAFT_API const CoreSettings& GetSettings() const;

    MINECRAFT_API static void Shutdown();

    MINECRAFT_API static std::unique_ptr<Server>& Instance();

    static void Init(Network::NetworkCore& networkCore);

private:

    explicit Server(Network::NetworkCore& networkCore);

    static std::unique_ptr<Server> pInstance;

    Network::NetworkCore& m_networkCore;
    
    GlobalProcessor m_mainProcessor;

    CoreSettings m_settings;
};

inline const CoreSettings& Server::GetSettings() const {
    return m_settings;
}

}

#endif