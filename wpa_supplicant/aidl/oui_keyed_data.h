/*
 * Connection capability vendor data.
 *
 * This payload is intentionally represented as a PersistableBundle because
 * android.hardware.wifi.common.OuiKeyedData defines vendorData as a
 * PersistableBundle. Keep the keys in sync with corresponding capability detection utilities.
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#ifndef WPA_SUPPLICANT_AIDL_OUI_KEYED_DATA_H
#define WPA_SUPPLICANT_AIDL_OUI_KEYED_DATA_H

#include <optional>

#include <aidl/android/hardware/wifi/common/OuiKeyedData.h>
#include <android/persistable_bundle_aidl.h>

#include "../common/qca_vendor_aosp_ext_copy.h"

struct connection_capability {
	bool uhr_negotiated;
};

namespace aidl {
namespace android {
namespace hardware {
namespace wifi {
namespace supplicant {

/**
 * Populates OUI keyed vendor data based on command configuration.
 * Creates nested PersistableBundle structure: attrBundle → configBundle
 *
 * @param cmd The vendor command configuration type
 * @param param Generic pointer to configuration-specific data structure
 * @return PersistableBundle containing the nested attribute and command bundles
 */
::aidl::android::os::PersistableBundle
populateOuiKeyedVendorData(
    enum qca_vendor_aosp_ext_config cmd,
    void *param);

/**
 * Encapsulates vendor data into OuiKeyedData structure.
 * Wraps the populated vendor data with OUI_QCA identifier.
 *
 * @param cmd The vendor command configuration type
 * @param param Generic pointer to configuration-specific data
 * @return Optional OuiKeyedData containing the vendor data
 */
std::optional<aidl::android::hardware::wifi::common::OuiKeyedData>
encapVendorOuiKeyedDataList(
    enum qca_vendor_aosp_ext_config cmd,
    void *param);

/**
 * Convenience wrapper for connection capability vendor data.
 * Encodes the capability status for transmission to Android framework.
 *
 * @param param Pointer to connection_capability structure
 * @return Optional OuiKeyedData with capability information
 */
std::optional<aidl::android::hardware::wifi::common::OuiKeyedData>
encapWifi8ConnectionCapability(void *param);

#define KEY_TO_STR(key) #key

}  // namespace supplicant
}  // namespace wifi
}  // namespace hardware
}  // namespace android
}  // namespace aidl

#endif  // WPA_SUPPLICANT_AIDL_OUI_KEYED_DATA_H
