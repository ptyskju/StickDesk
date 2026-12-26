# Weather app: design proposals for 1.3.0

Four versions of the walking dog, all with the bar the other apps have and with the temperatures of the coming hours. Not part of the firmware. The weather values are made up. The first round, with five different designs, is in commit 17f5c75.

![The four versions, sideways and upright](options.png)

- **The bar:** as in every other app, with the clock. The icon is the weather outside now. Sideways it also has the high and low of the day.
- **Background:** eight colours from freezing to hot, starting at below −10, −10, 0, 6, 12, 18, 24 and 30 °C, mixed for each theme (`RAMP` in `weather.h`). Mono stays black. Night red stays dark red and gets slightly brighter as it gets warmer.
- **The dog:** red jacket below 0 °C, grey sweater from 0 to 5 °C, only its red collar above that. It uses the rounded temperature on screen.
- **Size:** about 20 KB of program space with option A or B, measured on 1.2.8: the screen 10.9, the dog and everything that moves 7.3, fetching the forecast 1.5. Settings, menu item and web page not included.
- **Files:** `dog.py` has the sprites, `weather.h` the designs, `render.py` draws the picture above.

Remove this folder once the chosen design is in `StickWatch/ui.cpp` and `portrait.h`.
