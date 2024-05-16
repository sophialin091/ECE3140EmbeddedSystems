#include <stdint.h>
#include "led.h"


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
	if (temp>=0 && temp<=250){
		led->red = 0;
		led->green = (temp)*0.25;
		led->blue = 64;

	}
	else if (temp>=250 && temp<=500){
		led->red = 0;
		led->green = 64;
		led->blue = 64-(temp-250)*0.25;
	}
	else if (temp>=500 && temp<=750){
		led->red = (temp-500)*0.25;
		led->green = 64;
		led->blue = 0;
	}
	else if (temp>=750 && temp<=1000){
		led->red = 64;
		led->green = 64-(temp-750)*0.25;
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
