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

# Recovery (MT6735M / lineage-15.1)
# PRODUCT_PACKAGES += \
    recovery \
    adbd \
    healthd \
    libf2fs_fmt_host \
    mkfs.f2fs \
    fsck.f2fs \
    mke2fs \
    e2fsck

# Recovery & fstab properties
# PRODUCT_PROPERTY_OVERRIDES += \
    ro.recovery.ui.margin_height=0 \
    ro.recovery.ui.margin_width=0
