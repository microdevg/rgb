#include "mem.h"
#include "descriptors.h"

// Inicializa NVS Encriptado, SD y realiza la precarga en PSRAM si aplica
esp_err_t mem_init(void){

    //inicio hardware bajo nivel
    //cargo los objetivos definidos en los descriptores
    return ESP_OK;
}

// Lee cualquier parámetro según su ID
esp_err_t mem_read(mem_id_t id, void *out_buffer, size_t buffer_size){
    return ESP_OK;
}

// Escribe cualquier parámetro según su ID (en NVS o SD según el descriptor)
esp_err_t mem_write(mem_id_t id, const void *data, size_t len){
    return ESP_OK;
}

// Libera recursos, desmonta SD y cierra NVS handles
esp_err_t mem_deinit(void){
    return ESP_OK;
}