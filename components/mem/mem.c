#include "mem.h"
#include "descriptors.h"
#include "driver_nvs.h"
#include <string.h>



 esp_err_t hardware_init(){


    esp_err_t err = ESP_OK;

    //Iniciar NVS
    err = driver_nvs_init();
 
    if(err != ESP_OK){
        //ERROR
    }
    //Iniciar NVS con encriptacion

    //Iniciar SD

    return ESP_OK;
} 

#define WIFI_SSID_TEST "WIFI_ID TEST"

esp_err_t load_descriptor(void) {
    printf("cargando descriptores del sistema\n");

    // 1. Inicializar el subsistema de memoria
    esp_err_t err = ESP_OK;

    // 2. Preparar los datos a escribir
    const char write_data[] = WIFI_SSID_TEST;
    size_t write_len = strlen(write_data) + 1; // Incluye el caracter nulo de terminación

    printf("Escribiendo SSID en memoria: %s\n", write_data);
    err = mem_write(MEM_ID_WIFI_SSID, write_data, write_len);
    if (err != ESP_OK) {
        printf("Error al escribir el SSID %s\n", esp_err_to_name(err));

        return err;
    }

    // 3. Buffer para la lectura (tamaño máximo del descriptor MEM_ID_WIFI_SSID es 32)
    char read_buffer[32] = {0};

    // 4. Leer el valor guardado
    err = mem_read(MEM_ID_WIFI_SSID, read_buffer, sizeof(read_buffer));
    if (err != ESP_OK) {
        printf("Error al leer el SSID %s\n", esp_err_to_name(err));
        return err;
    }

    // 5. Mostrar el resultado por consola
    printf("SSID leido exitosamente desde memoria: %s\n", read_buffer);

    return ESP_OK;
}

// Inicializa NVS Encriptado, SD y realiza la precarga en PSRAM si aplica
esp_err_t mem_init(void){

    //inicio hardware bajo nivel

    esp_err_t err = ESP_OK;
    
    err = hardware_init();

    err = load_descriptor();
    
    //cargo los objetivos definidos en los descriptores
    return err;
}

// Lee cualquier parámetro según su ID
esp_err_t mem_read(mem_id_t id, void *out_buffer, size_t buffer_size){
    mem_item_desc_t*  obj = &MEM_DESCRIPTORS[id];

    switch (obj->storage)
    {
    case  MEM_STORAGE_NVS_ENCRYPTED:
        break;
    case MEM_STORAGE_NVS_PLAIN:
        const char*key =obj->key;
        size_t len = obj->max_size;
        nvs_type_t type = obj->type;
        if(buffer_size < len ) return ESP_ERR_NO_MEM;
        driver_nvs_read(key,out_buffer,len,type);
        break;
    case MEM_STORAGE_SD_FILE:
        break;  
    default:
        break;
    }
    return ESP_OK;
}


esp_err_t mem_write(mem_id_t id, const void *data, size_t buffer_size){
    mem_item_desc_t*  obj = &MEM_DESCRIPTORS[id];

    switch (obj->storage)
    {
    case  MEM_STORAGE_NVS_ENCRYPTED:
        break;
    case MEM_STORAGE_NVS_PLAIN:
        const char*key =obj->key;
        size_t len = obj->max_size;
        nvs_type_t type = obj->type;
        if(buffer_size > len ) return ESP_ERR_NO_MEM;
        driver_nvs_write(key,data,buffer_size,type);
        break;
    case MEM_STORAGE_SD_FILE:
        break;  
    default:
        break;
    }
    return ESP_OK;
}

// Libera recursos, desmonta SD y cierra NVS handles
esp_err_t mem_deinit(void){
    return ESP_OK;
}