#
# Copyright (C) 2018 The LineageOS Project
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

# Bluetooth (MT6735M / lineage-15.1)
# PRODUCT_PACKAGES += \
    android.hardware.bluetooth@1.0-impl \
    android.hardware.bluetooth@1.0-service \
    bluetooth.default \
    libbt-vendor

# Bluetooth configuration files
# PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/bluetooth/vnd_k10a40.txt:$(TARGET_COPY_OUT_VENDOR)/etc/bluetooth/vnd_k10a40.txt

# Bluetooth system properties
# PRODUCT_PROPERTY_OVERRIDES += \
    bluetooth.hardware.egl=false \
    ro.bluetooth.request_ag_ld_params=false
