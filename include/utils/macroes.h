#ifndef MACROES_H
#define MACROES_H

#if defined(_WIN32) || defined(_WIN64)
    #ifdef LIBRARY_EXPORTS
        #define MINECRAFT_API __declspec(dllexport)
    #else
        #define MINECRAFT_API __declspec(dllimport)
    #endif
#elif defined(__GNUC__) || defined(__clang__)
    #define MINECRAFT_API __attribute__((visibility("default")))
#else
    #define MINECRAFT_API
#endif


#endif