#include <liburing.h>
#include <liburing/io_uring.h>

#include "utils/utils.h"
#include "utils/statuscode.h"

namespace Minecraft {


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