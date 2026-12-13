#include "utils/file_settings.h"
#include <string_view>

namespace Minecraft {

Settings::Settings(const std::string_view fileName)
    : filename(fileName) {
}

StatusCode Settings::Load(std::span<Utils::LineEntry> entries, size_t size) {
    
    using namespace Utils;

    std::ifstream configFile(std::string(filename), std::ios_base::in);
     
    LogMessage(LOG_TYPE_INFO, std::format("Loading {}", filename));
   
    if(!configFile) {
            
        LogMessage(LOG_TYPE_WARNING, "File not found! Creating new one...");
            
        // create file
        std::ofstream outputFile((std::string(filename)));

        auto configData = FileParser::SchemaToString(entries, size);
        outputFile.write(configData.data(), configData.size());
        outputFile.close();

        return STATUS_CODE_FAILURE;
    }

    RETURN_IF_MESSAGE(FileParser::Process(configFile, entries, size), "Unable to process entries");
    
    return STATUS_CODE_SUCCESS;

}

}