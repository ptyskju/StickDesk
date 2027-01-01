#include "emu/desk.h"
// What does a day cost? The budgets are a little above what it costs now, so a change that wakes StickDesk more often shows up here. mAh from assumed currents, see emu.h; the battery holds 250.

struct Day { const char* name; double hours, budget; int looks; void (*before)(); };
static Stats live(const Day& d) { W.mA.led = 0; start(); date("2026-12-22 07:00:00"); deviceClock(); if (d.before) d.before(); cfgApply(); cfgSave(); sleepNow(); stats(true); W.log.clear();
  const double part = d.hours * 3600000. / (d.looks + 1); for (int i = 0; i <= d.looks; i++) { run(part); if (i < d.looks) { press(KEY1); CHECK(sleepNow()); } } const Stats s = stats();
  printf("    %-44s %5.2f mAh | %3u wakes, %5.0f s awake, %5.0f s lit, %4.0f s fast | %2u joins, %2u scans, %4.0f s wifi, %4.0f s bluetooth | %3u flash\n", d.name, s.mAh, s.wakes, s.awakeS, s.litS, s.fastS, s.joins, s.scans, s.wifiS, s.bleS, s.flash); return s; }
static void away() { for (Ap& a : W.aps) a.up = false; }
static void noNight() { date("2026-12-22 22:00:00"); deviceClock(); }
#define DAY(name, hours, looks, budget, before) TEST(name) { const Stats s = live({name, hours, budget, looks, before}); CHECK(s.mAh < budget); }
DAY("a day on the desk, nobody looks", 24, 0, 3.3, nullptr)
DAY("a day with three looks", 24, 3, 3.5, nullptr)
DAY("a day with thirty looks", 24, 30, 5.6, nullptr)
DAY("a night, 22 to 6", 8, 0, 1.1, noNight)
DAY("a day away from every known network", 24, 0, 3.5, away)
DAY("a day near a hidden network, away from five known ones", 24, 0, 5, [] { away(); W.aps.push_back({"Hidden", "password2", -60, 6}); W.aps.back().hidden = true; for (int i = 1; i < 5; i++) { known[i] = known[0]; sprintf(known[i].ssid, "Place %d", i); } knownCount = 5; const uint8_t* k = (const uint8_t*)known; W.nvs["wifi"]["n"] = {5}; W.nvs["wifi"]["k"].assign(k, k + sizeof(Known) * 5); })
DAY("a day without weather", 24, 0, 3, [] { cfg.wxEvery = 0; })
DAY("a day with Trackers on, nobody walks", 24, 0, 6.5, [] { cfg.trackers = 1; })
DAY("a day with everything off", 24, 0, 3, [] { cfg.wxEvery = cfg.sync = cfg.trackers = 0; })
DAY("a night with a book on KEY1", 8, 0, 2, [] { noNight(); down(KEY1); })
TEST("a day with Trackers on and 6000 steps") { W.mA.led = 0; start({.tweak = [] { cfg.trackers = 1; }}); date("2026-12-22 07:00:00"); deviceClock(); sleepNow(); stats(true); for (int i = 0; i < 288; i++) { if (i >= 12 && i < 180 && i % 7 < 3) walk(83); run(300000); } const Stats s = stats(); printf("    %-44s %5.2f mAh | %3u wakes, %5.0f s awake, %4.0f s bluetooth\n", "a day with Trackers on and 6000 steps", s.mAh, s.wakes, s.awakeS, s.bleS); CHECK(s.mAh < 12); }
