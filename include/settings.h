#ifndef SETTINGS_H
#define SETTINGS_H

#include "utils/fileparser.h"
#include "utils/statuscode.h"

#include <span>
#include <string_view>

namespace Minecraft {

class Settings {

public:

    explicit Settings(const std::string_view fileName);

    Settings()=delete;
    Settings(Settings&) = delete;

    Settings& operator=(Settings&) = delete;

    StatusCode Load(std::span<Utils::LineEntry> entries, size_t size);

    std::string_view filename;
};

}

#endif
