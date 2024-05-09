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

#define MCG_PLL_DISABLE                                   0U  /*!< MCGPLLCLK disabled */
#define OSC_CAP0P                                         0U  /*!< Oscillator 0pF capacitor load */
#define OSC_ER_CLK_DISABLE                                0U  /*!< Disable external reference clock */
#define SIM_OSC32KSEL_LPO_CLK                             3U  /*!< OSC32KSEL select: LPO clock */
#define SIM_PLLFLLSEL_MCGFLLCLK_CLK                       0U  /*!< PLLFLL select: MCGFLLCLK clock */
#define SIM_PLLFLLSEL_MCGPLLCLK_CLK                       1U  /*!< PLLFLL select: MCGPLLCLK clock */


const mcg_config_t mcgConfig_BOARD_BootClockRUN =
    {
        .mcgMode = kMCG_ModePEE,                  /* PEE - PLL Engaged External */
        .irclkEnableMode = kMCG_IrclkEnable,      /* MCGIRCLK enabled, MCGIRCLK disabled in STOP mode */
        .ircs = kMCG_IrcSlow,                     /* Slow internal reference clock selected */
        .fcrdiv = 0x0U,                           /* Fast IRC divider: divided by 1 */
        .frdiv = 0x0U,                            /* FLL reference clock divider: divided by 32 */
        .drs = kMCG_DrsLow,                       /* Low frequency range */
        .dmx32 = kMCG_Dmx32Default,               /* DCO has a default range of 25% */
        .pll0Config =
            {
                .enableMode = MCG_PLL_DISABLE,    /* MCGPLLCLK disabled */
                .prdiv = 0x1U,                    /* PLL Reference divider: divided by 2 */
                .vdiv = 0x0U,                     /* VCO divider: multiplied by 24 */
            },
    };
const sim_clock_config_t simConfig_BOARD_BootClockRUN =
    {
        .pllFllSel = SIM_PLLFLLSEL_MCGPLLCLK_CLK, /* PLLFLL select: MCGPLLCLK clock */
        .er32kSrc = SIM_OSC32KSEL_LPO_CLK,        /* OSC32KSEL select: LPO clock */
        .clkdiv1 = 0x10010000U,                   /* SIM_CLKDIV1 - OUTDIV1: /2, OUTDIV4: /2 */
    };

const sim_clock_config_t simConfig_BOARD_ResetClockConfig=
{
       .pllFllSel = SIM_PLLFLLSEL_MCGPLLCLK_CLK, /* PLLFLL select: MCGPLLCLK clock */
       .er32kSrc = 0U,        /* OSC32KSEL select: LPO clock */
       .clkdiv1 = 0x10010000U,                   /* SIM_CLKDIV1 - OUTDIV1: /2, OUTDIV4: /2 */
   };


const osc_config_t oscConfig_BOARD_BootClockRUN =
    {
        .freq = 8000000U,                         /* Oscillator frequency: 8000000Hz */
        .capLoad = (OSC_CAP0P),                   /* Oscillator capacity load: 0pF */
        .workMode = kOSC_ModeOscLowPower,         /* Oscillator low power */
        .oscerConfig =
            {
                .enableMode = kOSC_ErClkEnable,   /* Enable external reference clock, disable external reference clock in STOP mode */
            }
    };

static void CLOCK_CONFIG_SetFllExtRefDiv(uint8_t frdiv)
{
    MCG->C1 = ((MCG->C1 & ~MCG_C1_FRDIV_MASK) | MCG_C1_FRDIV(frdiv));
}


