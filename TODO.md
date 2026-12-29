# To do

In no particular order. *Notes say what the code already has.*

- [ ] **OTA updates** over Wi-Fi. *The `default_8MB` partition scheme already has two app slots.*
- [ ] **Choose sounds** for alarm, timer and Pomodoro. *The alarm beep is hard-coded in `desk.cpp`.*
- [ ] **Click sounds** on actions, with an off switch. *There is a `beep()` helper and a Sound setting.*
- [ ] **Snooze** for the alarm.
- [ ] **Torch**, with an SOS mode (screen at full brightness).
- [ ] **Level and inclinometer**, using the built-in BMI270.
- [ ] **More languages.** *Now EN, NL, PL through `TR(nl,en,pl)`: every new language means editing every call. Move the strings to one table per language first. The web settings page (`TX`) and `tools/preview.py` (`LANGS`) need it too.*
- [ ] **Metronome and tuner.** *Speaker and microphone are already in use.*
- [ ] **Organise the main menu**, for example into groups. *18 entries in one flat list today.*
- [ ] **Planes overhead** from [adsb.lol](https://api.adsb.lol/docs), around the saved location, over Wi-Fi.
- [ ] **Option to remove steps.** *The Steps app can already be hidden. Full removal also touches watch face pieces and tracker detection, which counts steps to tell if a tag follows you.*
- [ ] **Projector remote.** *IR sending and learning already exist.*
- [x] **More than one Wi-Fi network.** *Up to 5; tries every saved network in range, hotspots last.*
- [x] **See and forget saved Wi-Fi networks**, on StickDesk and in the browser.
- [ ] **First-use wizard on the stick:** guided steps (language, button set, rotation, then Wi-Fi) and a short button tutorial. *Today first start only shows the QR code for Wi-Fi.*
- [x] **Confirmation on the web when the stick has joined Wi-Fi.** *Still to test on the device with an iPhone and an Android phone, also with their hotspots.*
- [ ] **Skip Wi-Fi without internet** for time and weather: try the next saved network, and put the dead one at the back of the line for a day. *Not for Chromecast or the settings page. In Weather keep the X, no extra messages. After pairing: "Connected, no internet".*
- [ ] **"Use my location" button** next to the location fields on the web settings page, filled from the phone's GPS. *Browsers only share location with HTTPS pages, and the stick serves plain HTTP. Likely way round: a small HTTPS page on GitHub Pages reads the location and sends it back to the stick's page. Needs internet.*
- [ ] **Instructions for agents on adding watch faces and apps** (for example `AGENTS.md`). *Cover: where to register them (`ui.h` counts and enums, `APPS[]` in `desk.cpp`), upright and sideways layouts, all languages, the web settings page, previews (`tools/preview.py`), and migrating saved settings: `cfg.hide` is one bit per menu position, so inserting an app shifts them.*
