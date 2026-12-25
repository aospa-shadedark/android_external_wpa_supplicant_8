/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#ifndef QCA_VENDOR_AOSP_EXT_COPY_H
#define QCA_VENDOR_AOSP_EXT_COPY_H

/*
 * This file is a registry of identifier assignments from the Qualcomm Atheros
 * OUI 00:13:74 for Android Open Source Platform (AOSP) interface purpose.
 */

#ifndef OUI_QCA
#define OUI_QCA 0x001374
#endif


/**
 * DOC: QCA vendor AOSP extension configurations
 *
 * This header defines identifiers for QCA vendor AOSP extension
 * configurations and their associated attributes.
 *
 * Each value in %enum qca_vendor_aosp_ext_config is a generic
 * extension/payload selector. It can represent
 * request/configuration, result, indication, or event payloads.
 * The producer passes the selected identifier to the vendor-data
 * encoder, which uses it to select and encode the corresponding
 * payload.
 *
 * Configuration-specific attributes are defined in the matching
 * attribute enum. They describe the data carried by that
 * configuration. The encoder uses the selected configuration and
 * its attributes to construct the vendor data passed to the
 * Android framework.
 *
 * For bundle-based interfaces, the handler places the attribute
 * bundle inside a configuration bundle, then includes that bundle
 * in the Qualcomm %OuiKeyedData vendor data. The bundle keys are
 * the string names of the configuration and attribute constants.
 *
 * Keep each configuration identifier associated with its
 * corresponding attribute enum. When adding an interface,
 * document its identifier and attributes according to the data
 * they represent and how they are encoded.
 */

/**
 * enum qca_vendor_aosp_ext_config - QCA vendor AOSP extension configuration
 * identifiers.
 *
 * @QCA_VENDOR_AOSP_EXT_CONFIG_STA_CONNECTION_CAPABILITIES: Configuration to
 * indicate the connection capabilities of the STA. It uses attributes defined
 * in enum qca_vendor_aosp_ext_attr_connection_capabilities.
 */
enum qca_vendor_aosp_ext_config {
	QCA_VENDOR_AOSP_EXT_CONFIG_STA_CONNECTION_CAPABILITIES,
};

/**
 * enum qca_vendor_aosp_ext_attr_connection_capabilities -
 * Configuration parameter for STA connection capabilities.
 * This is used by QCA_VENDOR_AOSP_EXT_CONFIG_STA_CONNECTION_CAPABILITIES.
 *
 * @QCA_VENDOR_AOSP_EXT_ATTR_CONNECTION_UHR: Boolean,
 * Indicates whether UHR (Ultra High Reliability) capability was negotiated
 * for the current connection.
 */

enum qca_vendor_aosp_ext_attr_connection_capabilities {
	QCA_VENDOR_AOSP_EXT_ATTR_CONNECTION_UHR,
};

#endif /* QCA_VENDOR_AOSP_EXT_COPY_H */
