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

# Telephony & RIL (MT6735M / Dual SIM / lineage-15.1)
# PRODUCT_PACKAGES += \
    android.hardware.radio@1.0 \
    android.hardware.radio.deprecated@1.0 \
    rild

# Telephony & Dual-SIM system properties
# PRODUCT_PROPERTY_OVERRIDES += \
    ro.telephony.default_network=9,9 \
    persist.radio.multisim.config=dsds \
    ro.telephony.sim.count=2 \
    rild.libpath=/system/lib/mtk-ril.so \
    rild.libargs=-d /dev/ttyC0