void SLCD_Setup(){
	slcd_config_t config;
	slcd_clock_config_t clkConfig = {kSLCD_AlternateClk1, kSLCD_AltClkDivFactor1, kSLCD_ClkPrescaler01, false};

	/* Hardware initialize. */
	//BOARD_InitPins();
	/* Port A Clock Gate Control: Clock enabled */
	    CLOCK_EnableClock(kCLOCK_PortA);
	    /* Port B Clock Gate Control: Clock enabled */
	    CLOCK_EnableClock(kCLOCK_PortB);
	    /* Port C Clock Gate Control: Clock enabled */
	    CLOCK_EnableClock(kCLOCK_PortC);
	    /* Port D Clock Gate Control: Clock enabled */
	    CLOCK_EnableClock(kCLOCK_PortD);
	    /* Port E Clock Gate Control: Clock enabled */
	    CLOCK_EnableClock(kCLOCK_PortE);

	    /* PORTA1 (pin 35) is configured as UART0_RX */
	    //PORT_SetPinMux(PORTA, 1U, kPORT_MuxAlt2);

	    /* PORTA2 (pin 36) is configured as UART0_TX */
	    //PORT_SetPinMux(PORTA, 2U, kPORT_MuxAlt2);

	    /* PORTB10 (pin 60) is configured as LCD_P10 */
	    PORT_SetPinMux(PORTB, 10U, kPORT_PinDisabledOrAnalog);

	    /* PORTB11 (pin 61) is configured as LCD_P11 */
	    PORT_SetPinMux(PORTB, 11U, kPORT_PinDisabledOrAnalog);

	    /* PORTB21 (pin 67) is configured as LCD_P17 */
	    PORT_SetPinMux(PORTB, 21U, kPORT_PinDisabledOrAnalog);

	    /* PORTB22 (pin 68) is configured as LCD_P18 */
	    PORT_SetPinMux(PORTB, 22U, kPORT_PinDisabledOrAnalog);

	    /* PORTB23 (pin 69) is configured as LCD_P19 */
	    PORT_SetPinMux(PORTB, 23U, kPORT_PinDisabledOrAnalog);

	    /* PORTB7 (pin 57) is configured as LCD_P7 */
	    PORT_SetPinMux(PORTB, 7U, kPORT_PinDisabledOrAnalog);

	    /* PORTB8 (pin 58) is configured as LCD_P8 */
	    PORT_SetPinMux(PORTB, 8U, kPORT_PinDisabledOrAnalog);

	    /* PORTC17 (pin 91) is configured as LCD_P37 */
	    PORT_SetPinMux(PORTC, 17U, kPORT_PinDisabledOrAnalog);

	    /* PORTC18 (pin 92) is configured as LCD_P38 */
	    PORT_SetPinMux(PORTC, 18U, kPORT_PinDisabledOrAnalog);


	    /* PORTD0 (pin 93) is configured as LCD_P40 */
	    PORT_SetPinMux(PORTD, 0U, kPORT_PinDisabledOrAnalog);

	    /* PORTE4 (pin 5) is configured as LCD_P52 */
	    PORT_SetPinMux(PORTE, 4U, kPORT_PinDisabledOrAnalog);

	    /* PORTE5 (pin 6) is configured as LCD_P53 */
	    PORT_SetPinMux(PORTE, 5U, kPORT_PinDisabledOrAnalog);

	//BOARD_BootClockRUN();
	 /* Set the system clock dividers in SIM to safe value. */
	CLOCK_SetSimSafeDivs();
	/* Initializes OSC0 according to board configuration. */
	CLOCK_InitOsc0(&oscConfig_BOARD_BootClockRUN);
	CLOCK_SetXtal0Freq(oscConfig_BOARD_BootClockRUN.freq);
	/* Configure FLL external reference divider (FRDIV). */
	CLOCK_CONFIG_SetFllExtRefDiv(mcgConfig_BOARD_BootClockRUN.frdiv);
	/* Set MCG to PEE mode. */
	CLOCK_BootToPeeMode(kMCG_OscselOsc,
						kMCG_PllClkSelPll0,
						&mcgConfig_BOARD_BootClockRUN.pll0Config);
	/* Configure the Internal Reference clock (MCGIRCLK). */
	CLOCK_SetInternalRefClkConfig(mcgConfig_BOARD_BootClockRUN.irclkEnableMode,
								  mcgConfig_BOARD_BootClockRUN.ircs,
								  mcgConfig_BOARD_BootClockRUN.fcrdiv);
	/* Set the clock configuration in SIM module. */
	CLOCK_SetSimConfig(&simConfig_BOARD_BootClockRUN);

	/* Set SystemCoreClock variable. */
	//SystemCoreClock = DEFAULT_SYSTEM_CLOCK;
	SystemCoreClock = BOARD_BOOTCLOCKRUN_CORE_CLOCK;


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
//	/* Set SLCD back plane phase. */
//	SLCD_SetBackPlanePhase(LCD, 40, kSLCD_PhaseAActivate); /* SLCD COM1 --- LCD_P40. */
//	SLCD_SetBackPlanePhase(LCD, 52, kSLCD_PhaseBActivate); /* SLCD COM2 --- LCD_P52. */
//	SLCD_SetBackPlanePhase(LCD, 19, kSLCD_PhaseCActivate); /* SLCD COM3 --- LCD_P19. */
//	SLCD_SetBackPlanePhase(LCD, 18, kSLCD_PhaseDActivate); /* SLCD COM4 --- LCD_P18. */
}

void SLCD_TimeDelay(uint32_t count){while (count--){__NOP();}}



void SLCD_Free(){
	CLOCK_DisableClock(kCLOCK_PortA);
		    /* Port B Clock Gate Control: Clock enabled */
    CLOCK_DisableClock(kCLOCK_PortB);
		    /* Port C Clock Gate Control: Clock enabled */
	CLOCK_DisableClock(kCLOCK_PortC);
	/* Port D Clock Gate Control: Clock enabled */
	CLOCK_DisableClock(kCLOCK_PortD);
	/* Port E Clock Gate Control: Clock enabled */
	CLOCK_DisableClock(kCLOCK_PortE);

	//CLOCK_SetSimConfig(&simConfig_BOARD_ResetClockConfig);
	SystemCoreClock = DEFAULT_SYSTEM_CLOCK;
	set15MHz();

}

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


