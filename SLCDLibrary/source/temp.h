#ifndef TEMP_H_
#define TEMP_H_

#include <stdint.h> //include for int types



void hotter(grb32_t * led);

void cooler(grb32_t * led);

void color_picker(float temp, grb32_t * led);

void colorFromTemp(float temp, grb32_t * led);

#endif /* TEMP_H_ */
