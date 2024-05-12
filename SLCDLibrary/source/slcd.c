#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "fsl_common.h"
#include "fsl_port.h"
#include "fsl_slcd.h"
#include "fsl_debug_console.h"
#include "pin_mux.h"
#include "slcd.h"
#include "led.h"


void SLCD_Setup(){
	slcd_config_t config;
	slcd_clock_config_t clkConfig = {kSLCD_AlternateClk1, kSLCD_AltClkDivFactor1, kSLCD_ClkPrescaler01, false};

	/* Hardware initialize. */
	BOARD_InitPins();


	BOARD_BootClockRUN();


	SLCD_GetDefaultConfig(&config);

	/* Verify and Complete the configuration structure. */
	config.clkConfig = &clkConfig;
	config.loadAdjust = kSLCD_HighLoadOrSlowestClkSrc;
	config.dutyCycle = kSLCD_1Div4DutyCycle;
	config.slcdLowPinEnabled = 0x000e0d80U;  /* LCD_P19/P18/P17/P11/P10/P8/P7. */
	config.slcdHighPinEnabled = 0x00300160U; /* LCD_P53/P52/P40/P38/P37. */
	config.backPlaneLowPin = 0x000c0000U;    /* LCD_P19/P18 --> b19/b18. */
    config.backPlaneHighPin = 0x00100100U;   /* LCD_P52/P40 --> b20/b8. */
	config.faultConfig = NULL;

	/* SLCD Initialize. */
	SLCD_Init(LCD, &config);
//
//	/* Set SLCD front plane phase to show: all segments on . */
//
//
//
	/* Set SLCD back plane phase. */
	SLCD_SetBackPlanePhase(LCD, 40, kSLCD_PhaseAActivate); /* SLCD COM1 --- LCD_P40. */
	SLCD_SetBackPlanePhase(LCD, 52, kSLCD_PhaseBActivate); /* SLCD COM2 --- LCD_P52. */
	SLCD_SetBackPlanePhase(LCD, 19, kSLCD_PhaseCActivate); /* SLCD COM3 --- LCD_P19. */
	SLCD_SetBackPlanePhase(LCD, 18, kSLCD_PhaseDActivate); /* SLCD COM4 --- LCD_P18. */
}

void SLCD_TimeDelay(uint32_t count){while (count--){__NOP();}}



void setDigit(uint32_t digit, uint32_t position){
	uint32_t firstPin;
	uint32_t secondPin;
	uint32_t firstPart;
	uint32_t secondPart;
	switch(position){
		case 0:
			firstPin = 37;
			secondPin = 17;
			break;
		case 1:
			firstPin = 7;
			secondPin = 8;
			break;
		case 2:
			firstPin = 53;
			secondPin = 38;
			break;
		case 3:
			firstPin = 10;
			secondPin = 11;
			break;
	}
	switch(digit){
		case 0:
			firstPart = 0x0B;
			secondPart = 0x0E;
			break;
		case 1:
			firstPart = 0x0A;
			secondPart = 0x00;
			break;
		case 2:
			firstPart = 0x07;
			secondPart = 0x0C;
			break;
		case 3:
			firstPart = 0x05;
			secondPart = 0x0E;
			break;
		case 4:
			firstPart = 0x0C;
			secondPart = 0x06;
			break;
		case 5:
			firstPart = 0x0D;
			secondPart = 0x0A;
			break;
		case 6:
			firstPart = 0x0F;
			secondPart = 0x0A;
			break;
		case 7:
			firstPart = 0x00;
			secondPart = 0x0E;
			break;
		case 8:
			firstPart = 0x0F;
			secondPart = 0x0E;
			break;
		case 9:
			firstPart = 0x0C;
			secondPart = 0x0E;
			break;
		default:
			firstPart = 0x00;
			secondPart = 0x00;
			break;
	}
	SLCD_SetFrontPlaneSegments(LCD, firstPin, firstPart);
	SLCD_SetFrontPlaneSegments(LCD, secondPin, secondPart);
}

void setPoint(uint32_t dig){
	int secondPart = 0;
	switch(dig){
		case 0:
			secondPart = 0x0E;
			break;
		case 1:
			secondPart = 0x00;
			break;
		case 2:
			secondPart = 0x0C;
			break;
		case 3:
			secondPart = 0x0E;
			break;
		case 4:
			secondPart = 0x06;
			break;
		case 5:
			secondPart = 0x0A;
			break;
		case 6:
			secondPart = 0x0A;
			break;
		case 7:
			secondPart = 0x0E;
			break;
		case 8:
			secondPart = 0x0E;
			break;
		case 9:
			secondPart = 0x0E;
			break;
		default:
			secondPart = 0x00;
			break;
	}
	SLCD_SetFrontPlaneSegments(LCD, 8, secondPart | 0x01);
}

void setNumber(uint32_t num){
	if (num < 0 || num > 9999) {
		PRINTF("Error: The number must be a four-digit integer.\n");
	    return;
	}
	int thousands = num / 1000;
	int hundreds = (num / 100) % 10;
	int tens = (num / 10) % 10;
	int ones = num % 10;

	setDigit(thousands, 0);
	setDigit(hundreds, 1);
	setDigit(tens, 2);
	setDigit(ones, 3);
}

void setDecimal(float dec){
	if (dec < 0.0 || dec > 99.99) {
		PRINTF("Error: Number out of range (00.00 to 99.99).\n");
	    return;
	}

	int rounded = (int)(dec * 100 + 0.5);
	int tens = rounded / 1000;
	int ones = (rounded / 100) % 10;
	int tenths = (rounded / 10) % 10;
	int hundredths = rounded % 10;

	setDigit(tens, 0);
	setDigit(ones, 1);
	setPoint(ones);
	setDigit(tenths, 2);
	setDigit(hundredths, 3);
}


