#include "minecraft.h"
#include "utils/fileparser.h"

#include "schemas/fileschemas.h"

#include <fstream>

namespace Minecraft {

MinecraftCore* instance;


StatusCode LoadBasicConfig() {

    using namespace Utils;

    std::ifstream configFile("settings.config", std::ios_base::in);
     
    LogMessage(LOG_TYPE_INFO, "Loading settings.config...");
   
    if(!configFile) {
            
        LogMessage(LOG_TYPE_WARNING, "Settings file not found! Creating new one...");
            
        // create file
        std::ofstream outputFile("settings.config");

        auto configData = FileParser::SchemaToString(schema, MAIN_SCHEMA_COUNT);
        outputFile.write(configData.data(), configData.size());
        outputFile.close();

        LogMessage(LOG_TYPE_INFO, "Default settings have been written. Please change them as appropriate. For more information, visit the github page ");
        return STATUS_CODE_FAILURE;
    }

    RETURN_IF_MESSAGE(FileParser::Process(configFile, schema, MAIN_SCHEMA_COUNT), "Unable to process Config File");
    return STATUS_CODE_SUCCESS;
}

StatusCode MinecraftCore::run() {

    instance = this;
    
    Utils::LineEntry entries[]
    RETURN_IF_MESSAGE(LoadBasicConfig(), message)
    return STATUS_CODE_SUCCESS;
}

}