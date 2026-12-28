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
- [ ] **GPS and weather location.** *The StickS3 has no built-in GPS: it needs an external module, or we keep the location from the settings page. Weather already uses that location.*
- [ ] **Planes overhead** from [adsb.lol](https://api.adsb.lol/docs), around the saved location, over Wi-Fi.
- [ ] **Option to remove steps.** *The Steps app can already be hidden. Full removal also touches watch face pieces and tracker detection, which counts steps to tell if a tag follows you.*
- [ ] **AC and projector remotes.** *IR sending and learning exist. AC remotes send long full-state codes, longer than learning may hold now (limit 132 timings).*
- [ ] **More than one Wi-Fi network.** *Already works: up to 5 are saved (`MAX_KNOWN`), pairing again adds one, and it connects to the last used or strongest. Missing: a way to see and forget saved networks.*
