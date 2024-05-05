//test color_picker function

#include "led.h"
#include "temp.h"

void main(void){
	grb32_t led_val;
	float temp;
	set15MHz();
	led_init();
	delay(1);

	for (temp = 21.6; temp<31; temp += 0.1){
		color_picker(temp,&led_val);
		set_led(led_val);
		delay(300);
	}
}
