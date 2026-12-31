/* StickDesk - a desk gadget for the M5Stack StickS3 (upright 135x240 or sideways 240x135)
   Board: "ESP32S3 Dev Module", USB CDC On Boot: Enabled, Flash: 8MB, Partition: 8M with spiffs, PSRAM: OPI
   Libraries: M5Unified, M5GFX, NimBLE-Arduino 2.x

   Button set guide (default):   KEY1 = do it, hold = back      KEY2 = next, hold = reset       both = what the buttons do here
   Button set classic:           KEY1 = select   KEY2 = next/back   hold KEY2 = back to the clock
   Button set launcher:          KEY1 = next, hold = select   KEY2 = previous, hold = back, twice = shortcut       */
// The code lives in desk.cpp (main program), ui.cpp (screens), radio.cpp (Wi-Fi/Bluetooth), hw.cpp (hardware) and sound.cpp (every sound).
#include <M5Unified.h>
