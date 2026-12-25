/*
 * Connection capability vendor data.
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "oui_keyed_data.h"

#include <android/persistable_bundle_aidl.h>
#include <utility>

namespace aidl {
namespace android {
namespace hardware {
namespace wifi {
namespace supplicant {

using aidl::android::hardware::wifi::common::OuiKeyedData;
using aidl::android::os::PersistableBundle;

/**
 * Populates OUI keyed vendor data based on command configuration.
 * Follows the pattern of nested bundles: attrBundle → configBundle
 *
 * @param config The vendor command configuration type
 * @param param Generic pointer to configuration-specific data structure
 * @return PersistableBundle containing the nested attribute and command bundles
 */
PersistableBundle
populateOuiKeyedVendorData(
	enum qca_vendor_aosp_ext_config cmd,
	void *param)
{
	PersistableBundle configBundle;
	PersistableBundle attrBundle;

	switch (cmd) {
	case QCA_VENDOR_AOSP_EXT_CONFIG_STA_CONNECTION_CAPABILITIES: {
		struct connection_capability *cap =
			(struct connection_capability *)param;

		if (cap) {
			attrBundle.putBoolean(
				KEY_TO_STR(QCA_VENDOR_AOSP_EXT_ATTR_CONNECTION_UHR),
				cap->uhr_negotiated);
		}

		configBundle.putPersistableBundle(
			KEY_TO_STR(
				QCA_VENDOR_AOSP_EXT_CONFIG_STA_CONNECTION_CAPABILITIES),
			attrBundle);
		break;
	}
	default:
		break;
	}

	return configBundle;
}

/**
 * Encapsulates vendor data into OuiKeyedData structure.
 * Wraps the populated vendor data with OUI_QCA identifier.
 *
 * @param cmd The vendor command configuration type
 * @param param Generic pointer to configuration-specific data
 * @return Optional OuiKeyedData containing the vendor data
 */
std::optional<OuiKeyedData>
encapVendorOuiKeyedDataList(
	enum qca_vendor_aosp_ext_config cmd,
	void *param)
{
	OuiKeyedData okd;
	okd.oui = OUI_QCA;
	okd.vendorData = populateOuiKeyedVendorData(cmd, param);
	return std::optional<OuiKeyedData>{okd};
}

/**
 * Convenience wrapper for connection capability vendor data.
 * Encodes the capability status for transmission to Android framework.
 *
 * @param param Pointer to connection_capability structure
 * @return Optional OuiKeyedData with capability information
 */
std::optional<OuiKeyedData>
encapWifi8ConnectionCapability(void *param)
{
	return encapVendorOuiKeyedDataList(
		QCA_VENDOR_AOSP_EXT_CONFIG_STA_CONNECTION_CAPABILITIES, param);
}

}  // namespace supplicant
}  // namespace wifi
}  // namespace hardware
}  // namespace android
}  // namespace aidl
