#include "mem.h"
#include "descriptors.h"
#include "driver_nvs.h"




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

esp_err_t load_descriptor(){
    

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
    /// ID = 1 WIFI_SD_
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