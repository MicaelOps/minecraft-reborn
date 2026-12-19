#ifndef MINECRAFT_SERVER_H
#define MINECRAFT_SERVER_H

#include "core/entity/player.h"
#include "core/events/events.h"
#include "core/logic/processor.h"
#include "utils/file_settings.h"
#include "network/network.h"
#include "utils/macros.h"
#include "utils/minecrafttypes.h"
#include <cstdint>
#include <string_view>
#include <utility>

namespace Minecraft {


/**
 * @brief Stores the core configuration settings.
 *
 * Contains server configuration, including hostname, server name,
 * message of the day, network port and thread pool size.
 */
struct MINECRAFT_API ServerSettings : public Settings {
public:

    /** @brief Server hostname or IP address. */
    std::string hostname;

    /** @brief Name of the Minecraft server. */
    std::string servername;

    /** @brief Server message of the day. */
    std::string motd;

    std::string favicon;
    
    uint16_t maxOnline;

    /** @brief Network port used by the server. */
    uint16_t port;

    /** @brief Number of threads allocated to the thread pool. */
    uint16_t poolsize;

    /** @brief Server is running in offline or online mode authentication. */
    bool onlineMode;

    /**
     * @brief Constructs the default core settings.
     */
    explicit ServerSettings();
};


class Server {
public:

    MINECRAFT_API Server(const Server&) = delete;

    MINECRAFT_API Server& operator=(const Server&) = delete;

    MINECRAFT_API Player* GetPlayer(UUID& uuid);

    MINECRAFT_API Player* GetPlayer(std::string_view name);

    MINECRAFT_API PlayerList& GetAllPlayers();

    MINECRAFT_API ServerSettings& GetSettings();

    template<typename... Args>
    MINECRAFT_API inline void registerEvent(uint8_t id, int priority, EventCallback<Args...>::EventCallbackFn eventFn) {
        m_eventManager.AddCallback<Args...>(id, priority, eventFn);
    }

    template<typename... Args>
    MINECRAFT_API inline void CallEvent(uint8_t id, Args&&... args) {
        m_eventManager.CallAllCallbacks(id, std::forward<Args>(args)...);
    }

    MINECRAFT_API static void Shutdown();

    MINECRAFT_API static std::unique_ptr<Server>& Instance();

    static void Init(Network::NetworkCore& networkCore);

private:

    explicit Server(Network::NetworkCore& networkCore);

    static std::unique_ptr<Server> pInstance;

    ServerSettings m_settings;


    EventManager m_eventManager;

    Network::NetworkCore& m_networkCore;
    
    GlobalProcessor m_mainProcessor;
};

inline ServerSettings& Server::GetSettings() {
    return m_settings;
}

}

#endif