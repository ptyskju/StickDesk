// Gives StickDesk a full restart after installing. On trial on the test page; the install page doesn't use it yet.
//
// ESP Web Tools restarts the chip over USB, which doesn't reset all of it. The chip reads the boot pin (GPIO0) only at a full reset and keeps the
// result (ESP32-S3 manual, 8.1). If it was put in download mode with the power button, it goes straight back there and the screen stays black.
// The power chip lets go of that pin after half a second, so a full reset, by the watchdog, does start the new firmware.
// Registers and values are those of watchdog_reset() in Espressif's esptool, except for the longer delay. Tasmota's web flasher and espflash also
// leave download mode this way, but only after the button; the trial always does it, to try it on sticks that have the button locked too.
const STRAP = 0x60004038, FORCE_DOWNLOAD = 0x6000812C, WDT_CONFIG = 0x60008098, WDT_TICKS = 0x6000809C, WDT_LOCK = 0x600080B0, WDT_KEY = 0x50D83AA1;
const until = async (ok, ms) => { for (const end = performance.now() + ms; !ok() && performance.now() < end;) await new Promise(r => setTimeout(r, 50)); return ok(); };

async function restart(loader, say) {
  const transport = loader.transport, old = transport.device, dialog = [...document.querySelectorAll('ewt-install-dialog')].pop();
  const byHand = !(await loader.readReg(STRAP) & 8);
  let port = old, since = 0, drops = 0, android = false;
  const same = p => JSON.stringify(p.getInfo()) == JSON.stringify(old.getInfo());
  const heard = [
    [navigator.serial, 'disconnect', e => { if (e.target == port) { port = null; drops++; } }],
    [navigator.serial, 'connect', e => { if (!port && same(e.target)) { port = e.target; since = performance.now(); } }],
    [navigator.usb, 'disconnect', () => { port = null; drops++; android = true; }],   // ESP Web Tools uses WebUSB there, and a new port can't be had without asking
  ].filter(h => h[0]);
  heard.forEach(([from, name, f]) => from.addEventListener(name, f));
  try {
    await loader.writeReg(FORCE_DOWNLOAD, 0, 1);
    await loader.writeReg(WDT_LOCK, WDT_KEY);
    await loader.writeReg(WDT_TICKS, 13600);   // 0.1 s, so the chip can still answer the next line
    await loader.writeReg(WDT_CONFIG, 0xD0000102).catch(() => {});   // on, full chip reset
    // From here on the chip is on its own: the installer's own restart would only cut off the new firmware.
    transport.setRTS = loader.after = async () => {};
    const disconnect = transport.disconnect.bind(transport);
    transport.disconnect = () => disconnect().catch(() => {});
    await until(() => drops, 1500);
    if (drops && !android) await until(() => port && performance.now() - since > 800, 8000);   // it may drop a second time while the firmware starts
  } finally { heard.forEach(([from, name, f]) => from.removeEventListener(name, f)); }
  if (port != old && dialog) {   // the installer opens its port again and waits forever if it can't, so it gets the new one, or a dummy
    dialog.port = port || { readable: true, writable: true, open: async () => {}, close: async () => {} };
    dialog.addEventListener('closed', () => dialog.port.close().catch(() => {}), { once: true });
  }
  say(`Download mode was started ${byHand ? 'with the power button' : 'over USB'}. Full restart sent, and USB ${!drops ? 'stayed connected' : port ? 'came back' : "didn't come back"}.`);
}

// ESP Web Tools has no event for "written, not restarted yet", but it does put its loader in window.esploader.
export function watch(say) {
  let loader;
  Object.defineProperty(window, 'esploader', { configurable: true, get: () => loader, set(l) {
    loader = l;
    const write = l.writeFlash.bind(l);
    l.writeFlash = async (...a) => { await write(...a); await restart(l, say).catch(e => say(`The full restart failed (${e.message}), so the normal one was used.`)); };
  } });
}
