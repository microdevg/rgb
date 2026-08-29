/**
 * @file led_rgb.h
 * @brief Control simplificado de LED RGB para ESP32 mediante LEDC
 */

#ifndef LED_RGB_H
#define LED_RGB_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumeración de colores permitidos para el LED RGB
 */
typedef enum {
    RGB_COLOR_OFF = 0,
    RGB_COLOR_RED,
    RGB_COLOR_GREEN,
    RGB_COLOR_BLUE,
    RGB_COLOR_YELLOW,
    RGB_COLOR_CYAN,
    RGB_COLOR_MAGENTA,
    RGB_COLOR_WHITE,
    RGB_COLOR_MAX
} led_rgb_color_t;

/**
 * @brief Inicializa los pines GPIO y la configuración del módulo LEDC de ESP32.
 * 
 * @return true si la inicialización fue exitosa, false en caso contrario.
 */
bool led_rgb_init(void);

/**
 * @brief Cambia el color del LED RGB utilizando la enumeración definida.
 * 
 * @param color Color deseado del enum `led_rgb_color_t`.
 * @return true si se pudo aplicar el color, false si el color enviado no es válido.
 */
bool led_rgb_set_color(led_rgb_color_t color);


bool led_rgb_set_rgb(uint8_t red, uint8_t green, uint8_t blue);

#ifdef __cplusplus
}
#endif

#endif // LED_RGB_H
