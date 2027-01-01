#include "emu/desk.h"
// The green LED: lit while charging, and only then.

TEST("the LED is dark awake and asleep on battery, in every button set") { for (uint8_t k : {KEYS_GUIDE, KEYS_CLASSIC, KEYS_LAUNCHER}) { start({.keys = k}); CHECK(!ledLit()); sleepNow(); CHECK(!ledLit()); for (int i = 0; i < 12; i++) { run(3600000. / 3); CHECK(!ledLit()); } } }
TEST("the LED is lit while charging and goes out when full") { start(); W.pct = 90; plug(true); run(3000); CHECK(ledLit()); CHECK(u.charging); CHECK(u.bat <= 98); CHECK(until([] { return batteryPct() >= 100; }, 7200000)); run(20000); CHECK(!ledLit()); CHECK_EQ((int)u.bat, 100); }
TEST("unplugging puts the LED out") { start(); plug(true); run(3000); CHECK(ledLit()); plug(false); run(3000); CHECK(!ledLit()); CHECK(sleepNow()); CHECK(!ledLit()); }
TEST("plugging in wakes a sleeping StickDesk with the screen off, in every button set") { for (uint8_t k : {KEYS_GUIDE, KEYS_CLASSIC, KEYS_LAUNCHER}) { start({.keys = k}); sleepNow(); run(60000); plug(true); run(4000); CHECK(!asleep()); CHECK(ledLit()); CHECK_EQ(backlight(), 0); press(KEY1); run(500); CHECK(backlight() > 0); plug(false); CHECK(sleepNow()); } }
TEST("plugged in all night the screen stays off and the LED ends dark") { start(); W.pct = 60; sleepNow(); plug(true); run(3000); CHECK(ledLit()); run(8 * 3600000.); CHECK(!ledLit()); CHECK_EQ(backlight(), 0); CHECK_EQ((int)batteryPct(), 100); }
