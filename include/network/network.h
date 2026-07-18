#ifndef NETWORK_H
#define NETWORK_H

#include "utils/statuscode.h"

#include <thread>

namespace Minecraft {

class NetworkManager {

public:

    struct Settings {
        std::string_view name;
        uint8_t port, poolsize;
    };


    class NetworkException : public std::exception {

        NetworkException(std::string_view message);
    };

    NetworkManager(Settings settings);

    StatusCode SendPacket();

    StatusCode CloseConnection();

private:
    StatusCode Start(Settings& settings);

    std::jthread worker;
};

}

#endif