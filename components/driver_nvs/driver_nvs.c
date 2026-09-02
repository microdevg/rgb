#include <stdio.h>
#include "driver_nvs.h"
#include "nvs_flash.h"

/*
      MEM
 --------------------------
|NVS    |     NVS ENCRYP      SD 
-------------------------------    
*/

  
#define NVS_NAMESPACE "storage"

 static nvs_handle_t handle;



esp_err_t driver_nvs_init(){

    esp_err_t err = nvs_flash_init();
    if (err != ESP_OK) {
        return err;
    }

    err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &handle);
    if (err != ESP_OK) {
        return err;
    }
    return err;
}



esp_err_t driver_nvs_read(const char* key, void* out_value, size_t len, nvs_type_t type) {
    
    esp_err_t err = ESP_OK;

    if (!key || !out_value) {
        return ESP_ERR_INVALID_ARG;
    }

   

    switch (type) {
        case NVS_TYPE_I8:
            err = nvs_get_i8(handle, key, (int8_t*)out_value);
            break;
        case NVS_TYPE_U8:
            err = nvs_get_u8(handle, key, (uint8_t*)out_value);
            break;
        case NVS_TYPE_I16:
            err = nvs_get_i16(handle, key, (int16_t*)out_value);
            break;
        case NVS_TYPE_U16:
            err = nvs_get_u16(handle, key, (uint16_t*)out_value);
            break;
        case NVS_TYPE_I32:
            err = nvs_get_i32(handle, key, (int32_t*)out_value);
            break;
        case NVS_TYPE_U32:
            err = nvs_get_u32(handle, key, (uint32_t*)out_value);
            break;
        case NVS_TYPE_I64:
            err = nvs_get_i64(handle, key, (int64_t*)out_value);
            break;
        case NVS_TYPE_U64:
            err = nvs_get_u64(handle, key, (uint64_t*)out_value);
            break;
        case NVS_TYPE_STR:
            err = nvs_get_str(handle, key, (char*)out_value, &len);
            break;
        case NVS_TYPE_BLOB:
            err = nvs_get_blob(handle, key, out_value, &len);
            break;
        default:
            err = ESP_ERR_INVALID_ARG;
            break;
    }

    return err;
}

esp_err_t driver_nvs_write(const char* key,  void* value, size_t len, nvs_type_t type) {
    esp_err_t err = ESP_OK;

    if (!key || !value) {
        return ESP_ERR_INVALID_ARG;
    }


    switch (type) {
        case NVS_TYPE_I8:
            err = nvs_set_i8(handle, key, *(int8_t*)value);
            break;
        case NVS_TYPE_U8:
            err = nvs_set_u8(handle, key, *(uint8_t*)value);
            break;
        case NVS_TYPE_I16:
            err = nvs_set_i16(handle, key, *(int16_t*)value);
            break;
        case NVS_TYPE_U16:
            err = nvs_set_u16(handle, key, *(uint16_t*)value);
            break;
        case NVS_TYPE_I32:
            err = nvs_set_i32(handle, key, *(int32_t*)value);
            break;
        case NVS_TYPE_U32:
            err = nvs_set_u32(handle, key, *(uint32_t*)value);
            break;
        case NVS_TYPE_I64:
            err = nvs_set_i64(handle, key, *(int64_t*)value);
            break;
        case NVS_TYPE_U64:
            err = nvs_set_u64(handle, key, *(uint64_t*)value);
            break;
        case NVS_TYPE_STR:
            err = nvs_set_str(handle, key, (const char*)value);
            break;
        case NVS_TYPE_BLOB:
            err = nvs_set_blob(handle, key, value, len);
            break;
        default:
            err = ESP_ERR_INVALID_ARG;
            break;
    }

    if (err == ESP_OK) {
        err = nvs_commit(handle);
    }

    
    return err;
}
esp_err_t driver_nvs_deinit(){

    nvs_close(handle);
    return ESP_OK;

}