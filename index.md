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




