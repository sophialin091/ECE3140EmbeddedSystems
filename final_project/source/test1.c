// test hotter/cooler functions
#include "led.h"
#include "temp.h"
//gitdwfd
void main(void){
	grb32_t led_vals[2];
	set15MHz();
	led_init();
	delay(1);

	led_vals[0].red=64; // don't go full power but set it 1/4 power
	led_vals[0].green=0;
	led_vals[0].blue=0;
	led_vals[1].red=0; // don't go full power but set it 1/4 power
	led_vals[1].green=0;
	led_vals[1].blue=64;
	set_leds(led_vals,2);
	delay(333);

	while(!(led_vals[0].blue==64 && led_vals[0].green==0 )){
		cooler(&led_vals[0]);
		hotter(&led_vals[1]);
//		led1_val.red +=5;
		set_leds(led_vals,2);
		delay(333);
	}
}
