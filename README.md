## Overview
*In addition to the text, this should have the video (not needed by May 3) and the system diagram in it. You can embed a Youtube video here. Please use a horizontal layout for the video if possible.*

We will create a thermal LED that changes its color based on the temperature of an external thermistor. We will use the onboard ADC on the FRDM-KL46Z to get readings from the thermistor. Then, we will use the Steinhart-Hart equation to calculate the temperature in degrees Celsius. Higher temperatures will correspond to warmer colors and lower temperatures will show cooler colors on the LED. We will use the onboard LCD screen to display the temperature at a rate of 1 Hz. The display will update the LCD screen with the most recent temperature once every second. Additionally, we will observe the rate of change. If the rate of change is negative, the onboard green LED will turn on. If the rate of change is positive, the red onboard LED will turn on.

## Technical Approach
*Use pictures and diagrams where appropriate. For the check in we want a draft of this section, you are free to change it further.*
![[Pasted image 20240503231947.png]]
Our design uses the FRDM board to process the analog output of a voltage divider circuit. From the measured voltage, we will calculate the temperature. We will use the calculated temperature to adjust the RGB values of the external LED. The FRDM-KL46Z will also compute the rate of change in temperature based on the change in analog voltage on the ADC, and blink the corresponding on-board LEDs. It additionally will output the temperature to the onboard LCD screen. All three functions will be running concurrently. There will be a timer interrupt every second to update the LCD screen.
