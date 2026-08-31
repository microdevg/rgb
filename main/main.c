
#include <stdio.h>
#include <unistd.h>

#include "esp_err.h"
#include "led_rgb.h"
#include "mem.h"


mem_item_desc_t credentials;

void app_main(void)
{
    esp_err_t err = ESP_OK;

    err = mem_init();
    
    


    led_rgb_init();

    
    while(1){
        printf("rojo\n");
        led_rgb_set_color(RGB_COLOR_RED);
        sleep(5);
        printf("verde\n");
        led_rgb_set_color(RGB_COLOR_GREEN);
        sleep(5);
        printf("azul\n");
        led_rgb_set_color(RGB_COLOR_BLUE);
        sleep(5);

        for(int i = 0 ; i < 255; i++)
        {
           led_rgb_set_rgb(i,i*2,i*5);
           usleep(100000); 
        }

    }
}