/**
 * @file led_rgb.c
 * @brief Implementación del módulo LED RGB utilizando el driver LEDC de ESP-IDF
 */

#include <stdio.h>
#include "esp_err.h"
#include "sdkconfig.h"
#include "led_rgb.h"




#define ENABLE_NEOPIXEL     CONFIG_NEOPIXEL_ENABLE

#if (ENABLE_NEOPIXEL == 1)
#define NEOPIXEL
    #include "ws2812_led.h"
#else
    #include "driver_ledc.h"
#endif

bool led_rgb_init(void)
{
    return 
    #ifdef NEOPIXEL   
    ws2812_init();
    #else
    ledc_init();
    #endif
}


static void _led_rgb_set_color(uint8_t g, uint8_t r, uint8_t b) {
     
    #ifdef NEOPIXEL   
    ws2812_set_color(g,r,b);
    #else
    ledc_set_color(g,r,b);
    #endif
}


bool led_rgb_set_rgb(uint8_t g, uint8_t r, uint8_t b) {
    return 
    #ifdef NEOPIXEL   
    ws2812_set_color(g,r,b);
    #else
    ledc_set_color(g,r,b);
    #endif
}


bool led_rgb_set_color(led_rgb_color_t color)
{
    switch (color)
    {
        case RGB_COLOR_OFF:
            _led_rgb_set_color(0, 0, 0);
            break;

        case RGB_COLOR_RED:
            _led_rgb_set_color(255, 0, 0);
            break;

        case RGB_COLOR_GREEN:
            _led_rgb_set_color(0, 255, 0);
            break;

        case RGB_COLOR_BLUE:
            _led_rgb_set_color(0, 0, 255);
            break;

        case RGB_COLOR_YELLOW:
            _led_rgb_set_color(255, 255, 0);
            break;

        case RGB_COLOR_CYAN:
            _led_rgb_set_color(0, 255, 255);
            break;

        case RGB_COLOR_MAGENTA:
            _led_rgb_set_color(255, 0, 255);
            break;

        case RGB_COLOR_WHITE:
            _led_rgb_set_color(255, 255, 255);
            break;

        default:
            return false; // Color no válido
    }

    return true;
}

