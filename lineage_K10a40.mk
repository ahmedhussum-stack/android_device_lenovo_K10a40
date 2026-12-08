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

# Inherit base Android product configuration.
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_minimal.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base.mk)

# Inherit Android Go defaults if available in this tree.
$(call inherit-product-if-exists, build/target/product/go_defaults_common.mk)
$(call inherit-product-if-exists, build/target/product/go_defaults.mk)

# Inherit some common Lineage stuff.
$(call inherit-product, vendor/lineage/config/common.mk)

# Inherit device configuration.
$(call inherit-product, device/lenovo/K10a40/device_K10a40.mk)

# Boot animation & display scaling
TARGET_SCREEN_WIDTH := 480
TARGET_SCREEN_HEIGHT := 854
TARGET_BOOTANIMATION_HALF_RES := true

PRODUCT_GMS_CLIENTID_BASE := android-lenovo

# Device identifier. This must come after all inclusions.
PRODUCT_DEVICE := K10a40
PRODUCT_NAME := lineage_K10a40
PRODUCT_BRAND := Lenovo
PRODUCT_MANUFACTURER := Lenovo
PRODUCT_MODEL := Lenovo K10a40
PRODUCT_RELEASE_NAME := K10a40

PRODUCT_BUILD_PROP_OVERRIDES += \
    PRODUCT_NAME=K10a40

PRODUCT_PROPERTY_OVERRIDES += \
    ro.config.low_ram=true \
    dalvik.vm.heapsize=128m
