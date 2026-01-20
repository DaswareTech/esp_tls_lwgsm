/*
 * SPDX-FileCopyrightText: 2024 DEBOS IoT
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file esp_tls_transport.h
 * @brief Transport abstraction layer for runtime WiFi/GSM selection
 *
 * This header provides the interface for runtime selection of the
 * network transport layer (WiFi via LwIP or GSM via LwGSM).
 */

#ifndef ESP_TLS_TRANSPORT_H
#define ESP_TLS_TRANSPORT_H

#include "esp_err.h"
#include "sdkconfig.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Transport type enumeration
 */
typedef enum {
    ESP_TLS_TRANSPORT_WIFI = 0,  /**< WiFi transport using LwIP stack */
    ESP_TLS_TRANSPORT_GSM = 1    /**< GSM transport using LwGSM stack */
} esp_tls_transport_type_t;

/**
 * @brief Initialize the transport layer
 *
 * Reads the connectivity method from NVS and initializes the
 * active transport type. Should be called early in the boot process,
 * before any network connections are made.
 *
 * @return ESP_OK on success, ESP_FAIL on error
 */
esp_err_t esp_tls_transport_init(void);

/**
 * @brief Get the currently active transport type
 *
 * Returns the transport type that was set during initialization.
 * This is used by the TLS layer to select the appropriate
 * socket operations at runtime.
 *
 * @return The active transport type (WiFi or GSM)
 */
esp_tls_transport_type_t esp_tls_get_active_transport(void);

/**
 * @brief Check if transport layer is initialized
 *
 * @return true if initialized, false otherwise
 */
bool esp_tls_transport_is_initialized(void);

/**
 * @brief Get the transport type as a string
 *
 * @param transport The transport type
 * @return String representation ("WiFi" or "GSM")
 */
const char* esp_tls_transport_type_to_str(esp_tls_transport_type_t transport);

#ifdef __cplusplus
}
#endif

#endif /* ESP_TLS_TRANSPORT_H */
