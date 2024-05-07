#include <stdint.h>
#include "led.h"

//use typical range of 22 - 30 Celsius (R,G,B)
// 30 C: (64, 0, 0)
// 26 C: (0, 64, 0)
// 22 C: (0, 0, 64)

void hotter(grb32_t * led){
	if (led->green<64 && led->blue==64) {
		led->green +=8;
	}
	else if(led->blue>0 && led->green==64){
		led->blue -=8;
	}
	else if(led->red<64 && led->green==64){
		led->red +=8;
	}
	else {
		led->green -=8;
	}
}

void cooler(grb32_t * led){
	if(led->green<64 && led->red==64){
		led->green +=8;
	}
	else if (led->red>0 && led->green==64) {
		led->red -=8;
	}
	else if(led->blue<64 && led->green==64){
		led->blue +=8;
	}
	else {
		led->green -=8;
	}
}

void color_picker(float temp, grb32_t * led){
	if (temp>=22 && temp<=24){
		led->red = 0;
		led->green = (temp-22)*32;
		led->blue = 64;

	}
	else if (temp>=24 && temp<=26){
		led->red = 0;
		led->green = 64;
		led->blue = 64-(temp-24)*32;
	}
	else if (temp>=26 && temp<=28){
		led->red = (temp-26)*32;
		led->green = 64;
		led->blue = 0;
	}
	else if (temp>=28 && temp<=30){
		led->red = 64;
		led->green = 64-(temp-28)*32;
		led->blue = 0;
	}
	else {
		led->red = 64;
		led->green = 64;
		led->blue = 64;
	}
}

void colorFromTemp(float temp, grb32_t * led){
	led->red = ((temp - 20) * 6.4);
	led->green = 0;
	led->blue = (255 - (temp - 20) * 6.4);
}
