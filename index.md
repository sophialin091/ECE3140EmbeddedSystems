# Thermal LEDs

You can modify this page to create your final project page. Right now, the page is generated from a Markdown file (index.md) in the `page` branch. You can edit it directly from the git web interface or push it to the branch. There are a few [standard themes](https://pages.github.com/themes/) github provides. This one is `minimal`. If you'd like to change it, you can edit the `\_config.yml` file.

The Markdown interface is easy, but if you would like to do something different you can add an index.html file to the branch (and any supporitng style sheets etc.) and it will be served as the webpage instead. 

# Expected page structure 

We would like your final project page to have the following structure:
- A very catchy title
- An overview section about the project
- A system diagrm that shows the major hw/sw components and how they interact 
- A short video (3-4 min) that covers:
  - Who you are
  - Project title and idea
  - Technical approach
  - A demo of the working product
  - Any technical difficulties you faced or your testing/debugging approach. Think of what YOU would have liked to know BEFORE you started this project.
  - _Please keep to the 3-4min lenght since we will ask students to watch a bunch of these. If you want a longer video that goes into more detail you can add anohter one in the technical section_. 
- Technical approach (This should be more detailed than the information in the video)
- Testing / debugging aproach
- Team work (if applicable)
- Outside resrouces

## Project Report

#### Overview (Fill in for web checkin May 3)
In addition to the text, this should have the video (not needed by May 3) and the system diagram in it. You can embed an youtube video here. Please use a horizontal layout for the video if possible. 

We will create a thermal LED that changes its color based on the temperature of an external thermistor. We will use the onboard ADC on the FRDM-KL46Z to get readings from the thermistor. Then, we will use the Steinhart-Hart equation to calculate the temperature in degrees Celsius. Higher temperatures will correspond to warmer colors and lower temperatures will show cooler colors on the LED. We will use the onboard LCD screen to display the temperature at a rate of 1 Hz. The display will update the LCD screen with the most recent temperature once every second. Additionally, we will observe the rate of change. If the rate of change is negative, the onboard green LED will turn on. If the rate of change is positive, the red onboard LED will turn on.

#### Technical Approach (Fill in for web checkin May 3)
Use pictures and diagram where appropriate. For the checkin we want a draft of this section, you are free to change it further. 

![alt text](<Screenshot 2024-05-03 231925.png>)

Our design uses the FRDM board to process the analog output of a voltage divider circuit. From the measured voltage, we will calculate the temperature. We will use the calculated temperature to adjust the RGB values of the external LED. The FRDM-KL46Z will also compute the rate of change in temperature based on the change in analog voltage on the ADC, and blink the corresponding on-board LEDs. It additionally will output the temperature to the onboard LCD screen. All three functions will be running concurrently. There will be a timer interrupt every second to update the LCD screen.


#### Testing and Debugging
Talk about your testing approach or subtle bugs you made/found.
#### Team Work 
How did you coordinate? Who was responsible for what? You can skip this section if you work alone. 
#### Outside Resources
If you are using a code base from outside of class, or found a particular resource helpful, please put it here. 



# Light Responsive LEDs
## Overview
The purpose of this project was to design, implement, and test an embedded system that dynamically changes the color of an external LED based on the output of a light sensor. This system features an onboard Segment LCD that displays the value of the light sensor, as well as onboard LEDs that indicate whether the light intensity is increasing or decreasing.

The block diagram below gives a high-level overview of the design (Figure 1). First, the onboard ADC converts light sensor outputs into digital readings. Then, these readings are displayed on the onboard LCD screen and used to change the color of the external LED. If the light intensity is increasing, the green onboard LED turns on; if the light intensity is decreasing, the red onboard LED turns on. We established a serial connection between the FRDM-KL46Z and our personal computers for debugging and testing purposes.

Figure 1. Block Diagram

Key Concepts: LEDs, Light Sensors, ADCs, LCD Screens, Concurrency, Locking, PIT Interrupts


### Technical Approach
Onboard LCD Segment
The FRDM-KL46Z includes a 4x8 Segment LCD (LUMEX LCD-S401M16KR) that allows us to display alphanumeric characters and symbols. To do this, we activate one of the common pins and selectively activate the segment pins that correspond to a certain number. Repeating this process for all 4 common lines, we are able to display integers ranging from 0 to 9999 or floating point numbers ranging from  00.00 to 99.99.


For encapsulation, we created a library of functions that perform different actions with the LCD. SLCD_Setup() is used to initialize the sLCD screen. First, the clock configuration is set with the appropriate parameters. BOARD_InitPins(), BOARD_BootClockRUN(), and SLCD_GetDefaultConfig() are used to initialize the board pins, configure the system, and retrieve default configuration settings respectively. Then, the sLCD module is initialized with the specified settings using the SLCD_Init() function. Finally, the plane phases of the LCD are set to prepare for displaying different numbers. 

There are two helper functions. The SLCD_TimeDelay() function is used to delay the execution of code by cycling NOP instructions. It takes an integer parameter corresponding to the number of cycles to delay. The setPoint() function toggles the decimal point on the SLCD between the second and third digit.
There are three functions that set a display value on the SLCD pins. The setDigit() function is used to set a digit at a given position on the SLCD. The setNumber() function sets a four-digit number on the SLCD. The setDecimal() function sets a decimal number from 00.00 to 99.99 on the SLCD.

### LED Color Picker
The function color_picker takes in two parameters as inputs: light_val and color. light_val is an int variable that holds the output of the light sensor. color is an instance of the struct grb32_t, which holds the numerical red, green, and blue values for the external LED. This function maps the range of possible light_val values (0 to 1000+) to the range of possible color intensities (0-64). We chose to set the upper limit the intensity of each color to about a quarter of the possible max intensity value. When the light value is at the lower bound of 0 (high light intensity), the external LED should display blue. When the light value reaches 1000 (low light intensity), the external LED should be red. Any light value above 1000 will display a white LED. Values between 0 and 1000 will be assigned a color based on their position in the range. Light values closer to 0 will be cooler colors and those closer to 1000 will be warm colors. There are four different states in between pure blue and pure red: increasing green, decreasing blue, increasing red, and decreasing green. A formula is used to determine the approximate mapping of light_val to appropriate color intensities. 
Onboard LED Indicators
If the light intensity is increasing, the green onboard LED turns on; if the light intensity is decreasing, the red onboard LED turns on. We accomplish this using a function called checkChange(). We use a temporary variable to store the value of previous light sensor readings so that current readings can be compared with it.

When the program first starts, the green onboard LED will be activated because the temporary variable is initialized at 0, which means any reading will be interpreted as an increase. As more readings are taken, the checkChange function compares the current reading with the previous reading and turns on/off the appropriate LEDs. It is important to note that a higher reading on the light sensor corresponds to a lower light intensity.

### Concurrency
To implement this project, we needed to design a concurrency package capable of having three separate processes running concurrently: 1) a function reading light intensity from the light sensor and displaying the corresponding color on the external LED, 2) a function calculating whether the light intensity was increasing or decreasing and turning on the appropriate red or green onboard LED, and 3) a function that displays the current light value to the sLCD screen.

