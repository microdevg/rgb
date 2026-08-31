#ifndef MEM_OBJECTS_H
#define MEM_OBJECTS_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "mem.h"
// Definición de identificadores para cada objeto almacenado




// Tabla de descriptores declarada estáticamente
static const mem_item_desc_t MEM_DESCRIPTORS[MEM_ID_MAX] = {
    [MEM_ID_WIFI_SSID] = {
        .id = MEM_ID_WIFI_SSID,
        .key = "wifi_ssid",
        .storage = MEM_STORAGE_NVS_ENCRYPTED,
        .type = MEM_TYPE_STRING,
        .max_size = 32,
        .cache_in_psram = false
    },
    [MEM_ID_WIFI_PASS] = {
        .id = MEM_ID_WIFI_PASS,
        .key = "wifi_pass",
        .storage = MEM_STORAGE_NVS_ENCRYPTED,
        .type = MEM_TYPE_STRING,
        .max_size = 64,
        .cache_in_psram = false
    },
    [MEM_ID_HTML_INDEX] = {
        .id = MEM_ID_HTML_INDEX,
        .key = "/sdcard/index.html",
        .storage = MEM_STORAGE_SD_FILE,
        .type = MEM_TYPE_STRING,
        .max_size = 65536, // 64 KB para el HTML sin optimizar
        .cache_in_psram = false
    },
    [MEM_ID_MQTT_URL_PRIMARY] = {
        .id = MEM_ID_MQTT_URL_PRIMARY,
        .key = "mqtt_url_1",
        .storage = MEM_STORAGE_NVS_ENCRYPTED,
        .type = MEM_TYPE_STRING,
        .max_size = 128,
        .cache_in_psram = false
    },
    [MEM_ID_MQTT_URL_SECONDARY] = {
        .id = MEM_ID_MQTT_URL_SECONDARY,
        .key = "mqtt_url_2",
        .storage = MEM_STORAGE_NVS_ENCRYPTED,
        .type = MEM_TYPE_STRING,
        .max_size = 128,
        .cache_in_psram = false
    },
    [MEM_ID_SYS_STATE] = {
        .id = MEM_ID_SYS_STATE,
        .key = "sys_state",
        .storage = MEM_STORAGE_NVS_PLAIN,
        .type = MEM_TYPE_INT32,
        .max_size = sizeof(int32_t),
        .cache_in_psram = false
    }
};

#endif // MEM_OBJECTS_H