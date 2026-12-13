#ifndef UTILS_H
#define UTILS_H

#include "utils/minecrafttypes.h"
#include <format>
#include <string_view>
#include <iostream>
#include <chrono>

#ifdef DEBUG
    #define DEBUG_ONLY(method) method
#else
    #define DEBUG_ONLY(method)
#endif

#define RETURN_IF(method)     \
    if((method) != Minecraft::STATUS_CODE_SUCCESS) return Minecraft::STATUS_CODE_FAILURE;

#define RETURN_IF_MESSAGE(method, message)                          \
    if((method) != Minecraft::STATUS_CODE_SUCCESS) {                \
        LogMessage(Minecraft::LOG_TYPE_ERROR, message);      \
        return Minecraft::STATUS_CODE_FAILURE;                      \
    }                       

#define THROW_IF_MESSAGE(method, message)                           \
    if((method) != Minecraft::STATUS_CODE_SUCCESS) {                \
        LogMessage(Minecraft::LOG_TYPE_ERROR, message);      \
        throw std::exception();                                     \
    }    

namespace Minecraft {

enum LogLevel : uint8_t {
    LOG_TYPE_WARNING,
    LOG_TYPE_INFO,
    LOG_TYPE_ERROR
};    


inline void PrintCurrentTime() {

    using namespace std::chrono;

    auto now = zoned_time{current_zone(), system_clock::now()}.get_local_time();

    auto today = floor<days>(now);
    hh_mm_ss time{floor<seconds>(now - today)};

    std::cout << "[" << time.hours().count() << ":" << time.minutes().count() << ":" << time.seconds().count() << "] ";
}

inline void LogMessage(const LogLevel& level, std::string_view text) {

    static constexpr std::array<std::string_view, 3> logLabels = {
        "[WARNING]", "[INFO]", "[ERROR]"
    };

    PrintCurrentTime(); // add the time before the msg
    std::cout << logLabels[level]  << " " << text << "\n";
}

template<typename ...Args>
inline void LogMessage(const LogLevel& level, std::string_view text, Args... args){
    LogMessage(level, std::vformat(text, std::make_format_args(args...)));
}

inline std::string UUIDToString(UUID& uuid) {
    constexpr char hex[] = "0123456789abcdef";

    std::string result(36, '-');

    for (std::size_t i = 0, j = 0; i < uuid.size(); ++i)
    {
        if (i == 4 || i == 6 || i == 8 || i == 10)
            ++j;

        result[j++] = hex[uuid[i] >> 4];
        result[j++] = hex[uuid[i] & 0x0F];
    }
    return result;
}

}
#endif