To implement concurrency, we utilized 2 PIT (Periodic Interrupt Timers) channels on the FRDM board. PIT[0], is used to context switch between processes 1 and 2, which hold the LED setup and SLCD code respectively. Because both the SLCD and the serial LEDs make modifications to the MCG ( Multipurpose Clock Generator) we needed to ensure that the setup function calls for each of the respective processes did not interfere with each other to cause unintentional behavior. 


Above: MCG Configuration Diagram

From our research, both the SDK used by the SLCD and the setup function for the serial LEDs utilize PEE mode (PLL Engaged External Mode), which is an MCG operation mode that utilizes the 8MHz crystal oscillator on the board as an external reference clock and a Phased Locked Loop to set the system clock. The 15 MHz function necessary to initialize the LEDs however utilizes a different clock divider than the one given in the SLCD SDK. Through our testing, having both processes run at the same clock speed resulted in either broken LED behavior, or broken SLCD behavior. We managed to resolve this issue by isolating the setup functions for each process into separate contexts, and surrounding the critical setup sections of each of these processes in a lock to ensure that collisions did not occur. This success however comes at the cost of timesharing the CPU, resulting in a slower SLCD and LED update speed. The checkChange() function however did not have conflicts running on either clock setting, so we were able to isolate it into the PIT[1] channel interrupt. Using a load value = DEFAULT_SYSTEM_CLOCK, we are able to obtain a call to checkChange every second. 
### Testing and Debugging 
Getting the onboard LCD to work required a lot of trial and error testing. The FRDM-KL46Z user manual doesn’t tell us which pin corresponds to each segment, so we had to activate each pin individually to create a table. We used this table to determine which combination of pins needed to be activated to construct different numbers. This testing process was tedious, and there was probably a better way to do this.

