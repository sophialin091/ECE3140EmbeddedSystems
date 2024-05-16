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




int light_val;
int light_prev;

lock_t l;
int i=0;

void SetupADC(){

	int cal_v;

	//Enable clock gate for ADC0
	SIM->SCGC6 |= (1 << 27);

	// Setup ADC
	ADC0->CFG1 = 0;  // Default everything.
	ADC0->CFG1 |= ADC_CFG1_ADICLK(0b00); // Use bus clock.
	ADC0->CFG1 |= ADC_CFG1_MODE(0b10);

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

static void checkChange(void){
	   	if (light_val > light_prev){
	   		green_off_frdm();
	   		red_on_frdm();
 		}else if(light_val < light_prev){
			red_off_frdm();
   			green_on_frdm();
   		}else{
   			red_off_frdm();
   			green_off_frdm();
   		}
	   	light_prev = light_val;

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

	l_lock(&l);
	led_init();
	//led_init();
	grb32_t led_val;
	//setDecimal(room_temperatures[i]);
	color_picker(light_val, &led_val);
	set_led(led_val);
	l_unlock(&l);

}

void p2 (void ){

	l_lock(&l);
	SLCD_Setup();

	setNumber(light_val);

	//checkChange(i);
	SLCD_StartDisplay(LCD);

	delay(3000);
	SLCD_StopDisplay(LCD);
    l_unlock(&l);
	//SLCD_Free();
}




int main(void)
{
	// THIS CODE IS ONLY HERE FOR THE PRINTF
	BOARD_InitBootPins();
	BOARD_BootClockRUN();
	BOARD_InitDebugConsole();

	//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
	SetupADC();
	SIM->SCGC5 |= (1<<13); // Enable Light Sensor I/O Port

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

void PIT1_Service(void){
	/*
	Insert Code Here
	*/
	checkChange();
	//green_toggle_frdm();
	PIT->CHANNEL[1].TFLG = PIT_TFLG_TIF_MASK;
}


