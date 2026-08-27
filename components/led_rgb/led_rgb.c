/**
 * @file led_rgb.c
 * @brief Implementación del módulo LED RGB utilizando el driver LEDC de ESP-IDF
 */

#include <stdio.h>
#include "led_rgb.h"
#include "driver/ledc.h"
#include "esp_err.h"


#include "sdkconfig.h"

// Definición de pines GPIO obtenidos desde Kconfig (menuconfig)
#define GPIO_LED_RED    CONFIG_LED_RGB_GPIO_RED
#define GPIO_LED_GREEN  CONFIG_LED_RGB_GPIO_GREEN
#define GPIO_LED_BLUE   CONFIG_LED_RGB_GPIO_BLUE



// Configuración de LEDC
#define LEDC_MODE       LEDC_LOW_SPEED_MODE
#define LEDC_TIMER      LEDC_TIMER_0
#define LEDC_DUTY_RES   LEDC_TIMER_8_BIT   // Resolución de 8 bits (valores de duty de 0 a 255)
#define LEDC_FREQUENCY  5000               // Frecuencia PWM en Hz (5 kHz)

// Canales LEDC para cada color
#define LEDC_CHANNEL_RED    LEDC_CHANNEL_0
#define LEDC_CHANNEL_GREEN  LEDC_CHANNEL_1
#define LEDC_CHANNEL_BLUE   LEDC_CHANNEL_2

// Asumimos Cátodo Común (Lógica normal: 255 es encendido máximo, 0 es apagado).
// Si usas Ánodo Común, invierte los valores (255 - valor).

/**
 * @brief Función auxiliar para actualizar los valores RGB en los canales LEDC
 */
static void set_rgb_duty(uint8_t red, uint8_t green, uint8_t blue)
{
    // Establecer duty cycle para cada canal
    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_RED, red);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_RED);

    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_GREEN, green);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_GREEN);

    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_BLUE, blue);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_BLUE);
}

bool led_rgb_init(void)
{
    // 1. Configurar el Timer del LEDC
    ledc_timer_config_t timer_conf = {
        .speed_mode      = LEDC_MODE,
        .duty_resolution = LEDC_DUTY_RES,
        .timer_num       = LEDC_TIMER,
        .freq_hz         = LEDC_FREQUENCY,
        .clk_cfg         = LEDC_AUTO_CLK
    };
    if (ledc_timer_config(&timer_conf) != ESP_OK) {
        return false;
    }

    // 2. Configurar el canal para el LED ROJO
    ledc_channel_config_t ch_red = {
        .gpio_num   = GPIO_LED_RED,
        .speed_mode = LEDC_MODE,
        .channel    = LEDC_CHANNEL_RED,
        .intr_type  = LEDC_INTR_DISABLE,
        .timer_sel  = LEDC_TIMER,
        .duty       = 0,
        .hpoint     = 0
    };
    if (ledc_channel_config(&ch_red) != ESP_OK) {
        return false;
    }

    // 3. Configurar el canal para el LED VERDE
    ledc_channel_config_t ch_green = {
        .gpio_num   = GPIO_LED_GREEN,
        .speed_mode = LEDC_MODE,
        .channel    = LEDC_CHANNEL_GREEN,
        .intr_type  = LEDC_INTR_DISABLE,
        .timer_sel  = LEDC_TIMER,
        .duty       = 0,
        .hpoint     = 0
    };
    if (ledc_channel_config(&ch_green) != ESP_OK) {
        return false;
    }

    // 4. Configurar el canal para el LED AZUL
    ledc_channel_config_t ch_blue = {
        .gpio_num   = GPIO_LED_BLUE,
        .speed_mode = LEDC_MODE,
        .channel    = LEDC_CHANNEL_BLUE,
        .intr_type  = LEDC_INTR_DISABLE,
        .timer_sel  = LEDC_TIMER,
        .duty       = 0,
        .hpoint     = 0
    };
    if (ledc_channel_config(&ch_blue) != ESP_OK) {
        return false;
    }

    // Apagar el LED inicialmente
    set_rgb_duty(0, 0, 0);

    return true;
}

bool led_rgb_set(led_rgb_color_t color)
{
    switch (color)
    {
        case RGB_COLOR_OFF:
            set_rgb_duty(0, 0, 0);
            break;

        case RGB_COLOR_RED:
            set_rgb_duty(255, 0, 0);
            break;

        case RGB_COLOR_GREEN:
            set_rgb_duty(0, 255, 0);
            break;

        case RGB_COLOR_BLUE:
            set_rgb_duty(0, 0, 255);
            break;

        case RGB_COLOR_YELLOW:
            set_rgb_duty(255, 255, 0);
            break;

        case RGB_COLOR_CYAN:
            set_rgb_duty(0, 255, 255);
            break;

        case RGB_COLOR_MAGENTA:
            set_rgb_duty(255, 0, 255);
            break;

        case RGB_COLOR_WHITE:
            set_rgb_duty(255, 255, 255);
            break;

        default:
            return false; // Color no válido
    }

    return true;
}