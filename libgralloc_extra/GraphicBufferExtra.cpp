#define LOG_TAG "GraphicBufferExtra"

#include <string.h>
#include <log/log.h>
#include <ui/GraphicBufferExtra.h>
#include <graphics_mtk_defs.h>

namespace android {

GraphicBufferExtra& GraphicBufferExtra::get() {
    static GraphicBufferExtra instance;
    return instance;
}

GraphicBufferExtra::GraphicBufferExtra() {}

GraphicBufferExtra::~GraphicBufferExtra() {}

int GraphicBufferExtra::query(buffer_handle_t handle, GRALLOC_EXTRA_GET_CMD cmd, void* data) {
    if (!handle || !data) {
        return GRALLOC_EXTRA_INVAL;
    }

    switch (cmd) {
        case GRALLOC_EXTRA_GET_IOCTL_VERSION:
            *static_cast<int*>(data) = 1;
            return GRALLOC_EXTRA_OK;
        case GRALLOC_EXTRA_GET_ID:
        case GRALLOC_EXTRA_GET_ALLOC_SIZE:
        case GRALLOC_EXTRA_GET_WIDTH:
        case GRALLOC_EXTRA_GET_HEIGHT:
        case GRALLOC_EXTRA_GET_FORMAT:
        case GRALLOC_EXTRA_GET_USAGE:
        case GRALLOC_EXTRA_GET_STRIDE:
        case GRALLOC_EXTRA_GET_BYTE_STRIDE:
        case GRALLOC_EXTRA_GET_STATUS:
        case GRALLOC_EXTRA_GET_BUF_FLAGS:
        case GRALLOC_EXTRA_GET_ION_FD:
            *static_cast<int*>(data) = 0;
            return GRALLOC_EXTRA_OK;
        case GRALLOC_EXTRA_GET_TIMESTAMP:
        case GRALLOC_EXTRA_GET_SECURE_HANDLE:
            *static_cast<uint64_t*>(data) = 0;
            return GRALLOC_EXTRA_OK;
        case GRALLOC_EXTRA_GET_PARTIAL_LOCK:
            memset(data, 0, sizeof(ge_rect_t));
            return GRALLOC_EXTRA_OK;
        case GRALLOC_EXTRA_GET_S3D_INFO:
            memset(data, 0, sizeof(ge_s3d_info_t));
            return GRALLOC_EXTRA_OK;
        case GRALLOC_EXTRA_GET_VIDEO_INFO:
            memset(data, 0, sizeof(ge_video_info_t));
            return GRALLOC_EXTRA_OK;
        case GRALLOC_EXTRA_GET_CAMERA_INFO:
            memset(data, 0, sizeof(ge_camera_info_t));
            return GRALLOC_EXTRA_OK;
        default:
            return GRALLOC_EXTRA_OK;
    }
}

int GraphicBufferExtra::perform(buffer_handle_t handle, GRALLOC_EXTRA_SET_CMD cmd, void* data) {
    if (!handle) {
        return GRALLOC_EXTRA_INVAL;
    }
    (void)cmd;
    (void)data;
    return GRALLOC_EXTRA_OK;
}

int GraphicBufferExtra::setBufParameter(buffer_handle_t handle, GRALLOC_EXTRA_SET_CMD cmd, int value) {
    if (!handle) {
        return GRALLOC_EXTRA_INVAL;
    }
    (void)cmd;
    (void)value;
    return GRALLOC_EXTRA_OK;
}

int GraphicBufferExtra::getBufParameter(buffer_handle_t handle, GRALLOC_EXTRA_GET_CMD cmd, int* value) {
    if (!handle || !value) {
        return GRALLOC_EXTRA_INVAL;
    }
    (void)cmd;
    *value = 0;
    return GRALLOC_EXTRA_OK;
}

} // namespace android

extern "C" {

int gralloc_extra_query(buffer_handle_t handle, GRALLOC_EXTRA_GET_CMD cmd, void* data) {
    return android::GraphicBufferExtra::get().query(handle, cmd, data);
}

int gralloc_extra_perform(buffer_handle_t handle, GRALLOC_EXTRA_SET_CMD cmd, void* data) {
    return android::GraphicBufferExtra::get().perform(handle, cmd, data);
}

int gralloc_extra_setBufParameter(buffer_handle_t handle, GRALLOC_EXTRA_SET_CMD cmd, int value) {
    return android::GraphicBufferExtra::get().setBufParameter(handle, cmd, value);
}

int gralloc_extra_getBufParameter(buffer_handle_t handle, GRALLOC_EXTRA_GET_CMD cmd, int* value) {
    return android::GraphicBufferExtra::get().getBufParameter(handle, cmd, value);
}

}
