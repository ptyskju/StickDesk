# Weather app: design proposals for 1.3.0

Five designs, top to bottom: Plain, Walk, Tower, Close-up, Next hours. Not part of the firmware. The weather values are made up.

![Sideways](sideways.png)

![Upright](upright.png)

- **Background:** eight colours from freezing to hot, starting at below −10, −10, 0, 6, 12, 18, 24 and 30 °C, mixed for each theme (`RAMP` in `weather.h`). Mono stays black. Night red stays dark red and gets slightly brighter as it gets warmer.
- **The dog:** yellow jacket below 0 °C, grey sweater from 0 to 5 °C, only a collar above that. It uses the rounded temperature on screen.
- **Files:** `dog.py` has the sprites, `weather.h` the designs, `render.py` draws the pictures above.

Remove this folder once the chosen design is in `StickWatch/ui.cpp` and `portrait.h`.
