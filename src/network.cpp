#include <liburing.h>
#include <liburing/io_uring.h>

#include "utils/utils.h"
#include "utils/statuscode.h"

namespace Minecraft {
struct app_io_sq_ring {
    unsigned *head;
    unsigned *tail;
    unsigned *ring_mask;
    unsigned *ring_entries;
    unsigned *flags;
    unsigned *array;
};

struct app_io_cq_ring {
    unsigned *head;
    unsigned *tail;
    unsigned *ring_mask;
    unsigned *ring_entries;
    struct io_uring_cqe *cqes;
};
struct submitter {
    int ring_fd;
    struct app_io_sq_ring sq_ring;
    struct io_uring_sqe *sqes;
    struct app_io_cq_ring cq_ring;
};

StatusCode setup() {

    io_uring_params params;
    //1memset((void*)&params, 0, sizeof(params));

    auto ring_fd = io_uring_setup(1, &params);

    if (ring_fd < 0) {
        Minecraft::Utils::LogMessage(Minecraft::Utils::LOG_TYPE_INFO, "Unable to Setup Network Ring");
        return STATUS_CODE_FAILURE;
    }

    return STATUS_CODE_SUCCESS;
}



}