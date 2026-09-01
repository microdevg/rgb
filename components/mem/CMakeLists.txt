idf_component_register(SRCS "mem.c"
                    INCLUDE_DIRS "include"
                    REQUIRES    nvs_flash
                    PRIV_REQUIRES driver_nvs driver_sd)
