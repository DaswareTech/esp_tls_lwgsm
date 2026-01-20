/*
 * SPDX-FileCopyrightText: 2024 DEBOS IoT
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file esp_tls_transport.c
 * @brief Transport abstraction layer implementation for runtime WiFi/GSM selection
 */

#include <stdbool.h>
#include "esp_tls_transport.h"
#include "esp_log.h"
#include "aws_provisioning.h"

static const char *TAG = "esp_tls_transport";

/* Static variables */
static esp_tls_transport_type_t s_active_transport = ESP_TLS_TRANSPORT_GSM;  /* Default to GSM for backward compatibility */
static bool s_initialized = false;

esp_err_t esp_tls_transport_init(void)
{
    uint8_t conn_method = AWS_PROV_CONN_METHOD_GSM;  /* Default to GSM */
    esp_err_t ret;

    if (s_initialized) {
        ESP_LOGD(TAG, "Transport already initialized, type: %s",
                 esp_tls_transport_type_to_str(s_active_transport));
        return ESP_OK;
    }

    /* Read connectivity method from NVS */
    ret = aws_prov_get_conn_method(&conn_method);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "Failed to read connectivity method from NVS, defaulting to GSM");
        conn_method = AWS_PROV_CONN_METHOD_GSM;
    }

    /* Set active transport based on NVS value */
    if (conn_method == AWS_PROV_CONN_METHOD_WIFI) {
#if CONFIG_ESP_TLS_LWIP_SUPPORT
        s_active_transport = ESP_TLS_TRANSPORT_WIFI;
        ESP_LOGI(TAG, "Transport initialized: WiFi (LwIP)");
#else
        ESP_LOGW(TAG, "WiFi requested but not supported in this build, using GSM");
        s_active_transport = ESP_TLS_TRANSPORT_GSM;
#endif
    } else {
#if CONFIG_ESP_TLS_LWGSM_SUPPORT
        s_active_transport = ESP_TLS_TRANSPORT_GSM;
        ESP_LOGI(TAG, "Transport initialized: GSM (LwGSM)");
#else
        ESP_LOGW(TAG, "GSM requested but not supported in this build, using WiFi");
        s_active_transport = ESP_TLS_TRANSPORT_WIFI;
#endif
    }

    s_initialized = true;
    return ESP_OK;
}

esp_tls_transport_type_t esp_tls_get_active_transport(void)
{
    if (!s_initialized) {
        ESP_LOGW(TAG, "Transport not initialized, returning default (GSM)");
        /* Don't auto-initialize here as NVS may not be ready */
    }
    return s_active_transport;
}

bool esp_tls_transport_is_initialized(void)
{
    return s_initialized;
}

const char* esp_tls_transport_type_to_str(esp_tls_transport_type_t transport)
{
    switch (transport) {
        case ESP_TLS_TRANSPORT_WIFI:
            return "WiFi";
        case ESP_TLS_TRANSPORT_GSM:
            return "GSM";
        default:
            return "Unknown";
    }
}
