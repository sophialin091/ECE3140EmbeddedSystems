#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "3140_concur.h"
#include "led.h"
#include "temp.h"
#include <slcd.h>
#include "lock.h"


//float room_temperatures[100] = {24.99, 25.08, 25.13, 25.15, 25.08, 25.01, 24.92, 25.0, 25.02,
//		25.06, 24.96, 25.06, 25.12, 25.07, 25.0, 24.94, 24.9, 24.9, 24.89, 24.85, 24.87, 24.8,
//		24.76, 24.73, 24.72, 24.78, 24.72, 24.72, 24.74, 24.65, 24.67, 24.6, 24.52, 24.61, 24.7,
//		24.76, 24.72, 24.64, 24.68, 24.67, 24.59, 24.59, 24.5, 24.58, 24.53, 24.56, 24.53, 24.53,
//		24.54, 24.48, 24.57, 24.63, 24.71, 24.79, 24.81, 24.9, 24.81, 24.75, 24.66, 24.63, 24.61,
//		24.56, 24.63, 24.6, 24.55, 24.56, 24.49, 24.55, 24.47, 24.56, 24.62, 24.56, 24.46, 24.52,
//		24.56, 24.61, 24.66, 24.58, 24.55, 24.47, 24.54, 24.57, 24.54, 24.45, 24.41, 24.38, 24.42,
//		24.45, 24.53, 24.52, 24.44, 24.49, 24.54, 24.55, 24.61, 24.6, 24.61, 24.59, 24.5, 24.42};


float room_temperatures[100] = {22.1,22.2,22.3,22.4,23,23.4,23.5,24,24.4,24.5,25,25.5, 25.7, 25.8, 26.2,26.4, 26.7,27,27.4, 27.7, 27.9,28,28.3, 28.4, 28.5, 29,30,30.5,30.6};

lock_t l;

int i=0;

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


void p1 (void)
{
	if (i <100){
	l_lock(&l);
	led_init();
	//set15MHz();
	//led_init();
	grb32_t led_val;
	//setDecimal(room_temperatures[i]);
	color_picker(room_temperatures[i], &led_val);
	set_led(led_val);
	//delay(300);
	i++;
	l_unlock(&l);
	}
//	l_lock(&l);
//	led_init();
//	for (int i = 0; i<9; i++){
//	grb32_t led_val;
//	//setDecimal(room_temperatures[i]);
//	color_picker(room_temperatures[i], &led_val);
//	set_led(led_val);
//	delay(300);
//	}
//	l_unlock(&l);

}

void p2 (void ){

	if (i<100){
	l_lock(&l);
	SLCD_Setup();

	setDecimal(room_temperatures[i]);

	red_on_frdm();
	delay(300);
	red_off_frdm();
	//checkChange(i);
	SLCD_StartDisplay(LCD);
	SLCD_TimeDelay(0xFFFFFFU/8);
	SLCD_StopDisplay(LCD);
	SLCD_Free();
//	i++;
	l_unlock(&l);
	}
}




int main(void)
{
	//set15MHz();

//	 for(int i = 0; i < 100; i++){
//	//    	setDecimal(room_temperatures[i]);
//	    	color_picker(room_temperatures[i], &led_val);
//	    	set_led(led_val);
//	    	delay(300);
//
//	    	    	//checkChange(i);
//	    	    	SLCD_StartDisplay(LCD);
//	    	    	SLCD_TimeDelay(0xFFFFFFU / 8);
//	    	    	SLCD_StopDisplay(LCD);
//
//	    }

	l_init(&l);

	for (int k = 0; k <5; k++){
	        if (process_create(p1, 20) < 0) {
	            return -1;
	        }
	        if (process_create(p2, 20) < 0) {
	            return -1;
	        }
	}

	 process_start();

	 for (int k = 0; k <5; k++){
	 	        if (process_create(p1, 20) < 0) {
	 	            return -1;
	 	        }
	 	        if (process_create(p2, 20) < 0) {
	 	            return -1;
	 	        }
	 	}

	 process_start();
//
//
	 for (int k = 0; k <5; k++){
		 	        if (process_create(p1, 20) < 0) {
		 	            return -1;
		 	        }
		 	        if (process_create(p2, 20) < 0) {
		 	            return -1;
		 	        }
		 	}

	 process_start();

	 for (int k = 0; k <5; k++){
	 		 	        if (process_create(p1, 20) < 0) {
	 		 	            return -1;
	 		 	        }
	 		 	        if (process_create(p2, 20) < 0) {
	 		 	            return -1;
	 		 	        }
	 		 	}

	 	 process_start();

	 	for (int k = 0; k <5; k++){
	 		 		 	        if (process_create(p1, 20) < 0) {
	 		 		 	            return -1;
	 		 		 	        }
	 		 		 	        if (process_create(p2, 20) < 0) {
	 		 		 	            return -1;
	 		 		 	        }
	 		 		 	}

	 		 	 process_start();

	 while (1) {}
}


