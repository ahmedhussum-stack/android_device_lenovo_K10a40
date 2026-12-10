LOCAL_PATH := $(call my-dir)

.PHONY: INSTALLED_KERNEL_HEADERS
INSTALLED_KERNEL_HEADERS:
	@mkdir -p $(KERNEL_OUT)/usr/include
	@cp -rf $(LOCAL_PATH)/linux/* $(KERNEL_OUT)/usr/include/ 2>/dev/null || true
