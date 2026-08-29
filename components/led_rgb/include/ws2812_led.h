#ifndef WS2812_LED_H
#define WS2812_LED_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Inicializa el periferico RMT en el GPIO8 para controlar el LED RGB onboard.
 */
bool ws2812_init(void);

/**
 * @brief Establece el color del LED enviando los valores RGB.
 * 
 * @param r Valor de Rojo (0 a 255)
 * @param g Valor de Verde (0 a 255)
 * @param b Valor de Azul (0 a 255)
 */
bool ws2812_set_color(uint8_t r, uint8_t g, uint8_t b);

/**
 * @brief Controla el estado del LED encendiendolo o apagandolo.
 * 
 * @param enable true para encender (con el ultimo color enviado), false para apagar.
 */
void ws2812_set_power(bool enable);

#endif // WS2812_LED_