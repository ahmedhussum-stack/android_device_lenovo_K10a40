LOCAL_PATH := $(call my-dir)

RIL_SUBDIR_MAKEFILES := $(filter-out %/mtk/ril/rild/Android.mk,$(call all-subdir-makefiles))
ifneq ($(RIL_SUBDIR_MAKEFILES),)
include $(RIL_SUBDIR_MAKEFILES)
endif
