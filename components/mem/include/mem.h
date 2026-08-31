#ifndef MEM_H
#define MEM_H

#include <stdio.h>
#include <stdbool.h>
#include <esp_err.h>

typedef enum {
    MEM_ID_WIFI_SSID,
    MEM_ID_WIFI_PASS,
    MEM_ID_HTML_INDEX,
    MEM_ID_MQTT_URL_PRIMARY,
    MEM_ID_MQTT_URL_SECONDARY,
    MEM_ID_SYS_STATE,
    MEM_ID_MAX
} mem_id_t;

typedef enum {
    MEM_STORAGE_NVS_ENCRYPTED, // Para claves y credenciales
    MEM_STORAGE_NVS_PLAIN,     // Para estados e enteros rápidos
    MEM_STORAGE_SD_FILE        // Para archivos o textos grandes
} mem_storage_t;

typedef enum {
    MEM_TYPE_BOOL,
    MEM_TYPE_INT32,
    MEM_TYPE_STRING,
    MEM_TYPE_BLOB
} mem_data_type_t;

typedef struct {
    mem_id_t id;
    const char *key;           // Nombre de clave NVS o ruta de archivo en SD
    mem_storage_t storage;     // Dónde se guarda
    mem_data_type_t type;      // Tipo de dato
    size_t max_size;           // Tamaño máximo asignado
    bool cache_in_psram;       // Flag para precarga en RAM/PSRAM
} mem_item_desc_t;


// Inicializa NVS Encriptado, SD y realiza la precarga en PSRAM si aplica
esp_err_t mem_init(void);

// Lee cualquier parámetro según su ID
esp_err_t mem_read(mem_id_t id, void *out_buffer, size_t buffer_size);

// Escribe cualquier parámetro según su ID (en NVS o SD según el descriptor)
esp_err_t mem_write(mem_id_t id, const void *data, size_t len);

// Libera recursos, desmonta SD y cierra NVS handles
esp_err_t mem_deinit(void);

#endif // MEM_H