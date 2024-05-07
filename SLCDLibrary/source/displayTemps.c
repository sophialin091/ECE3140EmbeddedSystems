#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "3140_concur.h"
#include "led.h"
#include "temp.h"
#include <slcd.h>

float room_temperatures[100] = {
    20.0, 21.30, 20.60, 22.04, 21.32, 22.96, 24.03, 23.30, 22.38, 22.64, 24.55, 24.06,
    25.72, 26.48, 27.83, 28.63, 29.69, 30.37, 30.72, 30.65, 31.72, 29.85, 29.05, 29.63,
    29.91, 30.88, 30.75, 30.15, 30.80, 31.09, 30.30, 28.51, 27.66, 26.65, 28.58, 30.11,
    31.56, 32.99, 32.21, 31.33, 31.49, 30.06, 30.82, 30.97, 30.38, 32.14, 32.02, 33.12,
    32.08, 33.17, 32.87, 31.65, 30.33, 31.78, 30.84, 31.72, 32.38, 32.96, 30.97, 31.37,
    30.85, 31.86, 33.52, 35.01, 33.46, 33.58, 34.37, 35.22, 36.68, 36.98, 35.86, 35.54,
    35.65, 36.18, 36.15, 34.37, 34.73, 36.41, 36.01, 37.69, 38.69, 39.39, 37.80, 37.44,
    35.56, 36.85, 34.85, 34.48, 33.10, 34.26, 34.14, 36.05, 36.37, 35.88, 33.91, 35.32,
    36.51, 38.08, 37.03, 38.99
};

static void checkChange(int i){
	if(i > 0){
	   	if (room_temperatures[i] - room_temperatures[i - 1] > 0){
	   		green_on_frdm();
	   		red_off_frdm();
 		}else if(room_temperatures[i] - room_temperatures[i - 1] < 0){
			red_on_frdm();
   			green_off_frdm();
   		}else{
   			red_off_frdm();
   			green_off_frdm();
   		}
   	}
}

int main(void)
{
	grb32_t led_val;
	led_init();
    SLCD_Setup();

    for(int i = 0; i < 100; i++){
    	setDecimal(room_temperatures[i]);
    	color_picker(room_temperatures[i], &led_val);
    	set_led(led_val);
    	checkChange(i);
    	SLCD_StartDisplay(LCD);
    	SLCD_TimeDelay(0xFFFFFFU / 8);
    	SLCD_StopDisplay(LCD);
    }

    while(1){}
}


