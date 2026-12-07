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

# Inherit from K10a40 device full mk
$(call inherit-product, device/lenovo/K10a40/device_K10a40.mk)

# Inherit some common lineage stuff.
$(call inherit-product, vendor/lineage/config/common_mini_phone.mk)

# Boot animation
TARGET_SCREEN_WIDTH := 480
TARGET_SCREEN_HEIGHT := 854
TARGET_BOOTANIMATION_HALF_RES := true

PRODUCT_GMS_CLIENTID_BASE := android-lenovo

PRODUCT_DEVICE := K10a40
PRODUCT_NAME := lineage_K10a40
PRODUCT_BRAND := Lenovo
PRODUCT_MANUFACTURER := Lenovo
PRODUCT_MODEL := Lenovo K10a40
PRODUCT_RELEASE_NAME := K10a40

PRODUCT_BUILD_PROP_OVERRIDES += \
    PRODUCT_NAME=K10a40

$(call inherit-product, build/target/product/go_defaults.mk)

PRODUCT_PROPERTY_OVERRIDES += \
    ro.config.low_ram=true \
    dalvik.vm.heapsize=256m
