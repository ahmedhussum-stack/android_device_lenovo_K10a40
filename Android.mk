LOCAL_PATH := $(call my-dir)

ifeq ($(TARGET_DEVICE),K10a40)
include $(CLEAR_VARS)
LOCAL_MODULE := k10a40_root_mk_guard
LOCAL_MODULE_CLASS := ETC
LOCAL_MODULE_TAGS := optional
include $(BUILD_PHONY_PACKAGE)
endif
