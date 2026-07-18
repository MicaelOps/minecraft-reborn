#include "network/network.h"
#include "network/server_connection.h"

#include "utils/statuscode.h"
#include "utils/utils.h"

#include <arpa/inet.h>

#include <liburing.h>

#include <netinet/in.h>

namespace Minecraft {

void NetworkWorker(int listen_fd) {

    io_uring ring{};
    io_uring_params params{};
    params.flags |= IORING_SETUP_SQPOLL;
    params.sq_thread_idle = 2000;
    io_uring_queue_init_params(1024, &ring, &params);

    io_uring_sqe *sqe = io_uring_get_sqe(&ring);

    if (!sqe)
        return;

    io_uring_prep_multishot_accept(sqe, listen_fd, NULL, NULL, 0);
    io_uring_sqe_set_data64(sqe, CONTEXT_TAGS::ACCEPT_TAG);

    io_uring_submit(&ring);

    for(;;) {

    }
}


NetworkManager::NetworkManager(NetworkManager::Settings settings) {
    Utils::LogMessage(Utils::LOG_TYPE_INFO, "Loading Network components...");
    THROW_IF_MESSAGE(Start(settings), "unable to load Network Components!");
}

StatusCode NetworkManager::SendPacket() {
    return STATUS_CODE_SUCCESS;
}

StatusCode NetworkManager::CloseConnection() {
    return STATUS_CODE_SUCCESS;
}

StatusCode NetworkManager::Start(Settings& settings) {

    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd < 0)
     return STATUS_CODE_FAILURE;

    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(settings.port);
    addr.sin_addr.s_addr = inet_addr(settings.name.data());

    if (bind(listen_fd, (sockaddr*)&addr, sizeof(addr)) < 0) 
        return STATUS_CODE_FAILURE;

    if (listen(listen_fd, 30) < 0)
        return STATUS_CODE_FAILURE;
    
    worker = std::jthread(NetworkWorker, listen_fd);
    return STATUS_CODE_SUCCESS;
}

}