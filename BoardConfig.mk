#
# Copyright (C) 2016 The CyanogenMod Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

# Device path
LOCAL_PATH := device/lenovo/K10a40

# Dont build seperate vendor img
TARGET_COPY_OUT_VENDOR := system/vendor

# Device board elements
include $(LOCAL_PATH)/board/*.mk

# Device vendor board
-include vendor/lenovo/K10a40/BoardConfigVendor.mk

TARGET_SPECIFIC_HEADER_PATH := $(LOCAL_PATH)/include

#######################################################################
# Kernel (Prebuilt from K10a40 stock boot-sign.img)
TARGET_PREBUILT_KERNEL := $(LOCAL_PATH)/kernel
BOARD_PREBUILT_KERNEL_HEADERS := $(LOCAL_PATH)/kernel-headers
TARGET_KERNEL_HEADERS := $(BOARD_PREBUILT_KERNEL_HEADERS)

TARGET_KMODULES := false
BOARD_GLOBAL_CFLAGS += -DDISABLE_HW_ID_MATCH_CHECK
BOARD_MKBOOTIMG_ARGS := --base 0x40000000 --pagesize 2048 --kernel_offset 0x00008000 --ramdisk_offset 0x04000000 --second_offset 0x00f00000 --tags_offset 0x0e000000 --board 1480749018
BOARD_KERNEL_PAGESIZE := 2048
MTK_APPENDED_DTB_SUPPORT := yes
BOARD_KERNEL_IMAGE_NAME := zImage
BOARD_KERNEL_CMDLINE := bootopt=64S3,32N2,32N2 firmware_class.path=/system/vendor/firmware androidboot.selinux=permissive
BOARD_KERNEL_BASE := 0x40000000
BOARD_NAME := 1480749018

# Display Resolution (Lenovo Vibe C2: 480x854)
TARGET_SCREEN_WIDTH := 480
TARGET_SCREEN_HEIGHT := 854

# Disable memcpy opt (for audio libraries)
TARGET_CPU_MEMCPY_OPT_DISABLE := true

# LDPRELOAD
TARGET_LDPRELOAD += libmtk_symbols.so

# EGL
BOARD_EGL_CFG := $(LOCAL_PATH)/configs/egl.cfg
USE_OPENGL_RENDERER := true
BOARD_EGL_WORKAROUND_BUG_10194508 := true

# Flags
BOARD_GLOBAL_CFLAGS += -DNO_SECURE_DISCARD

# Gatekeeper
BOARD_USE_SOFT_GATEKEEPER := true

# Fonts
EXTENDED_FONT_FOOTPRINT := true

# Platform
TARGET_BOARD_PLATFORM := mt6735m
TARGET_NO_BOOTLOADER := true
TARGET_BOOTLOADER_BOARD_NAME := mt6735m

# Legacy blobs
TARGET_NEEDS_PLATFORM_TEXT_RELOCATIONS := true

# HIDL
DEVICE_MANIFEST_FILE := $(LOCAL_PATH)/manifest.xml

# Architecture (32-bit ARM matching K10a40 kernel 32N2)
ARCH := arm
TARGET_ARCH := arm
TARGET_ARCH_VARIANT := armv7-a-neon
TARGET_CPU_ABI := armeabi-v7a
TARGET_CPU_ABI2 := armeabi
TARGET_CPU_VARIANT := cortex-a53
TARGET_CPU_ABI_LIST := armeabi-v7a,armeabi
TARGET_CPU_ABI_LIST_32_BIT := armeabi-v7a,armeabi
BOARD_KERNEL_OFFSET := 0x00008000

# Architecture Extensions
TARGET_CPU_SMP := true
ARCH_ARM_HAVE_NEON := true
ARCH_ARM_HAVE_TLS_REGISTER := true
ARCH_ARM_HAVE_VFP := true

# System.prop
TARGET_SYSTEM_PROP := $(LOCAL_PATH)/system.prop

# Shims (32-bit paths)
TARGET_LD_SHIM_LIBS := /system/lib/libgui.so|/system/vendor/lib/libmtkshim_gui.so:/system/vendor/lib/hw/audio.primary.mt6735m.so|/system/vendor/lib/libmtkshim_audio.so:/system/vendor/lib/libcam.camadapter.so|/system/vendor/lib/libmtkshim_camera.so

# SELinux
SELINUX_IGNORE_NEVERALLOWS := true
BOARD_SEPOLICY_DIRS := $(LOCAL_PATH)/sepolicy

# Block based ota
BLOCK_BASED_OTA := false

# Recovery configuration
BOARD_HAS_RECOVERY_AS_BOOT := false
BOARD_USES_RECOVERY_AS_BOOT := false
TARGET_NO_RECOVERY := false
BOARD_RECOVERY_IMAGE_NAME := recovery.img
TARGET_RECOVERY_FSTAB := $(LOCAL_PATH)/rootdir/recovery.fstab

