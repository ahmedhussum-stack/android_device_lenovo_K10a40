#ifndef __GRAPHICS_MTK_DEFS_H__
#define __GRAPHICS_MTK_DEFS_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    GRALLOC_EXTRA_BIT_NONE = 0,
    GRALLOC_EXTRA_BIT_DIRTY = 1 << 0,
    GRALLOC_EXTRA_BIT_FLUSH = 1 << 1,
    GRALLOC_EXTRA_BIT_LOCK = 1 << 2,
    GRALLOC_EXTRA_BIT_SECURE = 1 << 3,
} GRALLOC_EXTRA_BIT_MASK;

typedef enum {
    GRALLOC_EXTRA_GET_IOCTL_VERSION = 0,
    GRALLOC_EXTRA_GET_ID = 1,
    GRALLOC_EXTRA_GET_ALLOC_SIZE = 2,
    GRALLOC_EXTRA_GET_WIDTH = 3,
    GRALLOC_EXTRA_GET_HEIGHT = 4,
    GRALLOC_EXTRA_GET_FORMAT = 5,
    GRALLOC_EXTRA_GET_USAGE = 6,
    GRALLOC_EXTRA_GET_STRIDE = 7,
    GRALLOC_EXTRA_GET_BYTE_STRIDE = 8,
    GRALLOC_EXTRA_GET_STATUS = 9,
    GRALLOC_EXTRA_GET_BUF_FLAGS = 10,
    GRALLOC_EXTRA_GET_ION_FD = 11,
    GRALLOC_EXTRA_GET_TIMESTAMP = 12,
    GRALLOC_EXTRA_GET_SECURE_HANDLE = 13,
    GRALLOC_EXTRA_GET_PARTIAL_LOCK = 14,
    GRALLOC_EXTRA_GET_YCbCr = 15,
    GRALLOC_EXTRA_GET_S3D_INFO = 16,
    GRALLOC_EXTRA_GET_VIDEO_INFO = 17,
    GRALLOC_EXTRA_GET_CAMERA_INFO = 18,
    GRALLOC_EXTRA_GET_UI_INFO = 19,
    GRALLOC_EXTRA_GET_AUX_INFO = 20,
    GRALLOC_EXTRA_GET_MAX
} GRALLOC_EXTRA_GET_CMD;

typedef enum {
    GRALLOC_EXTRA_SET_IOCTL_VERSION = 0,
    GRALLOC_EXTRA_SET_ID = 1,
    GRALLOC_EXTRA_SET_ALLOC_SIZE = 2,
    GRALLOC_EXTRA_SET_WIDTH = 3,
    GRALLOC_EXTRA_SET_HEIGHT = 4,
    GRALLOC_EXTRA_SET_FORMAT = 5,
    GRALLOC_EXTRA_SET_USAGE = 6,
    GRALLOC_EXTRA_SET_STRIDE = 7,
    GRALLOC_EXTRA_SET_BYTE_STRIDE = 8,
    GRALLOC_EXTRA_SET_STATUS = 9,
    GRALLOC_EXTRA_SET_BUF_FLAGS = 10,
    GRALLOC_EXTRA_SET_ION_FD = 11,
    GRALLOC_EXTRA_SET_TIMESTAMP = 12,
    GRALLOC_EXTRA_SET_SECURE_HANDLE = 13,
    GRALLOC_EXTRA_SET_PARTIAL_LOCK = 14,
    GRALLOC_EXTRA_SET_YCbCr = 15,
    GRALLOC_EXTRA_SET_S3D_INFO = 16,
    GRALLOC_EXTRA_SET_VIDEO_INFO = 17,
    GRALLOC_EXTRA_SET_CAMERA_INFO = 18,
    GRALLOC_EXTRA_SET_UI_INFO = 19,
    GRALLOC_EXTRA_SET_AUX_INFO = 20,
    GRALLOC_EXTRA_SET_MAX
} GRALLOC_EXTRA_SET_CMD;

typedef struct {
    int x;
    int y;
    int width;
    int height;
} ge_rect_t;

typedef struct {
    int u32Features;
    int u32Flags;
    int u32Width;
    int u32Height;
    int u32VideoWidth;
    int u32VideoHeight;
    int u32ColorFormat;
    int u32Status;
    int u32ErrorCode;
    int u32Reserved[16];
} ge_video_info_t;

typedef struct {
    int u32Features;
    int u32Flags;
    int u32Width;
    int u32Height;
    int u32Format;
    int u32Status;
    int u32Reserved[16];
} ge_camera_info_t;

typedef struct {
    int s3d_mode;
    int reserved[8];
} ge_s3d_info_t;

typedef struct {
    int width;
    int height;
    int format;
    int usage;
    int stride;
    int byte_stride;
    int alloc_size;
    int ion_fd;
    int status;
    int buf_flags;
    uint64_t timestamp;
    uint64_t secure_handle;
    ge_rect_t partial_lock_rect;
    ge_video_info_t video_info;
    ge_camera_info_t camera_info;
    ge_s3d_info_t s3d_info;
    char name[64];
} ge_buffer_info_t;

enum {
    GRALLOC_EXTRA_OK = 0,
    GRALLOC_EXTRA_ERROR = -1,
    GRALLOC_EXTRA_INVAL = -2,
    GRALLOC_EXTRA_NO_MEM = -3,
    GRALLOC_EXTRA_NOT_SUPPORTED = -4,
};

#ifdef __cplusplus
}
#endif

#endif /* __GRAPHICS_MTK_DEFS_H__ */
