#include "core/minecraftcore.h"

#include "utils/fileparser.h"

#include "schemas/fileschemas.h"
#include "utils/utils.h"



namespace Minecraft {

// Setup the main settings enum
FILE_SCHEMA_ENTRY_IDENTIFIER_SETUP(MAIN_SETTINGS_FILE_SCHEMA(FILE_SCHEMA_ENTRY_ERASER), MAIN)

CoreSettings::CoreSettings() : Minecraft::Settings("settings.config") {
    Utils::LineEntry entries[] = {MAIN_SETTINGS_FILE_SCHEMA(FILE_SCHEMA_ENTRY_RESOLVER)};

    THROW_IF_MESSAGE(Load(entries, MAIN_SCHEMA_COUNT), "Unable to load main settings");

    // Basic Settings
    servername = std::get<std::string>(entries[SETTINGS_SERVER_NAME].value);
    motd = std::get<std::string>(entries[SETTINGS_SERVER_MOTD].value);

    // Network Settings
    hostname = std::get<std::string>(entries[SETTINGS_NETWORK_HOSTNAME].value);
    port = std::get<int>(entries[SETTINGS_NETWORK_PORT].value);
    poolsize = std::get<int>(entries[SETTINGS_NETWORK_POOLSIZE].value);
}

}