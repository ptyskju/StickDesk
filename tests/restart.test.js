// Does StickDesk start after installing? Run: node --test tests/restart.test.js
// The real pages and ESP Web Tools install onto a pretend StickS3 on the serial port. It answers like the download mode of an ESP32-S3 and resets
// as its manual says: over USB (33.3-2) only the digital core, by the watchdog everything, and only the last one reads the boot pin again (8.1).
// How a real stick, its USB connection and the browser behave is what the trial on the test page is for.
const { describe, test, before, after } = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const http = require('node:http');
const path = require('node:path');
const { chromium } = require('playwright');

const docs = path.resolve(__dirname, '../docs');
const types = { '.html': 'text/html', '.js': 'text/javascript', '.json': 'application/json', '.woff2': 'font/woff2' };
let server, url, browser;
before(async () => {
  server = http.createServer((req, res) => {
    let p = req.url.split('?')[0]; if (p.endsWith('/')) p += 'index.html';
    let body;
    if (p === '/test/build/manifest.json') body = JSON.stringify({ ...JSON.parse(fs.readFileSync(path.join(docs, 'manifest.json'))), test: { branch: 'x', built: '2027-01-01T00:00:00Z' } });
    else if (p.endsWith('.bin')) body = Buffer.alloc(5000, 0xE9);
    else try { body = fs.readFileSync(path.join(docs, p)); } catch { return res.writeHead(404).end(); }
    res.writeHead(200, { 'content-type': types[path.extname(p)] || 'application/octet-stream' }).end(body);
  });
  await new Promise(r => server.listen(0, '127.0.0.1', r));
  url = `http://localhost:${server.address().port}/`;
  browser = await chromium.launch();
});
after(async () => { await browser.close(); server.close(); });

// Runs in the page. byHand: put in download mode with the power button. usb: what the connection does at a full reset.
function pretendStick({ byHand, usb }) {
  const chip = window.chip = { bootPinHigh: !byHand, flag: false, mode: byHand ? 'download' : 'app', wdt: {}, stub: false, resets: [] };
  const serial = new EventTarget();
  const reset = full => {
    if (full) { chip.bootPinHigh = true; chip.flag = false; }   // the power chip has let go of the pin by now
    chip.mode = chip.flag || !chip.bootPinHigh ? 'download' : 'app'; chip.stub = false; chip.wdt = {}; chip.resets.push(full ? 'full' : 'usb');
    if (full && usb !== 'stays') { drop(); if (usb !== 'lost') setTimeout(() => { plug(); if (usb === 'twice') setTimeout(() => { drop(); setTimeout(plug, 300); }, 300); }, 400); }
  };
  class Port extends EventTarget {
    dtr = false; rts = false; readable = null; writable = null; connected = true; rx = [];
    getInfo() { return { usbVendorId: 0x303A, usbProductId: 0x1001 }; }
    async open() {
      if (!this.connected || this.readable) throw new DOMException('Failed to open serial port.', 'NetworkError');
      this.readable = new ReadableStream({ start: c => { this.out = c; }, cancel: () => { this.out = null; } });
      this.writable = new WritableStream({ write: b => this.feed(b) });
    }
    async close() { if (!this.readable) throw new DOMException('The port is already closed.', 'InvalidStateError'); if (this.readable.locked) throw new TypeError('locked'); this.readable = this.writable = null; }
    async setSignals(s) {
      if (!this.connected || !this.readable) throw new DOMException('The device has been lost.', 'NetworkError');
      const was = this.rts && !this.dtr; if ('dataTerminalReady' in s) this.dtr = s.dataTerminalReady; if ('requestToSend' in s) this.rts = s.requestToSend;
      if (!this.rts) chip.flag = this.dtr; else if (!this.dtr && !was) reset(false);
    }
    feed(bytes) { for (const b of bytes) if (b !== 0xC0) this.rx.push(b); else if (this.rx.length) { const f = []; for (let i = 0; i < this.rx.length; i++) f.push(this.rx[i] !== 0xDB ? this.rx[i] : this.rx[++i] === 0xDC ? 0xC0 : 0xDB); this.rx = []; this.command(new Uint8Array(f)); } }
    send(frame) { const o = [0xC0]; for (const b of frame) b === 0xC0 ? o.push(0xDB, 0xDC) : b === 0xDB ? o.push(0xDB, 0xDD) : o.push(b); o.push(0xC0); this.out?.enqueue(new Uint8Array(o)); }
    command(f) {
      if (chip.mode !== 'download' || f[0] !== 0) return;
      const v = new DataView(f.buffer), op = f[1], arg = i => v.getUint32(8 + 4 * i, true); let value = 0, data = [];
      if (op === 0x0A) value = { 0x60004038: chip.bootPinHigh ? 8 : 0, 0x3FCEF14C: 4 }[arg(0)] ?? 0;
      if (op === 0x09) { const [a, x] = [arg(0), arg(1)]; if (a === 0x600080B0) chip.wdt.open = x === 0x50D83AA1; else if (a === 0x6000809C) chip.wdt.ticks = x; else if (a === 0x60008098 && chip.wdt.open && x === 0xD0000102) setTimeout(() => reset(true), chip.wdt.ticks / 136); }
      if (op === 0x08 && !chip.stub) value = 1;   // 0 would mean that the loader is running already
      if (op === 0x14) { data = new Array(20).fill(0); data[12] = 9; }   // security info: chip 9 is the ESP32-S3
      const r = [1, op, data.length + 4, 0, value & 255, value >>> 8 & 255, value >>> 16 & 255, value >>> 24, ...data, 0, 0, 0, 0];
      if (chip.stub) { r.length -= 2; r[2] -= 2; }
      for (let i = op === 0x08 ? 8 : 1; i--;) this.send(r);
      if (op === 0x06) { chip.stub = true; this.send([0x4F, 0x48, 0x41, 0x49]); }   // the loader says OHAI
    }
  }
  const fire = (name, port) => { const e = new Event(name); Object.defineProperty(e, 'target', { value: port }); serial.dispatchEvent(e); };
  const drop = () => { const p = chip.port; p.connected = false; try { p.out?.error(new DOMException('The device has been lost.', 'NetworkError')); } catch {} p.out = null; p.readable = p.writable = null; fire('disconnect', p); };
  const plug = () => { chip.port = new Port(); fire('connect', chip.port); };
  chip.port = new Port(); serial.requestPort = async () => chip.port;
  Object.defineProperty(navigator, 'serial', { value: serial });
}

