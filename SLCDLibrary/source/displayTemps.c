#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "3140_concur.h"
#include "led.h"
#include "temp.h"
#include <slcd.h>
#include "lock.h"
#include <pin_mux.h>
#include <clock_config.h>
#include <MKL46Z4.h>
#include <fsl_debug_console.h>


//float room_temperatures[100] = {24.99, 25.08, 25.13, 25.15, 25.08, 25.01, 24.92, 25.0, 25.02,
//		25.06, 24.96, 25.06, 25.12, 25.07, 25.0, 24.94, 24.9, 24.9, 24.89, 24.85, 24.87, 24.8,
//		24.76, 24.73, 24.72, 24.78, 24.72, 24.72, 24.74, 24.65, 24.67, 24.6, 24.52, 24.61, 24.7,
//		24.76, 24.72, 24.64, 24.68, 24.67, 24.59, 24.59, 24.5, 24.58, 24.53, 24.56, 24.53, 24.53,
//		24.54, 24.48, 24.57, 24.63, 24.71, 24.79, 24.81, 24.9, 24.81, 24.75, 24.66, 24.63, 24.61,
//		24.56, 24.63, 24.6, 24.55, 24.56, 24.49, 24.55, 24.47, 24.56, 24.62, 24.56, 24.46, 24.52,
//		24.56, 24.61, 24.66, 24.58, 24.55, 24.47, 24.54, 24.57, 24.54, 24.45, 24.41, 24.38, 24.42,
//		24.45, 24.53, 24.52, 24.44, 24.49, 24.54, 24.55, 24.61, 24.6, 24.61, 24.59, 24.5, 24.42};


float room_temperatures[100] = {22.1,22.2,22.3,22.4,23,23.4,23.5,24,24.4,24.5,25,25.5, 25.7, 25.8, 26.2,26.4, 26.7,27,27.4, 27.7, 27.9,28,28.3, 28.4, 28.5, 29,30,30.5,30.6};

int light_val;

lock_t l;

int i=0;

void SetupADC(){

	int cal_v;

	//Enable clock gate for ADC0
	SIM->SCGC6 |= (1 << 27);

	// Setup ADC
	ADC0->CFG1 = 0;  // Default everything.
	ADC0->CFG1 |= ADC_CFG1_ADICLK(0b00); // Use bus clock.
	ADC0->CFG1 |= ADC_CFG1_MODE(0b10);   // 00 for 8-bit
	                                     // 01 for 12-bit
	                                     // 10 for 10-bit
	                                     // 11 for 16-bit

	//Calibrate
	ADC0->SC3 = 0;
	ADC0->SC3 |= ADC_SC3_AVGS(0b11);  // SelectMaximum Hardware Averaging (32) see 28.3.7 for details
	ADC0->SC3 |= ADC_SC3_AVGE_MASK;   // Enable Hardware Averaging
	ADC0->SC3 |= ADC_SC3_CAL_MASK;    // Start Calibration

	// Wait for calibration to complete
	while(!(ADC0->SC1[0] & ADC_SC1_COCO_MASK));

	//Assume calibration worked, or check ADC_SC3_CALF

	// Calibration Complete, write calibration registers.
	cal_v = ADC0->CLP0 + ADC0->CLP1 + ADC0->CLP2 + ADC0->CLP3 + ADC0->CLP4 + ADC0->CLPS;
	cal_v = cal_v >> 1 | 0x8000;
	ADC0->PG = cal_v;

	cal_v = 0;
	cal_v = ADC0->CLM0 + ADC0->CLM1 + ADC0->CLM2 + ADC0->CLM3 + ADC0->CLM4 + ADC0->CLMS;
	cal_v = cal_v >> 1 | 0x8000;
	ADC0->MG = cal_v;


	ADC0->SC3 = 0;  //Turn off hardware averaging for faster conversion
			//or enable as above in calibration.
	return;
}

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

static int getLight(void){
	ADC0->SC1[0] = ADC_SC1_ADCH(3); //Start conversion by writing the channel
	    										//to ADCH. The light sensor is on channel 3
	while(!(ADC0->SC1[0] & ADC_SC1_COCO_MASK)); //Block until conversion is complete

	unsigned int light_val = ADC0->R[0];

	return light_val;
}

void p1 (void)
{
	light_val = getLight();
	if (i <100){
	l_lock(&l);
	led_init();
	//led_init();
	grb32_t led_val;
	//setDecimal(room_temperatures[i]);
	color_picker(light_val, &led_val);
	set_led(led_val);
	i++;
	l_unlock(&l);
	}

}

void p2 (void ){



	if (i<100){
	l_lock(&l);
	SLCD_Setup();

	setNumber(light_val);

	//checkChange(i);
	SLCD_StartDisplay(LCD);
	l_unlock(&l);


	delay(2000);
	SLCD_StopDisplay(LCD);
	//SLCD_Free();
//	i++;

	}
}




int main(void)
{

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

	    // vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv

	    // THIS CODE IS ONLY HERE FOR THE PRINTF
	    BOARD_InitBootPins();
	    BOARD_BootClockRUN();
	    BOARD_InitDebugConsole();

	    //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

	    SetupADC();

	    SIM->SCGC5 |= (1<<13); // Enable Light Sensor I/O Port
	    					   // Pin defaults to ADC

	l_init(&l);

	 while (1){
	 		 	        if (process_create(p1, 20) < 0) {
	 		 	            return -1;
	 		 	        }
	 		 	        if (process_create(p2, 20) < 0) {
	 		 	            return -1;
	 		 	        }
	 		 	      process_start();
	 		 	}




}


