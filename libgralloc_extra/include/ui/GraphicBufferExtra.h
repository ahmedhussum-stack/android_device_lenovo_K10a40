#ifndef ANDROID_UI_GRAPHIC_BUFFER_EXTRA_H
#define ANDROID_UI_GRAPHIC_BUFFER_EXTRA_H

#include <stdint.h>
#include <cutils/native_handle.h>
#include <graphics_mtk_defs.h>

namespace android {

class GraphicBufferExtra {
public:
    static GraphicBufferExtra& get();

    int query(buffer_handle_t handle, GRALLOC_EXTRA_GET_CMD cmd, void* data);
    int perform(buffer_handle_t handle, GRALLOC_EXTRA_SET_CMD cmd, void* data);
    int setBufParameter(buffer_handle_t handle, GRALLOC_EXTRA_SET_CMD cmd, int value);
    int getBufParameter(buffer_handle_t handle, GRALLOC_EXTRA_GET_CMD cmd, int* value);

private:
    GraphicBufferExtra();
    ~GraphicBufferExtra();

    GraphicBufferExtra(const GraphicBufferExtra&);
    GraphicBufferExtra& operator=(const GraphicBufferExtra&);
};

} // namespace android

extern "C" {
int gralloc_extra_query(buffer_handle_t handle, GRALLOC_EXTRA_GET_CMD cmd, void* data);
int gralloc_extra_perform(buffer_handle_t handle, GRALLOC_EXTRA_SET_CMD cmd, void* data);
int gralloc_extra_setBufParameter(buffer_handle_t handle, GRALLOC_EXTRA_SET_CMD cmd, int value);
int gralloc_extra_getBufParameter(buffer_handle_t handle, GRALLOC_EXTRA_GET_CMD cmd, int* value);
}

#endif // ANDROID_UI_GRAPHIC_BUFFER_EXTRA_H
