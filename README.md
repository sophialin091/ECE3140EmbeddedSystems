# Project Descriptions for Team ctw54

## ctw54
My current idea is to make a price book and matching algorithm for fixed–income trading on the board using some external WiFi click to gather a continuous stream of data from an order book (probably Bloomberg). So what you'd see when you run my program is 1. the wifi click connects to the market database 2. as orders arise and are sent to the frdm board, they are processed and a few things can happen if a matching order exists in the price book stored on the board (most likely implemented as a hashmap), the matching algo runs and if it determines a valid match, we pair the orders together and output that ideally in some script I'll write but failing that the terminal. If a match is not found, the order is pushed onto the book data structure. Depending on how hard the rest of this is, the matching algorithm itself will have some dynamic features to say if this current order meets some criteria to update our weights but if that's too hard it'll just be a static liquidity-prioritizing algorithm that basically just checks does an order that meets some matching criteria exist in the book. To add more board functionality I also imagine using the LCD screen to output a message or something when matches are made but this isn't a well-defined idea. 

If I get feedback on this and it seems too hard plan B is a more conventional embedded project– maybe something where you can shake the board and the LCD will output some reading from the accelerometer of how fast it went– I just made that up so it may or may not be feasible. 
# Feedback
# Project Web-Page

The project web-pages will also be hosted on github in this repo in the "page" branch. You can edit it by switching branches and modifying the files, or by pushing to the branch. Here is a link to a minmal web-page that you can edit and modify: [https://pages.github.coecis.cornell.edu/ece3140-sp2024/ctw54](https://pages.github.coecis.cornell.edu/ece3140-sp2024/ctw54)