async function install(stick, without = false) {
  const page = await browser.newPage(); if (without) await page.route('**/restart.js', r => r.abort());
  await page.addInitScript(pretendStick, stick); await page.goto(url + 'test/');
  await page.locator('esp-web-install-button:not([hidden]) button.go').first().click();
  const dialog = page.locator('ewt-install-dialog'), next = name => dialog.locator('ew-text-button, ew-list-item').filter({ hasText: name }).first().click();
  await next('Install'); await next('Next'); await next('Install');
  await page.waitForFunction(() => document.querySelector('ewt-install-dialog').shadowRoot.querySelector('ewt-page-message')?.label === 'Installation complete!', null, { timeout: 20000 });
  const open = await page.evaluate(() => chip.port.readable !== null); await page.waitForTimeout(300);
  const r = { open, ...await page.evaluate(() => ({ mode: chip.mode, resets: chip.resets, said: document.getElementById('restart')?.textContent })) };
  await page.close(); return r;
}

describe('after installing', { concurrency: 5 }, () => {
  test('without restart.js, over USB: StickDesk starts', async () => assert.equal((await install({ byHand: false }, true)).mode, 'app'));
  test('without restart.js, after holding the power button: the chip stays in download mode, so the screen stays black', async () => assert.equal((await install({ byHand: true }, true)).mode, 'download'));   // the install page still does this
  for (const [usb, how, text] of [['returns', 'comes back', 'came back'], ['stays', 'stays up', 'stayed connected'], ['twice', 'drops twice', 'came back'], ['lost', 'stays away', "didn't come back"]])
    for (const byHand of [true, false])
      test(`${byHand ? 'after holding the power button' : 'over USB'}, and USB ${how}: StickDesk starts`, async () => {
        const r = await install({ byHand, usb });
        assert.equal(r.mode, 'app'); assert.equal(r.resets.at(-1), 'full'); assert.equal(r.open, usb !== 'lost');
        assert.equal(r.said, `Download mode was started ${byHand ? 'with the power button' : 'over USB'}. Full restart sent, and USB ${text}.`);
      });
});