We debugged the project using print statements that displayed the value of different variables. To do this, we had to create a serial connection between the FRDM-KL46Z and our personal computers. This allowed us to use the PRINTF() function to display variables in the serial terminal. We used the serial terminal to verify the functionality of the onboard light sensor. By printing the light sensor output, we learned that the higher light intensities corresponded to lower values. This meant that we had to reverse the red and green LEDs in the checkChange() function. 

When we put the LED color change function and the LCD display function into the same process queue, we found that the LED colors were inaccurate. We also used the serial terminal to display the RGB values of the LED. To our surprise, the RGB values were accurate! This meant that the clock frequency used by the LCD screen was different from the clock frequency used by the external LEDs. To fix this issue, we call each peripheral’s setup function before using each peripheral.

Another method we used to check the RGB values was to use the variable table in the MCUxpresso IDE. led_val.red, led_val.green, and led_val.blue were all added to the table so that we were able to view the values as we stepped through the code in debug mode.

At first, when the team attempted to complete different sections of the project individually and then combine it together, we ran into issues. First, Sophia wrote the functions to control the LED colors. At the same time, Steven wrote a code that displayed numbers on the sLCD. However, when the team tried combining these two separate codes into one project, we noticed that there was a very obvious error. The sLCD was displaying the correct integer value but the LEDs were not outputting the expected colors. We used an array of values to test, where each consecutive element was no larger than 5 units off from the previous element. Theoretically, we would expect the LED color to be relatively constant with minor changes in shade, since the light values did not change very much. However, we were seeing big jumps in color, with inconsistent flickering in the LED. In order to debug this, we commented out and ran the code one line at a time, to try to figure out which part of the code was causing an issue. When SLCD_Setup() was commented out, with all the rest of the code the same, the colors on the external LEDs were functioning as expected. With this in mind, we concluded that there must be an issue with how we are interacting with the clock. Since sLCD_Setup() modifies the clock frequency, this means that the sLCD and the LEDs run on different frequencies. 
### Teamwork
We coordinated with each other using iMessage, and utilized our shared Github repository to share code and coordinate changes. Each member would make changes and contributions to the project in their own branch of the repository. After ensuring that our contributions were functional, we would ask our teammates to double check the code before merging to the main branch. This process of development and verification ensured that the code on the main branch was always functional. In the beginning, we broke down the project into three different sections: LCD, LEDs, and concurrency. Evan was responsible for concurrency, Sophia was responsible for the LEDs, and Steven was responsible for the LCD. That being said, each member contributed significantly to all sections of the project. Each group member contributed equally to the final report. We wrote about the sections of the project that we were the most familiar with.

### Outside Resources
FRDM-KL46Z User’s Manual
KL46 Sub-Family Reference Manual
Display Easily on a Segment LCD
EdDiscussion

### Code Resources
ADC Demo for Light Sensor
SDK Example for LCD Screen
Labs 1 to 5



