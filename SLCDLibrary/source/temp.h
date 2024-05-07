#ifndef TEMP_H_
#define TEMP_H_

#include <stdint.h> //include for int types


//use typical range of 22 - 30 Celsius (R,G,B)
// 30 C: (64, 0, 0)
// 26 C: (0, 64, 0)
// 22 C: (0, 0, 64)

void hotter(grb32_t * led);

void cooler(grb32_t * led);

void color_picker(float temp, grb32_t * led);

void colorFromTemp(float temp, grb32_t * led);

#endif /* TEMP_H_ */
