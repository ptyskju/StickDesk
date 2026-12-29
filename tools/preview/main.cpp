// Draws every clock face and every app with StickDesk's own code (StickDesk/ui.cpp) and writes the raw pixels to stdout.
//   render LANGUAGE THEME WIDTH HEIGHT      one RGB picture per face, then one per menu item except Settings; 240 x 135 or, with the screen turned upright, 135 x 240
#include "ui.h"
#include "unpack.h"
#include <stdio.h>
#include <stdlib.h>
#include <zlib.h>

uint8_t* unpack(const uint8_t* z, size_t zn, size_t n) {
  uint8_t* out = (uint8_t*)malloc(n); z_stream s = {}; inflateInit2(&s, -15);
  s.next_in = (Bytef*)z; s.avail_in = zn; s.next_out = out; s.avail_out = n;
  int r = inflate(&s, Z_FINISH); inflateEnd(&s);
  if (r != Z_STREAM_END) { fprintf(stderr, "unpack failed\n"); exit(1); }
  return out;
}

static Ui u;
static void net(int i, const char* s, int rssi, int ch, int auth) { strcpy(u.nets[i].ssid, s); u.nets[i].rssi = rssi; u.nets[i].ch = ch; u.nets[i].auth = auth; }
static void dev(int i, const char* n, const char* k, int rssi) { strcpy(u.devs[i].name, n); strcpy(u.devs[i].kind, k); u.devs[i].rssi = rssi; }

static void demo(bool tall) {   // made-up values, the same moment as the pictures in docs/img
  u.now.tm_hour = 16; u.now.tm_min = 51; u.now.tm_sec = 36; u.now.tm_wday = 2; u.now.tm_mday = 22; u.now.tm_mon = 11; u.now.tm_year = 126;
  slotsReset(u.slot); u.now.tm_yday = 355;
  u.timeOk = u.trackOn = true; u.bat = 82; u.daysLeft = 19; u.mAhScreen = 4.4f; u.mAhRadio = 2.6f; u.mAhSleep = 2.1f;
  u.steps = 6482; u.goal = 8000; u.sunriseMin = 527; u.sunsetMin = 992;
  static const uint16_t hist[] = {0, 0, 0, 0, 0, 0, 120, 640, 910, 260, 180, 420, 1150, 380, 240, 610, 1572}; memcpy(u.hist, hist, sizeof hist);
  net(0, TR("Thuis", "Home", "Dom"), -47, 6, 5); net(1, "Library", -63, 1, 3); net(2, "Coffee bar", -71, 11, 3); net(3, "Guest", -76, 11, 0); net(4, "Office", -83, 1, 6); u.netCount = tall ? 5 : 3;   // the upright screen has room for more
  dev(0, TR("Koptelefoon", "Headphones", "Słuchawki"), "Audio", -52); dev(1, TR("Fietslamp", "Bike light", "Lampka rowerowa"), "Bluetooth LE", -68); dev(2, "Thermometer", TR("Sensor", "Sensor", "Czujnik"), -80); dev(3, TR("Toetsenbord", "Keyboard", "Klawiatura"), "Bluetooth LE", -84); dev(4, TR("Weegschaal", "Scale", "Waga"), "Bluetooth LE", -91); u.devCount = tall ? 5 : 3;
  static const uint8_t load[13] = {38, 30, 14, 9, 28, 62, 34, 12, 8, 22, 47, 25, 6}, aps[13] = {4, 0, 0, 0, 0, 6, 0, 0, 0, 0, 3, 0, 0}; memcpy(u.chanLoad, load, 13); memcpy(u.chanAps, aps, 13); u.myChan = 6; u.chanBest = 10;
  u.guardCh = 6; u.guardSecs = 72;
  u.tvName = "Samsung"; u.fn = 1; u.gfn = 1; u.gtvState = 2;
  u.castState = CS_ON; u.castMedia = u.castPlaying = true; u.castCan = 31; u.castPos = 754; u.castDur = 2520; strcpy(u.castDev, TR("Woonkamer", "Living room", "Salon")); strcpy(u.castApp, "Podcasts"); strcpy(u.castTitle, TR("Ochtendshow", "Morning show", "Poranna audycja"));
  u.db = 58; u.dbPeak = 74; for (int i = 0; i < 20; i++) u.dbHist[i] = 48 + (i * 37 % 29);
  u.memoState = 1; u.memoSecs = 23; u.memoMax = 300; for (int i = 0; i < 24; i++) u.memoHist[i] = 40 + i * 83 % 200;
  u.swMs = 154300; u.swRun = true; u.laps[0] = 48200; u.laps[1] = 51700; u.laps[2] = 54400; u.lapCount = 3;
  u.timerLeft = 192; u.timerTotal = 300; u.timerRun = u.alarmOn = true; u.alarmH = 7; u.alarmDays = 0x3E;
  u.pomo = {{25, 50, 90}, {5, 10, 15}}; u.pomoTotal = 1500; u.pomoLeft = 930; u.pomoRun = true;
  u.cnt = {{10, 12, 5}, {3, 4, 5}}; u.cntSel = 1; u.cntReps = 10; u.cntSets = 3; u.cntN = 7;
  u.dice = DICE_2; u.diceVal[0] = 5; u.diceVal[1] = 3; u.diceLit = true; u.diceTurn = 1; u.ms = 1;
  u.wx = {-30, -10, -80, {-30, -40, -40, -50, -60, -60}, WX_SNOW}; u.wx.has = (1 << WXP_COUNT) - 1;
}

