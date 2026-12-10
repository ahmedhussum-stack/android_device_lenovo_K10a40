#
# Copyright (C) 2017 The LineageOS Project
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

# Low-RAM overrides. These must stay ABOVE the inherit calls:
# for duplicate properties, the first value wins.
PRODUCT_PROPERTY_OVERRIDES += \
    ro.config.low_ram=true \
    dalvik.vm.heapsize=128m

# Android Go defaults
$(call inherit-product, $(SRC_TARGET_DIR)/product/go_defaults.mk)

# Device configuration (pulls in the AOSP base, telephony, languages and vendor blobs)
$(call inherit-product, device/lenovo/K10a40/device_K10a40.mk)

# LineageOS, small phone variant (includes telephony)
$(call inherit-product, vendor/lineage/config/common_mini_phone.mk)

# Boot animation & display
TARGET_SCREEN_WIDTH := 480
TARGET_SCREEN_HEIGHT := 854
TARGET_BOOTANIMATION_HALF_RES := true

# Device identifier. This must come after all inclusions.
PRODUCT_DEVICE := K10a40
PRODUCT_NAME := lineage_K10a40
PRODUCT_BRAND := Lenovo
PRODUCT_MANUFACTURER := Lenovo
PRODUCT_MODEL := Lenovo K10a40
PRODUCT_RELEASE_NAME := K10a40
PRODUCT_GMS_CLIENTID_BASE := android-lenovo

PRODUCT_BUILD_PROP_OVERRIDES += \
    PRODUCT_NAME=K10a40
