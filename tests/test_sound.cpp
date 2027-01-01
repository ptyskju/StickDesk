#include "emu/desk.h"
// sound.cpp: the only place that drives the speaker.

static void quiet() { start(); run(300); sndOff(); W.tones.clear(); }
static void warm() { start(); press(KEY2); run(1000); W.tones.clear(); }   // on the clock the amplifier only goes on after a press
static double at(size_t i) { return (W.tones[i].us - W.tones[0].us) / 1000.; }

TEST("a beep waits until the amplifier is warm, 300 ms") { quiet(); go(S_SOUND); run(1000); go(S_MENU); sndOff(); const int64_t t = trueMs(); sndPlay({{2200, 130}}); CHECK_EQ(W.tones.size(), (size_t)0); REQUIRE(until([] { return W.tones.size() > 0; }, 1000)); CHECK_NEAR(trueMs() - t, 310, 30); CHECK_EQ((int)W.tones[0].hz, 2200); CHECK_EQ((int)W.tones[0].ms, 130); }
TEST("warmed up it sounds at once") { warm(); REQUIRE(sndReady()); sndPlay({{1800, 60}}); CHECK_EQ(W.tones.size(), (size_t)1); }
TEST("three beeps: in order, with the pauses") { start(); run(1000); W.tones.clear(); sndPlay({{2200, 130}, {0, 90}, {1100, 200}, {0, 90}, {3300, 50}}); run(1500); REQUIRE(W.tones.size() == 3); CHECK_NEAR(at(1), 220, 30); CHECK_NEAR(at(2), 535, 50);   /* 510 plus the loop coming by, 516 to 560 depending on the moment */ CHECK_EQ((int)W.tones[1].hz, 1100); CHECK_EQ((int)W.tones[2].hz, 3300); }
TEST("Sound off: no beep, no click, and the amplifier stays off") { start({.tweak = [] { cfg.sound = 0; }}); sleepNow(); press(KEY1); run(2000); W.tones.clear(); sndPlay({{2200, 130}}); sndWarm(); run(1000); CHECK_EQ(W.tones.size(), (size_t)0); CHECK(!speakerOn()); }
TEST("turning Sound off in the middle of a row of beeps ends it") { warm(); sndPlay({{2200, 130}, {0, 300}, {2200, 130}, {0, 300}, {2200, 130}}); run(200); cfg.sound = 0; run(1500); CHECK_EQ(W.tones.size(), (size_t)1); }
TEST("a new row replaces the old one, and {} only ends it") { warm(); sndPlay({{1000, 100}, {0, 200}, {1000, 100}}); run(50); sndPlay({{3000, 100}}); run(1000); REQUIRE(W.tones.size() == 2); CHECK_EQ((int)W.tones[1].hz, 3000); sndPlay({{1000, 100}, {0, 200}, {1000, 100}}); run(50); sndPlay({}); run(1000); CHECK_EQ(W.tones.size(), (size_t)3); }
TEST("more than 8 notes: the rest is left out") { start(); run(1000); W.tones.clear(); sndPlay({{1, 20}, {2, 20}, {3, 20}, {4, 20}, {5, 20}, {6, 20}, {7, 20}, {8, 20}, {9, 20}, {10, 20}}); run(1500); CHECK_EQ(W.tones.size(), (size_t)SND_NOTES); }
TEST("sndOff ends everything and nothing comes after it") { warm(); sndPlay({{1000, 100}, {0, 200}, {1000, 100}}); run(50); sndOff(); CHECK(!speakerOn()); for (int i = 0; i < 50; i++) { sndTick(); delay(10); } CHECK_EQ(W.tones.size(), (size_t)1); }
TEST("starting a beep ends the microphone first") { start(); open(S_SOUND); CHECK(M5.Mic.isRunning()); CHECK(!speakerOn()); sndPlay({{2200, 50}}); CHECK(speakerOn()); CHECK(!M5.Mic.isRunning()); }
TEST("looking at the clock leaves the amplifier off, a press turns it on, and asleep it is off again") { start(); run(1000); CHECK(!speakerOn()); press(KEY2); run(500); CHECK(sndReady()); CHECK(sleepNow()); CHECK(!speakerOn()); }
