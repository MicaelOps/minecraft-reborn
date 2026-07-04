#include "settings.h"

namespace Minecraft {



StatusCode Settings::Load(std::span<Utils::LineEntry> entries, size_t size) {
    
    using namespace Utils;

    std::ifstream configFile("settings.config", std::ios_base::in);
     
    LogMessage(LOG_TYPE_INFO, "Loading settings.config...");
   
    if(!configFile) {
            
        LogMessage(LOG_TYPE_WARNING, "Settings file not found! Creating new one...");
            
        // create file
        std::ofstream outputFile("settings.config");


        auto configData = FileParser::SchemaToString(entries, size);
        outputFile.write(configData.data(), configData.size());
        outputFile.close();

        LogMessage(LOG_TYPE_INFO, "Default settings have been written. Please change them as appropriate. For more information, visit the github page ");
        return STATUS_CODE_FAILURE;
    }

    RETURN_IF_MESSAGE(FileParser::Process(configFile, entries, size), "Unable to process entries");
    
    return STATUS_CODE_SUCCESS;

}

}