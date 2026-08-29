set(srcs "led_rgb.c")

if(CONFIG_NEOPIXEL_ENABLE)
    list(APPEND srcs "ws2812_led.c" "led_strip_encoder.c")
else()
    list(APPEND srcs "driver_ledc.c")
endif()

idf_component_register(
    SRCS ${srcs}
    INCLUDE_DIRS "include"
    PRIV_REQUIRES led_strip esp_driver_rmt driver
)