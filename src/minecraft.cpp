#include "minecraft.h"

#include "utils/fileparser.h"

#include "schemas/fileschemas.h"



namespace Minecraft {

MinecraftCore* instance;

// Setup the main settings enum
FILE_SCHEMA_ENTRY_IDENTIFIER_SETUP(MAIN_SETTINGS_FILE_SCHEMA(FILE_SCHEMA_ENTRY_ERASER), MAIN)

StatusCode MinecraftCore::run() {

    instance = this;

    Utils::LogMessage(Utils::LOG_TYPE_INFO, std::format("Hostname is {}", GetSettings().hostname));

    return STATUS_CODE_SUCCESS;
}


MinecraftCore::CoreSettings::CoreSettings() : Settings("settings.config") {
    Utils::LineEntry entries[] = {MAIN_SETTINGS_FILE_SCHEMA(FILE_SCHEMA_ENTRY_RESOLVER)};

    THROW_IF_MESSAGE(Load(entries, MAIN_SCHEMA_COUNT), "Unable to main settings");

    hostname = std::get<std::string>(entries[SETTINGS_HOSTNAME].value);
    servername = std::get<std::string>(entries[SETTINGS_SERVER_NAME].value);
    motd = std::get<std::string>(entries[SETTINGS_SERVER_MOTD].value);
    port = std::get<int>(entries[SETTINGS_NETWORK_PORT].value);
}

}