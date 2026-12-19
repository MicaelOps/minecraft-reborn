#include "server.h"

#include "utils/fileparser.h"

#include "schemas/fileschemas.h"

#include <cassert>
#include <memory>

namespace Minecraft {

std::unique_ptr<Server> Server::pInstance;

Player* Server::GetPlayer(UUID& uuid) {
    return nullptr;
}

Player* Server::GetPlayer(std::string_view name) {
    return nullptr;
}

PlayerList& Server::GetAllPlayers() {
    return m_mainProcessor.GetPlayers();
}

void Server::Shutdown() {

}

std::unique_ptr<Server>& Server::Instance() {
    assert(pInstance);
    return pInstance;
}

void Server::Init(Network::NetworkCore& networkCore) {
    pInstance.reset(new Server(networkCore));
}

Server::Server(Network::NetworkCore& networkCore)
    : m_networkCore(networkCore)
{
    m_networkCore.Start({m_settings.hostname, m_settings.port, 10});
}


// Setup the main settings enum
FILE_SCHEMA_ENTRY_IDENTIFIER_SETUP(MAIN_SETTINGS_FILE_SCHEMA(FILE_SCHEMA_ENTRY_ERASER), MAIN)

ServerSettings::ServerSettings() : Settings("settings.config") {
    Utils::LineEntry entries[] = {MAIN_SETTINGS_FILE_SCHEMA(FILE_SCHEMA_ENTRY_RESOLVER)};

    THROW_IF_MESSAGE(Load(entries, MAIN_SCHEMA_COUNT), "Unable to load main settings");

    // Basic Settings
    servername = std::get<std::string>(entries[SETTINGS_SERVER_NAME].value);
    motd = std::get<std::string>(entries[SETTINGS_SERVER_MOTD].value);
    favicon = std::get<std::string>(entries[SETTINGS_SERVER_FAVICON].value);

    maxOnline = std::get<int>(entries[SETTINGS_SERVER_MAXONLINE].value);

    onlineMode = std::get<std::string>(entries[SETTINGS_SERVER_ONLINE_MODE].value) == "true";

    // Network Settings
    hostname = std::get<std::string>(entries[SETTINGS_NETWORK_HOSTNAME].value);
    port = std::get<int>(entries[SETTINGS_NETWORK_PORT].value);
    poolsize = std::get<int>(entries[SETTINGS_NETWORK_POOLSIZE].value);

}

}