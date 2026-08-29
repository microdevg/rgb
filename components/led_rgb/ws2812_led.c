#include "driver/rmt_tx.h"
#include "led_strip_types.h"
#include "led_strip_encoder.h"
#include "sdkconfig.h"


#define WS2812_GPIO_PIN         CONFIG_GPIO_NEOPIXEL    
#define WS2812_FREQ             CONFIG_FREQ_NEOPIXEL   

static rmt_channel_handle_t tx_channel = NULL;
static rmt_encoder_handle_t led_encoder = NULL;

// Variables para memorizar el ultimo estado y color
static uint8_t last_r = 0;
static uint8_t last_g = 0;
static uint8_t last_b = 0;

bool ws2812_init(void) {
    rmt_tx_channel_config_t tx_chan_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .gpio_num = WS2812_GPIO_PIN,
        .mem_block_symbols = 64,
        .resolution_hz = WS2812_FREQ, 
        .trans_queue_depth = 4,
    };
    rmt_new_tx_channel(&tx_chan_config, &tx_channel);

    led_strip_encoder_config_t encoder_config = {
        .resolution = 10000000,
    };
    rmt_new_led_strip_encoder(&encoder_config, &led_encoder);

    rmt_enable(tx_channel);
    return true;
}

bool ws2812_set_color(uint8_t g, uint8_t r, uint8_t b) {
    // Guardar ultimo color para la funcion de encendido
    last_r = r;
    last_g = g;
    last_b = b;

    // Formato de orden de color GRB obligatorio para WS2812B
    uint8_t pixels[3] = {g, r, b};

    rmt_transmit_config_t tx_config = {
        .loop_count = 0,
    };

    rmt_transmit(tx_channel, led_encoder, pixels, sizeof(pixels), &tx_config);
    rmt_tx_wait_all_done(tx_channel, -1);
    return true;
}

void ws2812_set_power(bool enable) {
    if (enable) {
        // Restaurar el ultimo color configurado
        ws2812_set_color(last_r, last_g, last_b);
    } else {
        // Enviar 0 a los tres canales para apagar el diodo
        uint8_t off_pixels[3] = {0, 0, 0};
        rmt_transmit_config_t tx_config = { .loop_count = 0 };
        rmt_transmit(tx_channel, led_encoder, off_pixels, sizeof(off_pixels), &tx_config);
        rmt_tx_wait_all_done(tx_channel, -1);
    }
}
