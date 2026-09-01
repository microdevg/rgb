
#include "esp_err.h"
#include "nvs_flash.h"

esp_err_t driver_nvs_init();
esp_err_t driver_nvs_read(const char* key, void* out_value, size_t len, nvs_type_t type);

esp_err_t driver_nvs_write(const char* key, void* out_value, size_t len, nvs_type_t type);
esp_err_t driver_nvs_deinit();


