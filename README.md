<picture>
  <source media="(max-width: 600px)" srcset="docs/img/banner-phone.png">
  <img src="docs/img/banner.png" alt="StickDesk: a desk gadget for the M5Stack StickS3">
</picture>

# StickDesk

Open-source firmware that turns the **M5Stack StickS3** into a small desk gadget: a clock, a weather station, a Pomodoro timer and a TV remote on one 1.14 inch screen. It works upright or on its side, and its magnetic back sticks to anything steel.

**[Install it from your browser](https://ptyskju.github.io/StickDesk/)** · [Changelog](CHANGELOG.md) · [Nederlandse uitleg](README.nl.md) · [Instrukcja po polsku](README.pl.md)

![The eleven clock faces, upright](docs/img/faces-upright.png)

- **Eleven clock faces** in nine colour themes. [You choose what each one shows](#settings-in-your-browser).
- **Eighteen apps:** weather with a dog that dresses for it, Pomodoro, timers, voice memos, steps and more.
- **Three TV remotes:** Google TV over Bluetooth, Chromecast over Wi-Fi, and infrared.
- **Defensive Wi-Fi and Bluetooth tools:** they warn about deauth floods and about trackers that travel with you. They only listen and scan.
- **Settings in your browser,** with previews. No account and no phone app needed.
- **In English, Dutch and Polish.**

**Where it comes from:** StickDesk started as a fork of [StickWatch by Badwordz](https://github.com/Badwordz/StickWatch), which came first and is where much of this code comes from. StickWatch turns the same StickS3 into a smartwatch. If you want to wear it, go there.

## What it does

| | |
|---|---|
| **Clock faces** | Rev counter, Block, Analog, Nixie, Horizon (follows the real sunrise and sunset), Digital, Rings, Sunset, Words, and two in the style of the LCARS panels from Star Trek: Twin console and Systems |
| **Your own pieces** | On every face except Nixie, choose what it shows: steps, temperature, wind, week number, the next alarm and more. See [Settings in your browser](#settings-in-your-browser) |
| **Themes and digits** | Nine colour themes, with Neon as the default, and eight digit styles. Red at night switches to a dim red theme from 11 pm to 7 am |
| **Moving backgrounds** | Stars, Waves, Snow, Code rain and Aurora on four of the faces. Sunset and Horizon move by themselves |
| **Wi-Fi scan** | Nearby networks and how well each is secured, including protection against fake deauth frames (PMF) |
| **Wi-Fi guard** | Listens for deauth floods and warns you |
| **Channels** | Live airtime per 2.4 GHz channel and the quietest choice |
| **BT scan** | Nearby Bluetooth LE devices |
| **Trackers** | Warns when the same Find My, SmartTag, Tile or Google tag keeps moving with you, and helps you find it |
| **Google TV** | Full remote over Bluetooth, for Google TV and Android TV |
| **Chromecast** | Play, pause, skip and stop whatever is being cast, over Wi-Fi. See [Chromecast](#chromecast) |
| **Infrared** | TV remote with codes for Samsung, LG, Sony, Philips, Panasonic, Toshiba and Hisense, and it learns other codes |
| **Sound, Memo** | Sound level meter (an estimate) and voice memos up to 5 minutes |
| **Weather** | The weather now and in the next hours, plus high and low, feels-like, wind and rain, over Wi-Fi. See [Weather](#weather) |
| **Pomodoro** | Work and break timer with three presets of your own |
| **Counter** | Counts every press, or reps in sets with three presets of your own. See [Counter](#counter) |
| **Dice** | One die, two dice, a coin flip or a random number from 1 to 100 |
| **Steps** | Step counter with a daily goal, also while StickDesk sleeps |
| **Stopwatch, Timer, Alarm** | Laps, timers from 1 to 90 minutes, and an alarm for the days you choose |
| **Battery** | The charge, and an estimate of what the screen, radio and sleep use |
| **Upright or sideways** | Every face and app has its own layout for both. See [Upright on your desk](#upright-on-your-desk) |
| **Raise to wake** | Three levels, and off at night if you like |
| **Shortcut** | Hold KEY2 on the clock to open an app of your choice |

![Moving backgrounds, sideways](docs/img/motion.gif)

![Nine colour themes](docs/img/themes.png)

![Eight digit styles](docs/img/digits.png)

The Wi-Fi and Bluetooth tools only listen and scan. They don't attack, jam or disconnect anything.

## Upright on your desk

![Six apps, upright](docs/img/upright.png)

A new install starts upright, at 90°. An update keeps the position you had. For another position, change **Settings, Rotate screen** on StickDesk or in your browser. Every clock face, the menu and every app have their own layout for upright and sideways. The buttons do the same either way:

**Auto rotate** turns the picture along when you turn StickDesk. A new install has it on, an update keeps your choice; change it under **Settings, Auto rotate** or in your browser. **Rotate screen** can't be changed then and shows the current position. The picture turns after a quarter of a second in the new position. It stays as it is while StickDesk moves, lies (almost) flat or leans back more than 60°.

| Rotate screen | KEY1 | KEY2 | Power |
|---|---|---|---|
| **0°** sideways | right of the screen | top | bottom |
| **90°** upright | below the screen | right | left |
| **180°** sideways | left of the screen | bottom | top |
| **270°** upright | above the screen | left | right |

- On USB power the clock stays on, and dims after a minute without a button press. On battery the screen turns off as usual.

## Install

Open **https://ptyskju.github.io/StickDesk/** in Chrome on Android, or in Chrome or Edge on a computer, and press Install. Updating this way keeps your settings if you leave "erase device" unticked.

This replaces the firmware on your StickS3. You can always put the factory firmware back from M5Stack's website, [burner.m5stack.com](https://burner.m5stack.com/).

If the StickS3 isn't found:

- **With the button set `default` or `launcher`:** wake StickDesk with KEY1, or turn it on with the power button, while it is on the USB cable. It stays awake on USB. Try again.
- **With the button set `classic`, or other firmware:** hold the power button on the side for about 2 seconds until the green LED blinks. That works while StickDesk is off or asleep. It is then in download mode.

`default` and `launcher` lock download mode on the power button. According to M5Stack, the power chip keeps that lock until it has no power at all, so also after you switch to `classic` or install other firmware. If the firmware ever fails to start and USB doesn't find StickDesk, unplug it, let the battery run completely empty, and then hold the power button as above.

If the screen stays black after installing, press the power button once. What the power button does while StickDesk is awake depends on the button set, see [Power button](#power-button).

### Download the .bin file
**Download .bin** on the install page saves the same checked firmware as a file, for example to [install it with Launcher](#install-with-launcher). It holds only the app, without the bootloader. With a flash tool, write it to address `0x10000` of a StickS3 that already has StickDesk.

### Install with Launcher
[Launcher](https://github.com/bmorcelli/Launcher) by bmorcelli keeps several firmwares on one StickS3 and lets you choose at startup. Installing and updating StickDesk this way works on a real StickS3. Voice memos have not been tried with it yet.

1. Put Launcher on the StickS3 with its [flasher page](https://bmorcelli.github.io/Launcher/). This erases StickDesk and its settings.
2. In Launcher, open **CFG** and untick **DeepSleep starts Launcher**. Otherwise Launcher appears every time StickDesk wakes up, and running timers are lost.
3. Open **WUI** (the WebUI) and choose **my Network** or **AP mode**. Go to the address on the screen and log in; unless you changed it, that is `admin` with password `launcher`. Under **Partitions**, press **+ SPIFFS**, enter the label `spiffs` and the size `1536`, and press **Apply Changes**. Voice memos are saved there.
4. After the restart, open the WebUI again and choose **OTA**. Pick the file you saved with **Download .bin** on the [install page](https://ptyskju.github.io/StickDesk/). Press **Start Update** once and wait.

**Every time you turn it on,** Launcher shows for about 5 seconds, and then StickDesk starts. Hold KEY1 during those seconds to open Launcher.

**To update,** delete the old StickDesk under **Partitions** in the WebUI, keep `spiffs`, and press **Apply Changes**. Then do step 4 with the new file. The flash has no room for two copies: without deleting, Launcher asks what to replace ("Need 2624Kb") and can freeze there.

**To go back** to StickDesk alone, use the normal install page. It overwrites Launcher, so don't use it for updates if you want to keep Launcher.

If Launcher freezes and the power button does nothing, connect StickDesk to a computer, open the install page, press **Install on StickS3** and choose **Logs & Console**, **Reset Device**.

### Install the page as an app
The install page can be added to your home screen (Chrome: menu, **Add to home screen** or **Install app**; iPhone: Share, **Add to Home Screen**). It saves the firmware, checked against its SHA-256, so you can install without internet. iPhone and iPad can't install firmware, because their browsers can't reach USB.

## First start

1. StickDesk shows a QR code. Scan it with your phone to join StickDesk's own Wi-Fi.
2. Pick your network on the page that opens and enter the password. The page can lose its connection while StickDesk joins; look at StickDesk for the result.
3. StickDesk sets the time. It takes the time zone, 12 or 24 hour clock, language and a rough location from your phone. Its screen shows the network, the IP address and a QR code that opens the settings page. The code stays for 30 seconds; press any button to close it sooner.

No Wi-Fi around, only your phone? See [Phone hotspot](#phone-hotspot).

## Settings in your browser

![The settings page: colour themes, clock faces and apps, each with a preview](docs/img/settings-page.webp)

On StickDesk, open **Settings, Pair Wi-Fi** and scan the QR code. Already paired? Then it also works [over your own Wi-Fi](#over-your-own-wi-fi). In the page that opens, tap **Settings** at the top (or go to `http://192.0.2.1/settings`).

- Everything from the Settings menu is there, plus the clock face, alarm time and days, step goal and your location for sunrise, sunset and the weather, and the presets of Pomodoro and Counter. Changes are saved and applied right away.
- **Look:** the page and all previews take the colours of the theme you choose.
- **Clock faces:** tap a face to put it on StickDesk. StickDesk skips faces that are off when you go to the next one. Turn a face on or off in its edit screen, behind the pen, or several at once under **Turn faces on or off**. At least one stays on.
- **Pieces:** every face except Nixie has 2 to 5 numbered spots for things like steps, battery, temperature, wind, date or alarm. Tap the pen next to a face to open its edit screen, also for a face that isn't on StickDesk right now. The picture there comes from StickDesk itself and shows the numbers; choose a piece for each from the lists below it. The pieces are grouped by where they come from: time and date, weather and sun, apps, and battery. Dials, rings and bars take only pieces with a scale. The same choice applies upright, in its own places; Systems has one extra spot there in place of the date bar. The weather pieces need [your location](#weather).
- **Apps:** turn off functions you don't use. They disappear from the menu on StickDesk. Settings itself always stays. Settings that belong to an app are right below it: the TV brand, step goal, the presets of Pomodoro and Counter, and the background check for trackers, which keeps running when you turn off the Trackers app.
- **Location**, at the bottom of the page: type a town and press **Search**, then pick it from the list. Or enter latitude and longitude, for example `52.1, 5.3`. The search needs internet, so open the page over your own Wi-Fi for that. Your browser looks the name up at [Open-Meteo](https://open-meteo.com/), not StickDesk. StickDesk shows the choice under **Settings, Location**; letters it doesn't have are simplified (Århus becomes Arhus), and for other scripts it shows the coordinates.
- **Previews** are loaded from this project's GitHub Pages by your phone or computer, not by StickDesk. Without internet, as is common on StickDesk's own Wi-Fi, you see simple placeholders in the theme's colours and everything else works the same. With the screen turned upright, the previews and the picture of the buttons are upright too.
- The page works while StickDesk shows the pairing screen. It closes 5 minutes after your last change.

### Wi-Fi networks

StickDesk remembers up to 5 networks. You see them under **Settings, Saved Wi-Fi** on StickDesk and on the **Wi-Fi** tab of the page in your browser, and Wi-Fi scan marks them as *saved*. You can forget a network in both places. When all 5 slots are full, the page asks which network to replace.

- StickDesk connects to the last access point it used. If that is gone, it tries every saved network it can find, the strongest first, and hotspots last. If Wi-Fi drops while the settings page is on, it looks for another saved network and shows the new address.
- **No internet behind it?** For time and weather, StickDesk then tries the next saved network, and leaves the dead one until last for a day. For the settings page and Chromecast it doesn't matter. Right after pairing, the screen says *no internet* if the time server doesn't answer; the network is still saved. StickDesk can't sign in to Wi-Fi with a login page, as in a hotel.
- Over your own Wi-Fi you can add a network too, for example your phone's hotspot or the Wi-Fi at work. It is saved without being tested, because testing would break the connection you are using.
- When StickDesk stops listening, the page says so and hides its fields.

### Phone hotspot

With one phone, it can't be on StickDesk's Wi-Fi and share its own hotspot at the same time. So:

1. Leave the hotspot off. Open **Settings, Pair Wi-Fi** on StickDesk and scan the QR code.
2. Enter the name and password of your hotspot, tick **This is a phone's hotspot** and tap **Connect**.
3. When StickDesk asks for it, turn on the hotspot and keep that screen open. StickDesk searches for 3 minutes. If it doesn't work, turn the hotspot off and join StickDesk's Wi-Fi again: the page says what went wrong.

The hotspot has to use 2.4 GHz. On iPhone 12 and newer, turn on **Maximize Compatibility** under Personal Hotspot.

### Over your own Wi-Fi

Some things are easier with a keyboard: **Location**, **Shortcut**, **Alarm time** and **Add Wi-Fi** (under **Saved Wi-Fi**). They have an arrow on StickDesk. Open one with KEY1 (`launcher`: hold KEY1) and StickDesk connects to your Wi-Fi and shows a QR code. Scan it with a phone on the same network, and the page opens at that setting. StickDesk shows the new value as soon as it is saved. **Settings, Web** does the same for the whole page. The IP address is next to the code, for typing it into any other browser.

- **Changed your mind?** Press KEY2, also while it is still connecting. You are back at the same setting, nothing has changed and Wi-Fi is off.
- **Done:** press KEY1 and the page turns off. Or press KEY2 to go on to the next setting: the page stays on, so the next code is there right away. You can also go back to the clock and watch changes appear live.
- **Phone on another network, or none that StickDesk knows?** Press KEY1 for pairing. Afterwards StickDesk goes on where you were.

- It turns itself off 5 minutes after you last opened the page or changed something (right after pairing: after 30 seconds if you don't open it), and when you open a function that needs the radio, such as Wi-Fi scan. StickDesk stays awake while it is on, which costs battery.
- There is no password: while it is on, anyone on your Wi-Fi can change StickDesk's settings, see the names of your saved networks, and add or forget networks. Saved passwords are never shown. A password you add this way travels over your Wi-Fi without extra encryption.

## Buttons

KEY1 is the big front button. Hold the StickS3 upright with KEY1 below the screen: KEY2 is then on the right side and the power button on the left.

There are three button sets: `default`, `launcher` and `classic`. A new StickDesk starts with `default`; updating keeps the set you have. Choose one on StickDesk under **Settings, Buttons**, or on the [settings page](#settings-in-your-browser) under **Buttons**, where a picture shows what each button does. In `classic`, **hold KEY2** goes to the clock from any other screen. In `launcher` it goes back one screen; in `default`, **hold KEY1** does that.

**Shortcut:** **hold KEY2 on the clock** to open an app of your choice, in every button set. Choose it on the [settings page](#settings-in-your-browser), under **Buttons**; **Settings, Shortcut** on StickDesk shows a QR code that opens it there. An app you turned off in the menu can still be the shortcut. In `classic` it takes the place of the next digit style, which you can also choose in Settings.

**Dots** show that you can step through something: every press moves the active dot one place. Up to five items have a dot each. With more, the active dot comes back to the middle and the row moves along, so you can keep going round. You see them in the menu, Settings, Weather, Learn and lists. In `default` and `launcher` also in the Wi-Fi details, where you can step through the networks.

**The buttons explain themselves**, in every set:
- **Labels** next to the buttons show what each one does, in the colours of your theme. They stay for 12 seconds, or until you press something. In `classic` and `launcher` you see what a press does first, then what holding does.
- **A dot in a ring** means holding. The ring closes while you hold, and the action happens when it is closed. No ring means that holding that button does nothing special on that screen.
- **Press KEY1 and KEY2 together** for a picture of StickDesk, turned the way you hold it, with everything the buttons do right there. Try the buttons in it: they light up and do nothing. Press both again to close it, or hold KEY1 (`launcher`: hold KEY2, `classic`: either one).
- **Button tips** in Settings (or on the settings page) turns the labels off. Turn them on again to see each one from the start. Each button set remembers what you know, also after an update. **Key sounds** turns the short ticks off.

Holding takes half a second in `classic` and `launcher`, and a second to reset Counter. Let go earlier and it counts as a press.

**Before the screen turns off** on battery, it dims for a second and a half. A button press at that moment only keeps StickDesk awake.

**In Settings** every setting shows its options, and a press moves the coloured button to the next one. The name of the next setting is at the bottom. After the last one the first comes back.

![Settings: options as buttons, and Location with its QR code](docs/img/settings.png)

### default

**KEY1 goes in, hold it to come out. KEY2 goes to the next one.** That is the same on every screen.

- **Press KEY1:** what the screen is for: open, change, send, start or stop.
- **Press KEY2:** the next clock face, menu item, setting or option. For a few apps an extra: Lap, Play, −1.
- **Hold KEY1** for 0.8 seconds: back one screen.
- **Hold KEY2** for 1.2 seconds: back to zero in Timer, Stopwatch, Pomodoro and Counter. In Trackers it ignores the tag, and in Google TV it pairs again if connecting takes too long.
- **Power button:** turns the screen off, or on again. Hold it for 3 seconds to turn StickDesk off.

**Labels:** wait 3 seconds after a press and they come back, once per visit, but never over a running timer, stopwatch, Pomodoro or recording. Each label goes away for good once you have used that button twice on that screen, or have seen the label for 8 seconds. **Hold: Back** stays until you have gone back twice, and until then the menu shows all its labels every time. Let go before the ring is closed and nothing happens. If something isn't possible, a grey label says why.

A press counts when you let go. If the button also does something when you hold it, holding for longer than 0.4 seconds is no longer a press. Hold KEY2 where that does nothing, and StickDesk points you to KEY1 for going back.

Key sounds stay quiet with **Sound** off, and in Sound level, Memo and Learn, where they would get in the way.

| Where | KEY1 | KEY2 | Hold KEY2 |
|---|---|---|---|
| Clock | menu | next clock face | your shortcut, if you chose one |
| Menu | open | next | |
| Settings | change | next | |
| Wi-Fi scan | details | next network, also in the details | |
| Saved Wi-Fi | add, or forget (asks first) | next | |
| QR code for your phone | help, done | stop, next | |
| BT scan | scan again | next device | |
| Infrared, Google TV, Chromecast | send, choose device | next button or device | Google TV not connecting: pair again |
| Learn | | next button | |
| Memo | record / stop | play | |
| Weather | update now | next: high and low, feels-like, wind, rain | |
| Stopwatch | start / stop | lap | back to zero, when stopped |
| Timer | start / pause | other time, when stopped | back to the full time, when stopped |
| Pomodoro | start / stop | next preset, when stopped | start over, when stopped |
| Counter | +1 | take one back; at zero: next option | back to zero |
| Dice | roll | one die, two dice, coin, 1 to 100 | |
| Trackers | scan, or find the tag | | ignore this tag |
| Wi-Fi guard, Channels | start again | | |

The colour theme and digit style are in Settings.

### classic

The same buttons as StickWatch 1.1.0, including the power button. **Hold KEY2** on any screen to go to the clock, also from the menu.

| Where | KEY1 | Hold KEY1 | KEY2 |
|---|---|---|---|
| Clock | menu | next colour theme | next clock face (hold: next digit style, or your shortcut) |
| Menu | open | open | next |
| Lists | next row | details (Wi-Fi), add or forget (Saved Wi-Fi) | back |
| Infrared | send | back | next button |
| Google TV | send | back (not connected: pair again) | next button |
| Chromecast | send, choose device | back | next button, next device |
| Learn | next button | next button | back |
| Memo | record / stop | play | back |
| Weather | update now | next: high and low, feels-like, wind, rain | back |
| Stopwatch | start / stop | lap / reset | back |
| Timer | start / pause | other time | back |
| Pomodoro | start / stop | next preset | back |
| Counter | +1 | back to zero; at zero: next option | back |
| Dice | roll | one die, two dice, coin, 1 to 100 | back |
| Trackers | scan | ignore this tag | back |
| Settings | change | back | next |

### launcher

The same buttons as [Launcher](https://github.com/bmorcelli/Launcher) by bmorcelli on the StickS3.

- **Press KEY1:** next. **Press KEY2:** previous.
- **Hold KEY1:** select, switch, start or stop. On the clock it opens the menu.
- **Hold KEY2:** back one screen.
- **Nothing to step through?** Then pressing KEY1 does the same as holding it, and KEY2 is for extras.

| Where | KEY1 / KEY2 | Hold KEY1 |
|---|---|---|
| Clock | next / previous clock face | menu |
| Menu | next / previous | open |
| Settings | next / previous | change |
| Wi-Fi scan | next / previous network, also in the details | details |
| Saved Wi-Fi | next / previous | add, or forget (asks first) |
| BT scan | next / previous device | scan again |
| Infrared, Google TV | next / previous button | send (Google TV not connecting for 8 seconds: pair again) |
| Chromecast | next / previous button or device | send, choose device |
| Learn | next / previous button | |
| Weather | next / previous: high and low, feels-like, wind, rain | update now |
| Timer | other time, while it is not running | start / pause |
| Pomodoro | other preset, while it is not running | start / stop |
| Counter | +1 / take one back | back to zero; at zero: next option |
| Dice | one die, two dice, coin, 1 to 100 | roll |
| Memo | record or stop / play | record / stop |
| Stopwatch | start or stop / lap or reset | start / stop |
| Trackers | scan / ignore this tag | scan |
| Wi-Fi guard, Channels | start again / nothing | start again |

The colour theme and digit style are in Settings.

This set replaces `desk`, where the power button went back one screen. If you used `desk`, you have `launcher` after updating.

### Power button

While StickDesk is awake:

| Button set | Press | Double press | Hold |
|---|---|---|---|
| `classic` | restarts StickDesk | off | 2 seconds: download mode |
| `default` | screen off (stops the alarm) | | 3 seconds: off |
| `launcher` | nothing (stops the alarm) | | 3 seconds, then release: off |

In `default` and `launcher`, what it can do depends on the firmware of the StickS3's own power chip. The bottom line of the [settings page](#settings-in-your-browser) shows it as `PM1 hardware.firmware`. The table above is for firmware 6 and newer (December 2025). Older chips can't report a held button: there, a **double press** turns StickDesk off, and holding does nothing.

In `default`, a press puts StickDesk to sleep on battery, and another press wakes it. On USB power, or while it has to stay awake for the settings page, Wi-Fi guard or a Chromecast, only the screen turns off.

While StickDesk is asleep or off:

| StickDesk is | Press | Hold, `classic` | Hold, `default` and `launcher` |
|---|---|---|---|
| Asleep (screen off) | `default`: wakes StickDesk. `classic` and `launcher`: restarts StickDesk, a running Pomodoro and Counter continue | 2 seconds: download mode | nothing |
| Off | on | 2 seconds: download mode | nothing |

In `default` and `launcher`, holding never starts download mode; the web flasher does that over USB by itself, see [Install](#install). In `classic` and `launcher`, wake StickDesk with KEY1 or KEY2: that is faster than a restart.

## Chromecast

![The Chromecast screen](docs/img/chromecast.png)

Controls whatever is being cast, over Wi-Fi, whichever phone or app started it: play/pause, back 10 seconds, forward 30 seconds and stop casting. The last button chooses another device.

- The Chromecast must be on one of StickDesk's [saved Wi-Fi networks](#wi-fi-networks). It doesn't have to be the strongest: StickDesk remembers which network the Chromecast was on and goes there first. If it isn't there, StickDesk searches the other saved networks in range, the strongest first and hotspots last.
- With more than one saved network, the device list can end with **Other Wi-Fi**, which searches the next network.
- With one device it connects by itself. With more, you choose one and StickDesk goes straight to it next time.
- A grey button can't be used now: nothing is playing, or the app doesn't allow it. Skipping doesn't work on most live streams.
- **Stop casting** closes the app on the Chromecast.
- The first connection takes a few seconds. After that StickDesk remembers your router and the Chromecast, and skips searching for them.
- After 45 seconds without a button press the screen turns off, but the connection stays for 10 minutes after your last press, also when you go back to the clock. Press a button to continue. This costs extra battery. Screens that need the radio, such as Wi-Fi scan, end the connection.
- For an hour after you last used a connected Chromecast, StickDesk already connects when you wake it. An attempt that didn't connect doesn't start that hour, and if connecting in advance fails, it stops trying until you use Chromecast again.
- While StickDesk is connected, the menu shows a small Chromecast icon at the top left, in place of the battery.
- Below 15% battery StickDesk neither stays connected nor connects in advance.
- Tested on a real Chromecast.
- For the home button, arrows and volume on a Google TV, use **Google TV** in the menu, which works over Bluetooth. The two take turns: opening Google TV ends the Chromecast connection.

## Weather

![The Weather app: sun, rain and snow, and the dog updating the weather](docs/img/weather.gif)

![Weather screens at different temperatures, sideways and upright](docs/img/weather-screens.png)

- **Set your location first:** press KEY1 in Weather and scan the QR code, or do it on the [settings page](#settings-in-your-browser), under **System**: search for your town or enter coordinates. The rough location StickDesk takes from your phone's time zone isn't used for the weather.
- The background colour follows the temperature, in eight steps from below −10 °C to 30 °C and above. Every theme has its own colours; Mono stays black.
- The dog wears a grey sweater at 5 °C and below, and a red jacket below 0 °C.
- **More screens:** **hold KEY1** (`launcher`: press **KEY1** or **KEY2**, `default`: press **KEY2**) for today's high and low, what it feels like, the wind, the chance of rain or snow, and back to the temperature. Each shows big numbers, a piece of advice and one more fact. The dots in the bar show where you are.

  ![High and low, feels like, wind and rain, sideways and upright](docs/img/weather-more.png)

- The colour of those screens tells you how bad it is: for wind from green to red, for rain from dry to very likely. Feels-like uses the temperature colours. The chance of rain is for the current hour; "dry again" means at least two dry hours in a row.
- At the bottom of the main screen are the next hours, each in its own colour.
- StickDesk updates the weather every 30 minutes, also while it sleeps. On the settings page, under **Apps**, you can choose every 15 minutes, every hour, every 3 hours, or only when you open the app. More often costs more battery.
- With **Night mode** on, it doesn't update from 11 pm to 7 am. **KEY1** in the app (`launcher`: **hold KEY1**) always updates right away: the weather stays on screen and the dog shows dots while busy, then a tick or a cross. On the other weather screens they appear at the bottom.
- Without Wi-Fi it carries on with the last forecast, for up to a day. A time next to the condition, such as "Rain · 14:05", means it hasn't been updated since then. If your Wi-Fi can't be found, StickDesk tries less and less often, down to every 2 hours, until you open the app.
- Turn the app off in the menu and the updates stop too, unless it is your shortcut.
- Choose °C or °F under **Settings, Temperature**, and km/h, m/s or mph under **Settings, Wind speed**. The weather also moves on battery when **Motion** is limited to the charger. It stops below 20% battery, or with Motion off.
- The weather comes from [Open-Meteo](https://open-meteo.com/) (CC BY 4.0). StickDesk sends it your location, rounded to about 1 km, and nothing else about you. Like any website, it also sees your IP address.

## Pomodoro

![The Pomodoro timer](docs/img/pomodoro-timeline.png)

- **KEY1** (`launcher`: **hold KEY1**) starts and stops. After a stop it continues where it was.
- **Hold KEY1** (`launcher`: press **KEY1** or **KEY2** while it is stopped, `default`: press **KEY2** while it is stopped) for the next preset: 25/5, 50/10 or 90/15 minutes of work and break. This also resets the timer.
- **KEY2** (`default`: **hold KEY1**, `launcher`: **hold KEY2**) goes back to the menu.
- The break starts by itself when the work time is up. After the break StickDesk waits until you start it again. The ring around the time fills clockwise from the top: first the work, then the break in its own colour.
- Change the three presets on the [settings page](#settings-in-your-browser), under **Apps**, Pomodoro: 1 to 99 minutes each.
- StickDesk sleeps in between to save battery, wakes up to warn you, and shows the Pomodoro again when you wake it. On the charger the screen stays on.

## Counter

![Counter: 7 of 10 reps in set 1 of 3](docs/img/counter.png)

- **KEY1** adds one, in every button set.
- **Hold KEY1** for a second (`default`: **hold KEY2** for 1.2 seconds) to go back to zero. At zero, hold it (`default`: press **KEY2**) for the next option: the plain counter (**+1**) or one of three presets, such as **10×3**: 10 reps in 3 sets.
- With a preset, StickDesk beeps once when a set is full and shows which set is next. Just press KEY1 for the first rep. After the last set it beeps three times; the next press starts again at 1. With **Sound** off it stays quiet.
- The ring has a part for every set. With the plain counter it has ten parts. Every next ten fills it again in another shade of the same colour; there are three shades, in turn.
- **KEY2** goes back to the menu. In `default` and `launcher`, **KEY2** takes back a press, in `launcher` also after going back to zero. To go back, **hold KEY1** in `default` and **hold KEY2** in `launcher`.
- Change the presets on the [settings page](#settings-in-your-browser), under **Apps**, Counter: 1 to 99 reps and 1 to 10 sets. If you do that halfway, you finish with the old numbers first.
- The screen stays on for 2 minutes after a press. When StickDesk wakes up, it shows Counter again with the same count, also after an alarm. Pressing KEY1 to wake it counts too. The count also survives a restart and turning off.

## Dice

![Dice, with two dice rolled](docs/img/dice.png)

- **KEY1** (`launcher`: **hold KEY1**) rolls. A result is bright; while it rolls, and before your first roll, it is dimmed.
- **Hold KEY1** (`launcher`: press **KEY1** or **KEY2**, `default`: press **KEY2**) for the next option: one die, two dice, a coin (H for heads, T for tails) or a number from 1 to 100.
- StickDesk remembers the option and the last result until it restarts or turns off.

## Good to know

- **Tested on** one StickS3, with a Samsung UE47ES7200 (infrared, up to about 3 m), an LG TV (infrared), a Google TV and a Chromecast. The other TV brands use known codes but have not been tried.
- **Raise to wake** turns the screen on when you lift and turn StickDesk. It comes from the smartwatch days and has not been tried upright. It has three levels: normal, sensitive and extra (the default). It is off at night while Night mode is on, like tracker scans and weather updates. Choose a lower level if it wakes too often.
- **Steps** are counted from about 8 steps in a row, also while StickDesk sleeps.
- **Infrared:** point the side with the IR LED at the TV. Changing the TV brand in Settings sends that brand's power code right away, so you can see whether it matches.
- **Tracker warnings** can miss a tag or be wrong. Don't rely on them alone for your safety.
- **Themes** colour nine of the eleven faces, the menu and all apps. Nixie and Horizon keep their own colours. The digit style applies to Rev counter, Block, Horizon, Digital, Rings, Sunset, Twin console and Systems.
- **Red at night** can be turned off in Settings. Pick another theme during the night and it stays off until the next night.
- **Motion** only runs while the screen is on and costs some extra battery. In Settings you can turn it off or limit it to the charger. It stops by itself below 20%. The charger limit does not apply to the Weather app; the 20% rule does. The short movements between screens and the fading light always run, unless you turn Motion off: then everything switches at once, and you don't see the line for holding a button or the dimmed screen before sleep.
- **Your phone:** StickDesk doesn't show notifications and can't control your phone's music. You only need a phone or computer for the setup.
- **Battery life** is still being measured. The number on the Battery screen is an estimate.
- StickDesk only sees **2.4 GHz** Wi-Fi.
- Your Wi-Fi password is stored on StickDesk, unencrypted. Use Erase in the web flasher before you give StickDesk away.

## Builds and releases

The [Firmware workflow](https://github.com/ptyskju/StickDesk/actions/workflows/firmware.yml) compiles the sketch and publishes the install page above. It runs on every push to `main`, which includes merged pull requests. To run it by hand, open the workflow and press **Run workflow**. A run from another branch only builds; it doesn't publish.

One-time setup:

1. **Actions** tab: enable workflows. GitHub turns them off on forks.
2. **Settings, Pages, Build and deployment, Source**: choose **GitHub Actions**.

### The offline copy
`tools/site.py` runs when the site is published. It writes `version.json` (version, and name, size and SHA-256 of every firmware file) and gives `docs/sw.js`, the service worker, its list of files. The test page is never saved.

**If a release breaks the page:**

- **For yourself:** open https://ptyskju.github.io/StickDesk/?nosw. If that doesn't help, clear the data of `ptyskju.github.io` in your browser's site settings.
- **For everyone:** copy `tools/sw-off.js` over `docs/sw.js` and merge that into `main`. Browsers pick it up the next time the page is opened, within about 10 minutes, and remove the worker and its copy of the page. The saved firmware stays. To switch it on again, restore `docs/sw.js`.

To test: `node --test tests/pwa.test.js` (needs Playwright and Chromium).

### Test a branch on your StickDesk
The [test page](https://ptyskju.github.io/StickDesk/test/) installs unfinished firmware from Chrome or Edge, without touching `main` or the normal install page:

- **A branch:** open the workflow, press **Run workflow**, leave **Use workflow from** on `main` and type the branch name. When the run is done, reload the test page and press **Install this build**. There is one test build at a time. It stays until the next one, for as long as GitHub keeps the download (90 days by default).
- **A file:** choose a `stickdesk.bin` or a full image from your computer. It goes to StickDesk over USB and isn't uploaded.

### Flash by hand
Each run also has a `stickdesk-firmware` download with the .bin files: `stickdesk.bin` and the three files a stick with other firmware also needs. To flash them yourself (`pip install esptool`), with the stick already running StickDesk and keeping its settings:

```
esptool.py --chip esp32s3 write_flash 0x10000 stickdesk.bin
```

On a stick with other firmware:

```
esptool.py --chip esp32s3 write_flash 0x0 bootloader.bin 0x8000 partitions.bin 0xe000 boot_app0.bin 0x10000 stickdesk.bin
```

## Build it yourself

Arduino IDE, board **ESP32S3 Dev Module** with esp32 core 3.0.2:

- USB CDC On Boot: Enabled, USB Mode: Hardware CDC and JTAG
- Flash Size: 8MB, Partition Scheme: 8M with spiffs, PSRAM: OPI PSRAM
- Libraries: M5Unified 0.3.1, M5GFX 0.3.1, NimBLE-Arduino 2.6.0

Or with arduino-cli:

```
arduino-cli compile -b esp32:esp32:esp32s3:CDCOnBoot=cdc,USBMode=hwcdc,FlashSize=8M,PartitionScheme=default_8MB,PSRAM=opi StickDesk
```

This gives you both TV remotes in one firmware. To leave one out, add `--build-property "compiler.cpp.extra_flags=-MMD -c -DSW_CAST=0"` (only Google TV) or the same with `-DSW_GTV=0` (only Chromecast).

The web pages are in `web/`. After changing one, run `python3 tools/pack.py`, which compresses them into `StickDesk/pages.h`. Fonts and Nixie digits are stored compressed too, and unpacked into PSRAM when first drawn. The workflow also leaves out the Bluetooth role StickDesk doesn't use, see [firmware.yml](.github/workflows/firmware.yml).

To see what that costs, open a serial monitor and send `k`: `wek` is how long the last wake took, `letters` the part of it spent unpacking.

The comments in the source are in Dutch. Texts on screen look like `TR("Nederlands","English","Polski")` and live mostly in `ui.cpp`; those of the web pages are in `web/`. Letters a language needs that the fonts lack are added with `python3 tools/glyphs.py`.

The previews on the settings page are in `docs/previews/`, drawn by StickDesk's own code. After changing how a face or app looks, run `python3 tools/preview.py`. It needs g++, zlib, Pillow and the M5GFX library. They are only online after a push to `main`.

## License

MIT, see [LICENSE](LICENSE). The original StickWatch is by Badwordz. Fonts and libraries have their own licenses, see [THIRD_PARTY.md](THIRD_PARTY.md).
