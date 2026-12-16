/*
 * Copyright (C) 2016 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef MTK_GRALLOC_EXTRA_DEVICE_H
#define MTK_GRALLOC_EXTRA_DEVICE_H

#include <errno.h>
#include <stdint.h>
#include <sys/cdefs.h>
#include <sys/types.h>

#include <system/window.h>
#include <hardware/hardware.h>
#include <hardware/gralloc.h>

#include <ui/gralloc_extra.h>

__BEGIN_DECLS

#ifndef GRALLOC_HARDWARE_EXTRA
#define GRALLOC_HARDWARE_EXTRA "extra"
#endif

typedef struct extra_device_t {
    struct hw_device_t common;

    /* Deprecated methods and struct START */
    int (*getIonFd)(struct extra_device_t* dev, buffer_handle_t handle, int *idx, int *num);
    int (*getBufInfo)(struct extra_device_t *dev, buffer_handle_t handle, gralloc_buffer_info_t* bufInfo);
    int (*getSecureBuffer)(struct extra_device_t* dev, buffer_handle_t handle, int *type, int *hBuffer);
    int (*setBufParameter)(struct extra_device_t* dev, buffer_handle_t handle, int mask, int value);
    int (*getMVA)(struct extra_device_t* dev, buffer_handle_t handle, int32_t *mvaddr);
    int (*setBufInfo)(struct extra_device_t* dev, buffer_handle_t handle, const char* str);
    /* Deprecated methods and struct END */

    int (*query)(struct extra_device_t* dev,
        buffer_handle_t handle, GRALLOC_EXTRA_ATTRIBUTE_QUERY attribute, void * out_pointer);

    int (*perform)(struct extra_device_t* dev,
        buffer_handle_t handle, GRALLOC_EXTRA_ATTRIBUTE_PERFORM attribute, void * in_pointer);

    void* reserved_proc[2];
} extra_device_t;

/* Convenience APIs for opening and closing the extra device */
static inline int gralloc_extra_open(const struct hw_module_t* module,
        struct extra_device_t** device) {
    if (!module || !module->methods || !module->methods->open || !device) {
        return -EINVAL;
    }
    return module->methods->open(module,
            GRALLOC_HARDWARE_EXTRA, (struct hw_device_t**)device);
}

static inline int gralloc_extra_close(struct extra_device_t* device) {
    if (!device || !device->common.close) {
        return -EINVAL;
    }
    return device->common.close(&device->common);
}

/* Common helper to initialize sf_info */
int gralloc_extra_sf_init(buffer_handle_t handle, gralloc_extra_ion_sf_info_t * sf_info);

__END_DECLS

#endif /* MTK_GRALLOC_EXTRA_DEVICE_H */
