#ifndef UTILS_H
#define UTILS_H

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
        LogMessage(Minecraft::Utils::LOG_TYPE_ERROR, message);      \
        return Minecraft::STATUS_CODE_FAILURE;                      \
    }                       

#define THROW_IF_MESSAGE(method, message)                           \
    if((method) != Minecraft::STATUS_CODE_SUCCESS) {                \
        LogMessage(Minecraft::Utils::LOG_TYPE_ERROR, message);      \
        throw std::exception();                                     \
    }    

namespace Minecraft {
namespace Utils {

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

}

}
#endif