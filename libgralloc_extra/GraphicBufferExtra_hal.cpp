#define LOG_TAG "GraphicBufferExtra_hal"

#include <stdint.h>
#include <log/log.h>
#include <graphics_mtk_defs.h>
#include <ui/GraphicBufferExtra.h>

extern "C" {

int gralloc_extra_hal_query(buffer_handle_t handle, GRALLOC_EXTRA_GET_CMD cmd, void* data) {
    return gralloc_extra_query(handle, cmd, data);
}

int gralloc_extra_hal_perform(buffer_handle_t handle, GRALLOC_EXTRA_SET_CMD cmd, void* data) {
    return gralloc_extra_perform(handle, cmd, data);
}

int gralloc_extra_hal_setBufParameter(buffer_handle_t handle, GRALLOC_EXTRA_SET_CMD cmd, int value) {
    return gralloc_extra_setBufParameter(handle, cmd, value);
}

int gralloc_extra_hal_getBufParameter(buffer_handle_t handle, GRALLOC_EXTRA_GET_CMD cmd, int* value) {
    return gralloc_extra_getBufParameter(handle, cmd, value);
}

}
