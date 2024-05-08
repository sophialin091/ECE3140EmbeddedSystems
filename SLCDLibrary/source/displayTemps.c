#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "3140_concur.h"
#include "led.h"
#include "temp.h"
#include <slcd.h>

float room_temperatures[100] = {24.99, 25.08, 25.13, 25.15, 25.08, 25.01, 24.92, 25.0, 25.02,
		25.06, 24.96, 25.06, 25.12, 25.07, 25.0, 24.94, 24.9, 24.9, 24.89, 24.85, 24.87, 24.8,
		24.76, 24.73, 24.72, 24.78, 24.72, 24.72, 24.74, 24.65, 24.67, 24.6, 24.52, 24.61, 24.7,
		24.76, 24.72, 24.64, 24.68, 24.67, 24.59, 24.59, 24.5, 24.58, 24.53, 24.56, 24.53, 24.53,
		24.54, 24.48, 24.57, 24.63, 24.71, 24.79, 24.81, 24.9, 24.81, 24.75, 24.66, 24.63, 24.61,
		24.56, 24.63, 24.6, 24.55, 24.56, 24.49, 24.55, 24.47, 24.56, 24.62, 24.56, 24.46, 24.52,
		24.56, 24.61, 24.66, 24.58, 24.55, 24.47, 24.54, 24.57, 24.54, 24.45, 24.41, 24.38, 24.42,
		24.45, 24.53, 24.52, 24.44, 24.49, 24.54, 24.55, 24.61, 24.6, 24.61, 24.59, 24.5, 24.42};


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
	set15MHz();
	grb32_t led_val;
	led_init();
    SLCD_Setup();
    float temp;

    for(int i = 0; i < 100; i++){
//    	setDecimal(room_temperatures[i]);
    	color_picker(room_temperatures[i], &led_val);
    	set_led(led_val);
    	delay(300);
    }
//    	checkChange(i);
//    	SLCD_StartDisplay(LCD);
//    	SLCD_TimeDelay(0xFFFFFFU / 8);
//    	SLCD_StopDisplay(LCD);
//    }

//    for (temp = 21.6; temp<31; temp += 0.05){
//    		color_picker(temp,&led_val);
//    		set_led(led_val);
//    		delay(300);
//	}

    while(1){}
}


