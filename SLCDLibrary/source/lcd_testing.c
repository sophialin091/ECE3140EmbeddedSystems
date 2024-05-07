#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include <slcd.h>

/**
 * This test displays the number 712 on the SLCD
 */
static void test1(){
	setNumber(712);
	SLCD_StartDisplay(LCD);
	SLCD_TimeDelay(0xFFFFFFU);
	SLCD_StopDisplay(LCD);
}


/**
 * This test displays the decimal number 91.93 on the SLCD
 */
static void test2(){
	setDecimal(91.93);
	SLCD_StartDisplay(LCD);
	SLCD_TimeDelay(0xFFFFFFU);
	SLCD_StopDisplay(LCD);
}


int main(void)
{
    SLCD_Setup();
    test1();
    test2();
    while(1){}
}