static uint32_t dot(Cv& c, int x, int y) { const auto q = c.readPixelRGB(x, y); return q.r << 16 | q.g << 8 | q.b; }
// The menu tile folds open into the bar of its app, so both must have the same colour. Only a recording (memo) and a Wi-Fi attack turn the bar red.
static void sameColour(Cv& c, int app, Screen s, bool tall) {
  u.menu = app; uiDraw(c, S_MENU, u); const uint32_t tile = dot(c, c.width() - 1, c.height() - 1);
  const uint8_t memo = u.memoState; u.memoState = 0; uiDraw(c, s, u); u.memoState = memo;
  if (dot(c, 1, tall ? 28 : c.height() - 1) != tile) { fprintf(stderr, "%s: the menu and the app have different colours (theme %d)\n", menuName(app), u.theme); exit(1); }
}

int main(int n, char** a) {
  static const Screen APPS[] = {S_WIFI, S_GUARD, S_CHAN, S_BLE, S_TRACK, S_GTV, S_CAST, S_REMOTE, S_SOUND, S_MEMO, S_WEATHER, S_STEPS, S_STOPW, S_TIMER, S_POMO, S_COUNT, S_DICE, S_BATT};   // the order of the menu
  static_assert(sizeof APPS / sizeof *APPS == MENU_COUNT - 1, "add the new menu item here");
  if (n != 5) return 1;
  const int w = atoi(a[3]), h = atoi(a[4]);
  gLang = atoi(a[1]); demo(h > w); u.theme = atoi(a[2]); if (u.theme >= THEME_COUNT) return 2;
  Cv c; c.setColorDepth(16); if (!c.createSprite(w, h)) return 1;
  uiInit();
  static lgfx::rgb888_t row[240];
  for (int i = 0; i < FACE_COUNT + MENU_COUNT - 1; i++) {
    u.face = i; u.timerRun = u.pomoRun = i >= FACE_COUNT;   // a running timer and Pomodoro only in the apps, so Twin console shows the alarm
    if (i >= FACE_COUNT) { sameColour(c, i - FACE_COUNT, APPS[i - FACE_COUNT], h > w); u.pomoBrk = true; sameColour(c, i - FACE_COUNT, APPS[i - FACE_COUNT], h > w); u.pomoBrk = false; }
    uiDraw(c, i < FACE_COUNT ? S_FACE : APPS[i - FACE_COUNT], u);
    for (int y = 0; y < h; y++) { c.readRect(0, y, w, 1, row); for (int x = 0; x < w; x++) { putchar(row[x].r); putchar(row[x].g); putchar(row[x].b); } }
  }
}
