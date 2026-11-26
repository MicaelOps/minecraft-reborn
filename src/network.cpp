#include "network/network.h"
#include "network/datavars_processor.h"
#include "network/memorypool_allocator.h"
#include "network/network_data.h"

#include "utils/statuscode.h"
#include "utils/utils.h"

#include <arpa/inet.h>

#include <liburing.h>

#include <netinet/in.h>

namespace Minecraft {

namespace Network {


void PrepareNextReceive(io_uring* ring, int listen_fd, ConnectionContext* context) {
    context->tag = RECEIVE_TAG;
    io_uring_sqe *sqe = io_uring_get_sqe(ring);
    io_uring_prep_read(sqe, listen_fd, context->data, context->size, 0);
    io_uring_sqe_set_data(sqe, context);
    io_uring_submit(ring);
}

StatusCode NetworkCore::SendPacket(char* data, size_t size) {
    ConnectionContext* sendContext;
    
    // TODO: Allow custom size context.
    m_pool.AcquireContext(sendContext);

    return STATUS_CODE_SUCCESS;
}

void NetworkCore::NetworkWorker(int listen_fd) {

    io_uring ring{};
    io_uring_params params{};
    params.flags |= IORING_SETUP_SQPOLL;
    params.sq_thread_idle = 2000;
    io_uring_queue_init_params(1024, &ring, &params);

    //io_uring_setup_buf_ring(&ring, NUM_BUFS, BGID, 0, &err);

    io_uring_sqe *sqe = io_uring_get_sqe(&ring);

    if (!sqe)
        throw NetworkCore::NetworkException("Unable to get SQE");

    // Universal accept context.
    ConnectionContext* acceptContext;

    if(!m_pool.AcquireContext(acceptContext))
    {
        Utils::LogMessage(Utils::LOG_TYPE_WARNING, "Unable to acquire Accept Context.");
        return;
    }

    acceptContext->tag = ACCEPT_TAG;

    // Setting Accept contextes to the accept() operation.
    io_uring_sqe_set_data(sqe, acceptContext);
    io_uring_prep_multishot_accept(sqe, listen_fd, NULL, NULL, 0);

    io_uring_submit(&ring);

    for(;;) {

        io_uring_cqe *cqe;
        io_uring_wait_cqe(&ring, &cqe);

        auto* context = static_cast<ConnectionContext*>(io_uring_cqe_get_data(cqe));

        if(!context){
            Utils::LogMessage(Utils::LOG_TYPE_ERROR, "A null pointer context made it through?!");
            io_uring_cqe_seen(&ring, cqe);
            continue;
        }

        if(cqe->res <0) {
            Utils::LogMessage(Utils::LOG_TYPE_ERROR, "THe connection produced an error.");
            io_uring_cqe_seen(&ring, cqe);
            continue;
        }

        switch(context->tag) {

            case ACCEPT_TAG:
                m_connections.emplace(cqe->res);
                break;
                
            case RECEIVE_TAG:
            {
                std::cout << "got a received";
                PacketDecoder decoder(context->data, cqe->res);
                int length = decoder.readVarInt();
                
                if(length > cqe->res) {
                    Utils::LogMessage(Utils::LOG_TYPE_WARNING, "A big packet appeared.");
                    return;
                }

                m_readPacketFn(decoder);
                [[fallthrough]];
            }

            // Non ACCEPT_TAG Contexts must be recycled.
            default:
                // Clean the context for next use
                context->reset();
                
                // Recycle
                m_pool.returnContext(context);
                break;
        }

        io_uring_cqe_seen(&ring, cqe);

        ConnectionContext* newContext;

        // Generate new context (that comes with a data buffer) for the recv request
        if(!m_pool.AcquireContext(newContext))
        {
            Utils::LogMessage(Utils::LOG_TYPE_WARNING, "Unable to acquire new context.");
            continue;
        }

        // Send a recv request.
        PrepareNextReceive(&ring, listen_fd, newContext);

        if(!(cqe->flags & IORING_CQE_F_MORE)) {
            io_uring_sqe *sqe = io_uring_get_sqe(&ring);
            io_uring_prep_multishot_accept(sqe, listen_fd, NULL, NULL, 0);
            io_uring_sqe_set_data(sqe, acceptContext);
            io_uring_submit(&ring);
        }
    }
}

StatusCode NetworkCore::Start(NetworkSettings settings) {

    Utils::LogMessage(Utils::LOG_TYPE_INFO, "Loading Network components...");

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
    
    m_worker = std::jthread(&NetworkCore::NetworkWorker, this, listen_fd);
    return STATUS_CODE_SUCCESS;
}

}

}