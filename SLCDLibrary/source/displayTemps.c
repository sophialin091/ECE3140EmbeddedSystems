#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "3140_concur.h"
#include "led.h"
#include <slcd.h>

float room_temperatures[100] = {
    72.0, 71.9, 74.8, 72.7, 71.6, 73.2, 71.9, 70.1, 71.6, 72.0, 72.8, 70.9, 72.8,
    74.1, 72.9, 71.7, 70.4, 69.6, 69.7, 69.5, 68.6, 69.1, 67.6, 66.8, 66.3, 66.1,
    67.2, 66.0, 66.1, 66.4, 64.6, 65.1, 63.7, 62.0, 63.8, 65.7, 66.9, 66.1, 64.5,
    65.2, 65.0, 63.5, 63.5, 61.6, 63.2, 62.3, 62.9, 62.2, 62.3, 62.4, 61.2, 63.1,
    64.2, 65.9, 67.5, 67.9, 69.6, 67.9, 66.7, 64.9, 64.2, 63.8, 62.8, 64.2, 63.6,
    62.7, 62.9, 61.4, 62.6, 61.0, 62.9, 64.0, 62.8, 60.8, 62.1, 62.9, 63.8, 64.9,
    63.2, 62.6, 61.1, 62.5, 63.0, 62.4, 60.6, 59.9, 59.2, 60.1, 60.6, 62.2, 62.1,
    60.5, 61.4, 62.4, 62.7, 63.8, 63.7, 63.8, 63.5, 61.6
};

int main(void)
{
	led_init();
    SLCD_Setup();

    for(int i = 0; i < 100; i++){
    	setDecimal(room_temperatures[i]);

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



    	SLCD_StartDisplay(LCD);
    	SLCD_TimeDelay(0xFFFFFFU / 8);
    	SLCD_StopDisplay(LCD);
    }

    while(1){}
}


