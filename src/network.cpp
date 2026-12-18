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

StatusCode NetworkCore::SendReceive(ConnectionContext* context) {

    context->tag = RECEIVE_TAG;

    io_uring_sqe *sqe = io_uring_get_sqe(m_ring);
    io_uring_prep_recv(sqe, context->m_userConnection->m_fd, context->data, context->size, 0);
    io_uring_sqe_set_data(sqe, context);

    DEBUG_ONLY(LogMessage(LOG_TYPE_INFO,  "Sending a receive with tag: {} expectedPacket: {} fd: {}",static_cast<int>(context->tag),
        static_cast<int>(context->m_userConnection->m_expectedPacket), context->m_userConnection->m_fd));

    return io_uring_submit(m_ring) >= 0 ? STATUS_CODE_SUCCESS : STATUS_CODE_FAILURE;
}

StatusCode NetworkCore::SendPacket(PacketEncoder& encoder, ConnectionContext* context, bool isQueued) {

    context->tag = SEND_TAG;
    
    io_uring_sqe *sqe = io_uring_get_sqe(m_ring);
    io_uring_prep_send(sqe,  context->m_userConnection->m_fd, encoder.GetData(), encoder.GetSize(), MSG_NOSIGNAL);
    io_uring_sqe_set_data(sqe, context);

    DEBUG_ONLY(LogMessage(LOG_TYPE_INFO,  "sent a packet size {}", encoder.GetSize()));
    return isQueued ? STATUS_CODE_SUCCESS : io_uring_submit(m_ring) >= 0 ? STATUS_CODE_SUCCESS : STATUS_CODE_FAILURE;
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
    ConnectionContext acceptContext;

    acceptContext.tag = ACCEPT_TAG;

    // Setting Accept contextes to the accept() operation.
    io_uring_sqe_set_data(sqe, &acceptContext);
    io_uring_prep_multishot_accept(sqe, listen_fd, NULL, NULL, 0);

    io_uring_submit(&ring);

    LogMessage(LOG_TYPE_INFO, "Listening....");
    
    MemoryPool<Connection, 1000> connectionsPool;

    m_ring = &ring;

    for(;;) {
        io_uring_cqe *cqe;
        io_uring_wait_cqe(&ring, &cqe);

        auto* context = static_cast<ConnectionContext*>(io_uring_cqe_get_data(cqe));

        if (!context){
            LogMessage(LOG_TYPE_ERROR, "A null pointer context made it through?!");
            io_uring_cqe_seen(&ring, cqe);
            continue;
        }

        // Preserve the values.
        const auto oldTag = context->tag;
        const auto cqeRes = cqe->res;
        const auto cqeFlags = cqe->flags;

        DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "CQE tag={} res={} flags={} fd={}", static_cast<int>(context->tag), cqe->res, cqe->flags, context->tag == ACCEPT_TAG ? cqeRes : context->m_userConnection->m_fd));

        io_uring_cqe_seen(&ring, cqe);

        const auto closeConnection = [&](ConnectionContext* disconnectContext) {

            const auto fd = disconnectContext->m_userConnection->m_fd;
            
            // TODO: Delete connections from worlds.
            if (m_connections.erase(fd)) {
                DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "Closing connection."));
                shutdown(fd, SHUT_RDWR);
                close(fd);
            }

            if (oldTag != ACCEPT_TAG) {
                disconnectContext->reset();
                m_pool.returnContext(disconnectContext);
            }
        };

        if (oldTag == ACCEPT_TAG) {

            if (cqeRes >= 0) {
                
                Connection* userConnection = nullptr;
                ConnectionContext* recvCtx = nullptr;
                
                const bool successRecvCtx = m_pool.AcquireContext(recvCtx);
                const bool successUserCtx = connectionsPool.AcquireContext(userConnection);

                // Generate the read context for this connection.
                if (successUserCtx && successRecvCtx) {

                    m_connections.emplace(cqeRes);
                
                    userConnection->m_fd = cqeRes;
                    recvCtx->m_userConnection = userConnection;
                
                    SendReceive(recvCtx);

                } else {

                    if(successRecvCtx)
                        m_pool.returnContext(recvCtx);

                    if(successUserCtx)
                        connectionsPool.returnContext(userConnection);

                    close(cqeRes);
                    LogMessage(LOG_TYPE_ERROR, "Unable to acquire context for a new connection.");
                }
            }

            // Accept more connections.
            if (!(cqeFlags & IORING_CQE_F_MORE)) {
                io_uring_sqe* s = io_uring_get_sqe(&ring);
                io_uring_prep_multishot_accept(s, listen_fd, NULL, NULL, 0);
                io_uring_sqe_set_data(s, &acceptContext);
                io_uring_submit(&ring);
            }
            continue;
        }

        // Checking if recv or send returned an error. 
        if (cqeRes < 0 || (oldTag == RECEIVE_TAG && cqeRes == 0)) {
            closeConnection(context);
            continue;
        }

        // Send requests dont need to be reused. 
        if (oldTag == SEND_TAG) {
            context->reset();
            m_pool.returnContext(context);
            continue;
        }

        DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "Got a packet Size {} ", cqeRes));

        // Print packet in hex
        DEBUG_ONLY(
            {
                for(size_t i = 0; i < cqeRes; i++) {
                    printf("%02X ", static_cast<unsigned char>(context->data[i]));
                }
                printf("\n");
            }
        );

        {
            // Read the packets.

            // A single recv() can contain multiple packets hence we track how much we consumed.
            size_t bytesConsumed = 0;

            while(bytesConsumed < cqeRes && context->tag != DISCONNECT_TAG) {

                PacketDecoder decoder(context->data + bytesConsumed, cqeRes);
                
                // No real use yet.
                const int length = decoder.readVarInt();

                if (!decoder.ok() || STATUS_CODE_SUCCESS != m_readPacketFn(decoder, context, this, context->m_userConnection->m_expectedPacket != NONE_PACKET_NAME))
                {
                    DEBUG_ONLY(LogMessage(LOG_TYPE_ERROR, "Unable to read packet"));
                    context->tag = DISCONNECT_TAG;
                    break;
                }

                bytesConsumed+=decoder.position();
                
                DEBUG_ONLY(LogMessage(LOG_TYPE_INFO, "Bytes consumed {}", decoder.position()));
            }
        }

        if(context->tag == DISCONNECT_TAG) {
            closeConnection(context);
            continue;
        }

        // Clear buffer
        memset(context->data, 0, context->originalSize);

        SendReceive(context);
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

    LogMessage(LOG_TYPE_INFO, "Server Address: {}:{}", settings.name, settings.port);

    if (bind(listen_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        LogMessage(LOG_TYPE_ERROR, "Unable to bind address.");
        return STATUS_CODE_FAILURE;
    }

    if (listen(listen_fd, 30) < 0) {
        LogMessage(LOG_TYPE_ERROR, "Unable to listen on address.");
        return STATUS_CODE_FAILURE;
    }
    
    m_worker = std::jthread(&NetworkCore::NetworkWorker, this, listen_fd);

    return STATUS_CODE_SUCCESS;
}

}

}