
#include <stdio.h>

#include "esp_err.h"
#include <unistd.h>

#include "led_rgb.h"


void app_main(void)
{
    led_rgb_init();
    while(1){
        led_rgb_set(RGB_COLOR_RED);
        sleep(1);
        led_rgb_set(RGB_COLOR_BLUE);
        sleep(1);
         led_rgb_set(RGB_COLOR_GREEN);
            sleep(1);





    }
}