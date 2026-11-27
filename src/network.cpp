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


void PrepareNextReceive(io_uring* ring, int sockfd, ConnectionContext* context, bool setTag) {

    if(setTag)
        context->tag = RECEIVE_TAG;

    DEBUG_ONLY(std::cout << "\n Sending a receive with tag: " << static_cast<int>(context->tag) << " expectedPacket: " << static_cast<int>(context->expectedPacket) << " fd: " << context->fd <<"\n");
    io_uring_sqe *sqe = io_uring_get_sqe(ring);
    io_uring_prep_read(sqe, sockfd, context->data, context->size, 0);
    io_uring_sqe_set_data(sqe, context);
    io_uring_submit(ring);
}

StatusCode NetworkCore::SendPacket(PacketEncoder& encoder, int socketfd, bool setTag) {
    ConnectionContext* context;
    
    // TODO: Allow custom size context.
    RETURN_IF_MESSAGE(m_pool.AcquireContext(context), "Unable to acquire Send context.");

    return SendPacket(encoder, context, socketfd, setTag);
}

StatusCode NetworkCore::SendPacket(PacketEncoder& encoder, ConnectionContext* context, int socketfd, bool setTag) {
    if(setTag)
        context->tag = SEND_TAG;

    context->fd = socketfd;

    io_uring_sqe *sqe = io_uring_get_sqe(m_ring);
    io_uring_prep_send(sqe, socketfd, encoder.GetData(), encoder.GetSize(), MSG_NOSIGNAL);
    io_uring_sqe_set_data(sqe, context);

    std::cout << "sent a packet  size" << encoder.GetSize();
    return io_uring_submit(m_ring) == 1 ? STATUS_CODE_SUCCESS : STATUS_CODE_FAILURE;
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

    if( !m_pool.AcquireContext(acceptContext))
    {
        Utils::LogMessage(Utils::LOG_TYPE_WARNING, "Unable to acquire Accept Context.");
        return;
    }

    acceptContext->tag = ACCEPT_TAG;

    // Setting Accept contextes to the accept() operation.
    io_uring_sqe_set_data(sqe, acceptContext);
    io_uring_prep_multishot_accept(sqe, listen_fd, NULL, NULL, 0);

    io_uring_submit(&ring);

    Utils::LogMessage(Utils::LOG_TYPE_INFO, "Listening....");
    m_ring = &ring;

    for(;;) {
        io_uring_cqe *cqe;
        io_uring_wait_cqe(&ring, &cqe);

        auto* context = static_cast<ConnectionContext*>(io_uring_cqe_get_data(cqe));

        if(!context){
            Utils::LogMessage(Utils::LOG_TYPE_ERROR, "A null pointer context made it through?!");
            io_uring_cqe_seen(&ring, cqe);
            continue;
        }

        if (cqe->res < 0) {

            if(cqe->res != -EBADF)
                Utils::LogMessage(Utils::LOG_TYPE_ERROR, "The connection produced an error. Error: {} Tag: {} Expected: {}", cqe->res, static_cast<int>(context->tag),  static_cast<int>(context->expectedPacket));
            
            io_uring_cqe_seen(&ring, cqe);
            context->tag = CLOSE_TAG;
            continue;
        }

        // Packets may decide to overrule this.
        context->doNotRecycle = false;

        // Preserve the tag.
        CONTEXT_STATE oldTag = context->tag;

        switch(oldTag) {

            case ACCEPT_TAG:
                DEBUG_ONLY(Utils::LogMessage(Utils::LOG_TYPE_INFO, "Accepted a connection."));
                m_connections.emplace(cqe->res);
                context->fd = cqe->res;
                break;

            case PACKETNAME_LOOKUP_TAG:
            case RECEIVE_TAG:
            {    
                DEBUG_ONLY(Utils::LogMessage(Utils::LOG_TYPE_INFO, "Got a packet Size {} ", cqe->res));

                PacketDecoder decoder(context->data, cqe->res);
                int length = decoder.readVarInt();
                
                if (length > cqe->res) {
                    Utils::LogMessage(Utils::LOG_TYPE_WARNING, "A big packet appeared.");
                    break;
                }

                if(STATUS_CODE_SUCCESS != m_readPacketFn(decoder, context, this, context->tag == PACKETNAME_LOOKUP_TAG))
                {
                    DEBUG_ONLY(Utils::LogMessage(Utils::LOG_TYPE_ERROR, "Unable to ReadPacket"));
                    context->tag = CLOSE_TAG;
                }
                break;
            }

            default:
                break;
        }

        io_uring_cqe_seen(&ring, cqe);

        // Received instructions to close the connection;
        if(context->tag == CLOSE_TAG)
        {
            m_connections.erase(context->fd);
            shutdown(context->fd, SHUT_RDWR);
            close(context->fd);
            continue;
        }

        ConnectionContext* newContext;

        // Generate new context (that comes with a data buffer) for the recv request
        if (!m_pool.AcquireContext(newContext))
        {
            Utils::LogMessage(Utils::LOG_TYPE_WARNING, "Unable to acquire new context.");
            continue;
        }

        // Packets may have modified the tag to provide extra clues on what packets to expect hence we preserve.
        newContext->tag = context->tag;
        newContext->expectedPacket = context->expectedPacket;
        newContext->fd = context->fd;

        const bool wasAccept = context->tag == ACCEPT_TAG;

        // Transport the socket_fd to the next requests in order to identify the owner of the connection.
        if(wasAccept) 
            newContext->fd = cqe->res;

        // Some packets may want to send a response and therefore we can reuse the context allocated from the previous read.
        else if(!context->doNotRecycle)
            m_pool.returnContext(context);

        // Send a recv request.
        if(oldTag != SEND_TAG)
            PrepareNextReceive(&ring, newContext->fd, newContext, wasAccept);

        // Ensuring we keep accepting new connections.
        if (!(cqe->flags & IORING_CQE_F_MORE)) {
            io_uring_sqe *sqe = io_uring_get_sqe(&ring);
            io_uring_prep_multishot_accept(sqe, listen_fd, NULL, NULL, 0);
            io_uring_sqe_set_data(sqe, acceptContext);
            io_uring_submit(&ring);
        }
        
    }
}

StatusCode NetworkCore::Start(NetworkSettings settings) {

    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd < 0)
     return STATUS_CODE_FAILURE;

    int opt = 1;

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(settings.port);
    addr.sin_addr.s_addr = inet_addr(settings.name.data());

    Utils::LogMessage(Utils::LOG_TYPE_INFO, "Server Address: {}:{}", settings.name, settings.port);

    if (bind(listen_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        Utils::LogMessage(Utils::LOG_TYPE_ERROR, "Unable to bind address.");
        return STATUS_CODE_FAILURE;
    }

    if (listen(listen_fd, 30) < 0) {
        Utils::LogMessage(Utils::LOG_TYPE_ERROR, "Unable to listen on address.");
        return STATUS_CODE_FAILURE;
    }
    
    m_worker = std::jthread(&NetworkCore::NetworkWorker, this, listen_fd);

    return STATUS_CODE_SUCCESS;
}

}

}