#ifndef NETWORK_H
#define NETWORK_H

#include "network/server_connection.h"
#include "utils/statuscode.h"

#include <string_view>

namespace Minecraft {

class NetworkManager {

public:

    explicit NetworkManager(std::string_view hostname, int port);

    StatusCode SendPacket();

    StatusCode CloseConnection();

private:

    Server server;
};

}

#endif