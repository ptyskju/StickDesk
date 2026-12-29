// End-to-end tests of the install page as an app. Run: node --test tests/pwa.test.js
// Two releases (A and B) are built with tools/site.py and served under /StickDesk/ with the same
// 10 minute caching as GitHub Pages. The server ignores query strings, as a plain file host does.
const { test, before, after } = require('node:test');
const assert = require('node:assert/strict');
const { execFileSync } = require('node:child_process');
const crypto = require('node:crypto');
const fs = require('node:fs');
const http = require('node:http');
const os = require('node:os');
const path = require('node:path');
const { chromium, devices } = require('playwright');

const repo = path.resolve(__dirname, '..');
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'stickdesk-'));
const sha = b => crypto.createHash('sha256').update(b).digest('hex');
const types = { '.html': 'text/html', '.js': 'text/javascript', '.json': 'application/json', '.webmanifest': 'application/manifest+json', '.png': 'image/png', '.woff2': 'font/woff2', '.webp': 'image/webp', '.gif': 'image/gif' };

function build(name, app, change = () => {}) {
  const dir = path.join(tmp, name);
  fs.cpSync(path.join(repo, 'docs'), dir, { recursive: true });
  const manifest = path.join(dir, 'manifest.json');
  fs.writeFileSync(manifest, fs.readFileSync(manifest, 'utf8').replace(/"version": "[^"]*"/, `"version": "1.0.0+${app}"`));
  change(dir);
  execFileSync('python3', [path.join(repo, 'tools/site.py'), dir, app]);
  return dir;
}

let root, server, url, browser, log = [], corrupt = null, offline = false;
const A = build('a', 'aaaaaaa');
const B = build('b', 'bbbbbbb', dir => fs.appendFileSync(path.join(dir, 'firmware/stickdesk.bin'), 'B'));

before(async () => {
  server = http.createServer((req, res) => {
    if (offline) return req.socket.destroy();
    let p = decodeURIComponent(req.url.split('?')[0]);
    if (!p.startsWith('/StickDesk/')) return res.writeHead(404).end();
    p = p.slice('/StickDesk/'.length);
    if (p === '' || p.endsWith('/')) p += 'index.html';
    log.push(p);
    let body;
    try { body = fs.readFileSync(path.join(root, p)); } catch { return res.writeHead(404).end(); }
    if (p === corrupt) { body = Buffer.from(body); body[100] ^= 1; }
    res.writeHead(200, { 'content-type': types[path.extname(p)] || 'application/octet-stream', 'cache-control': 'max-age=600' }).end(body);
  });
  await new Promise(r => server.listen(0, '127.0.0.1', r));
  url = `http://localhost:${server.address().port}/StickDesk/`;
  browser = await chromium.launch({ channel: 'chromium' });
});
after(async () => { await browser.close(); server.close(); fs.rmSync(tmp, { recursive: true, force: true }); });

async function open(options = {}, init) {
  root = A; corrupt = null; offline = false; log = [];
  const context = await browser.newContext(options);
  if (init) await context.addInitScript(init);
  const page = await context.newPage();
  const errors = [];
  page.on('pageerror', e => errors.push(e.message));
  await page.goto(url);
  return { context, page, errors };
}
const text = (page, sel) => page.locator(sel).first().textContent();
// ready: the status line is just the version
const saved = page => page.waitForFunction(() => /^Firmware \S+$/.test(document.querySelector('.fwstate').textContent));
const controlled = page => page.waitForFunction(() => navigator.serviceWorker.controller);
// What ESP Web Tools would flash: follow the manifest on the install button, and hash every part.
const flashed = page => page.evaluate(async () => {
  const manifest = await (await fetch(document.querySelector('esp-web-install-button').getAttribute('manifest'))).json();
  return Promise.all(manifest.builds[0].parts.map(async p => {
    const d = await crypto.subtle.digest('SHA-256', await (await fetch(p.path)).arrayBuffer());
    return Array.from(new Uint8Array(d), b => b.toString(16).padStart(2, '0')).join('');
  }));
});
const expected = dir => JSON.parse(fs.readFileSync(path.join(dir, 'version.json'))).files.map(f => f.sha256);
// The app comes back to the foreground.
const foreground = page => page.evaluate(() => document.dispatchEvent(new Event('visibilitychange')));
const offlineNow = async context => { offline = true; await context.setOffline(true); };

test('version.json matches the files', () => {
  for (const f of JSON.parse(fs.readFileSync(path.join(A, 'version.json'))).files) {
    const body = fs.readFileSync(path.join(A, f.path));
    assert.equal(body.length, f.size);
    assert.equal(sha(body), f.sha256);
  }
});

test('Chromium finds it installable, under /StickDesk/', async () => {
  const { context, page, errors } = await open(devices['Pixel 7']);
  await saved(page); await controlled(page);
  const cdp = await context.newCDPSession(page);
  const manifest = await cdp.send('Page.getAppManifest');
  assert.deepEqual(manifest.errors, []);
  assert.equal(manifest.url, url + 'app.webmanifest');
  const data = JSON.parse(manifest.data);
  assert.equal(new URL(data.start_url, manifest.url).href, url);
  for (const i of data.icons) {
    const png = Buffer.from(await (await fetch(new URL(i.src, url))).arrayBuffer());
    assert.equal(`${png.readUInt32BE(16)}x${png.readUInt32BE(20)}`, i.sizes);
  }
  assert.equal((await fetch(url + 'icons/apple-touch-icon.png')).status, 200);
  // A private test window is never installable; that is the only complaint allowed.
  const { installabilityErrors } = await cdp.send('Page.getInstallabilityErrors');
  assert.deepEqual(installabilityErrors.map(e => e.errorId).filter(e => e !== 'in-incognito'), []);
  assert.deepEqual(errors, []);
  await context.close();
});

test('offline after one visit: page, checked firmware and installer dialog all work', async () => {
  // A stand-in serial port, so the installer's window opens without a device.
  const { context, page, errors } = await open({}, () => {
    Object.defineProperty(navigator, 'serial', { value: { requestPort: async () => ({ open: async () => {}, close: async () => {}, getInfo: () => ({}), readable: new ReadableStream(), writable: new WritableStream() }) } });
  });
  await saved(page); await controlled(page);
  await offlineNow(context);
  await page.reload();
  await page.waitForFunction(() => document.querySelector('.fwstate').textContent.startsWith('Offline. Firmware'));
  assert.deepEqual(await flashed(page), expected(A));
  assert.equal(await text(page, '#versions'), 'App aaaaaaa · Firmware 1.0.0+aaaaaaa');
  await page.locator('button.go').first().click();
  await page.locator('ewt-install-dialog').waitFor({ state: 'attached' });
  await page.getByText('Install StickDesk').first().waitFor();
  assert.deepEqual(errors, []);
  await context.close();
});

test('Android, offline: the installer reaches a (stand-in) stick over WebUSB', async () => {
  const { context, page, errors } = await open(devices['Pixel 7'], () => {
    const ok = async () => ({ status: 'ok', bytesWritten: 0, data: new DataView(new ArrayBuffer(8)) });
    const alternate = (interfaceClass, endpoints) => ({ alternateSetting: 0, interfaceClass, endpoints });
    const configuration = { configurationValue: 1, interfaces: [
      { interfaceNumber: 0, alternates: [alternate(2, [])] },
      { interfaceNumber: 1, alternates: [alternate(10, [{ type: 'bulk', direction: 'in', endpointNumber: 1, packetSize: 64 }, { type: 'bulk', direction: 'out', endpointNumber: 2, packetSize: 64 }])] }] };
    configuration.interfaces.forEach(i => { i.alternate = i.alternates[0]; });
    window.usbCalls = [];
    const device = new Proxy({ vendorId: 0x303a, productId: 0x1001, deviceClass: 239, opened: true, configuration, configurations: [configuration] }, {
      get: (d, k) => k in d ? d[k] : k === 'then' ? undefined : async () => { window.usbCalls.push(k); if (k === 'transferIn') return new Promise(() => {}); return ok(); }
    });
    Object.defineProperty(navigator, 'usb', { value: { requestDevice: async () => device, addEventListener() {}, removeEventListener() {} } });
  });
  await saved(page); await controlled(page);
  await offlineNow(context);
  await page.reload();
  await page.waitForFunction(() => document.querySelector('.fwstate').textContent.startsWith('Offline. Firmware'));
  await page.locator('button.go').first().tap();
  await page.getByText('Install StickDesk').first().waitFor();
  assert.equal((await page.evaluate(() => window.usbCalls)).includes('claimInterface'), true);
  assert.deepEqual(errors, []);
  await context.close();
});

test('Download .bin gives the checked app, online and offline', async () => {
  const { context, page, errors } = await open();
  await saved(page); await controlled(page);
  const get = async () => {
    const [d] = await Promise.all([page.waitForEvent('download'), page.locator('#bin').click()]);
    assert.equal(d.suggestedFilename(), 'stickdesk-1.0.0-aaaaaaa.bin');
    assert.equal(sha(fs.readFileSync(await d.path())), sha(fs.readFileSync(path.join(A, 'firmware/stickdesk.bin'))));
  };
  await get();
  await offlineNow(context);
  await page.reload();
  await page.waitForFunction(() => document.querySelector('.fwstate').textContent.startsWith('Offline. Firmware'));
  await get();
  assert.deepEqual(errors, []);
  await context.close();
});

test('a download with a wrong hash is never used, and the last good firmware stays', async () => {
  const { context, page } = await open();
  await saved(page); await controlled(page);
  root = B; corrupt = 'firmware/stickdesk.bin';
  await foreground(page);
  await page.waitForFunction(() => document.querySelector('.fwstate').textContent.includes('did not download correctly'));
  assert.deepEqual(await flashed(page), expected(A));
  await offlineNow(context);
  await page.reload();
  await page.waitForFunction(() => document.querySelector('.fwstate').textContent.startsWith('Offline. Firmware'));
  assert.deepEqual(await flashed(page), expected(A));
  // once the server is right again, B comes in
  offline = false; corrupt = null; await context.setOffline(false);
  await saved(page);
  await page.waitForFunction(() => document.querySelector('.fwstate').textContent.includes('1.0.0+bbbbbbb'));
  assert.deepEqual(await flashed(page), expected(B));
  await context.close();
});

test('on a first visit with a wrong hash there is no install button', async () => {
  root = A;
  const context = await browser.newContext();
  const page = await context.newPage();
  offline = false; corrupt = 'firmware/stickdesk.bin';
  await page.goto(url);
  await page.waitForFunction(() => document.querySelector('.fwstate').textContent.includes('did not download correctly'));
  assert.equal(await page.locator('esp-web-install-button').first().isVisible(), false);
  assert.equal(await page.locator('#bin').isVisible(), false);
  await context.close();
});

test('a damaged saved file is noticed, and fetched again when online', async () => {
  const { context, page } = await open();
  await saved(page); await controlled(page);
  const damage = () => page.evaluate(async () => {
    const info = await (await fetch('version.json')).json();
    const cache = await caches.open('stickdesk-firmware');
    await cache.put(new URL('firmware-cache/' + info.files[3].sha256, location.href), new Response('rubbish'));
  });
  await damage();
  await page.reload();
  await saved(page);
  assert.deepEqual(await flashed(page), expected(A));
  await damage();
  await offlineNow(context);
  await page.reload();
  await page.waitForFunction(() => document.querySelector('.fwstate').textContent.includes('damaged'));
  assert.equal(await page.locator('esp-web-install-button').first().isVisible(), false);
  await context.close();
});

test('update from A to B with the app open', async () => {
  const { context, page, errors } = await open();
  await saved(page); await controlled(page);
  await page.evaluate(() => { window.sameDocument = true; });
  root = B;
  await foreground(page);
  const button = page.getByRole('button', { name: 'Update available - reload' });
  await button.waitFor();
  await page.waitForFunction(() => document.querySelector('.fwstate').textContent.includes('1.0.0+bbbbbbb'));
  // no reload by itself
  await page.waitForTimeout(1000);
  assert.equal(await page.evaluate(() => window.sameDocument), true);
  assert.equal((await text(page, '#versions')).startsWith('App aaaaaaa'), true);
  // not while the installer is open
  await page.evaluate(() => document.body.appendChild(document.createElement('ewt-install-dialog')));
  await page.waitForFunction(() => document.querySelector('#update button').disabled);
  await page.evaluate(() => document.querySelector('body > ewt-install-dialog').remove());
  await Promise.all([page.waitForEvent('load'), button.click()]);
  await saved(page);
  assert.equal(await text(page, '#versions'), 'App bbbbbbb · Firmware 1.0.0+bbbbbbb');
  assert.equal(await page.locator('#update').isVisible(), false);
  const names = await page.evaluate(() => caches.keys());
  assert.deepEqual(names.sort(), ['stickdesk-firmware', 'stickdesk-shell-bbbbbbb']);
  // the firmware survived the app update, without a second download
  log = [];
  await offlineNow(context);
  await page.reload();
  await page.waitForFunction(() => document.querySelector('.fwstate').textContent.startsWith('Offline. Firmware'));
  assert.deepEqual(await flashed(page), expected(B));
  assert.equal(await text(page, '#versions'), 'App bbbbbbb · Firmware 1.0.0+bbbbbbb');
  assert.deepEqual(errors, []);
  await context.close();
});

test('a half-published release does not replace the offline copy', async () => {
  const { context, page } = await open();
  await saved(page); await controlled(page);
  root = B; corrupt = 'app.js'; // as if one file is still the wrong one
  await page.evaluate(async () => {
    const r = await navigator.serviceWorker.getRegistration();
    await r.update().catch(() => {});
    const w = r.installing;
    if (w) await new Promise(done => w.addEventListener('statechange', () => w.state === 'redundant' && done()));
  });
  assert.deepEqual((await page.evaluate(() => caches.keys())).filter(n => n.includes('shell')).includes('stickdesk-shell-aaaaaaa'), true);
  assert.equal(await page.evaluate(async () => !!(await navigator.serviceWorker.getRegistration()).waiting), false);
  corrupt = null;
  await foreground(page);
  await page.getByRole('button', { name: 'Update available - reload' }).waitFor();
  await context.close();
});

test('the test page is never saved', async () => {
  const { context, page } = await open();
  await saved(page); await controlled(page);
  await page.goto(url + 'test/');
  await page.locator('h1').waitFor();
  assert.equal(await page.evaluate(async () => {
    for (const n of await caches.keys()) for (const r of await (await caches.open(n)).keys()) if (r.url.includes('/test/')) return true;
    return false;
  }), false);
  await offlineNow(context);
  await assert.rejects(page.reload());
  await context.close();
});

test('the test page offers its own build as a .bin, only when there is one', async () => {
  const { context, page } = await open();
  await page.goto(url + 'test/');
  await page.getByText('There is no test build').waitFor();
  assert.equal(await page.locator('#bin').isVisible(), false);
  root = build('t', 'ddddddd', dir => {
    fs.mkdirSync(path.join(dir, 'test/build'));
    fs.writeFileSync(path.join(dir, 'test/build/stickdesk.bin'), 'test build');
    fs.writeFileSync(path.join(dir, 'test/build/manifest.json'), JSON.stringify({ version: '1.0.0+eeeeeee', test: { branch: 'x', built: '2026-01-01T00:00:00Z' }, builds: [] }));
  });
  await page.reload();
  const [d] = await Promise.all([page.waitForEvent('download'), page.locator('#bin').click()]);
  assert.equal(d.suggestedFilename(), 'stickdesk-test-1.0.0-eeeeeee.bin');
  assert.equal(fs.readFileSync(await d.path(), 'utf8'), 'test build');
  if (process.env.SHOT) await page.screenshot({ path: process.env.SHOT });
  await context.close();
});

test('?nosw and the switched-off worker both remove the offline copy of the page', async () => {
  const { context, page } = await open();
  await saved(page); await controlled(page);
  await page.goto(url + '?nosw');
  await page.waitForFunction(async () => !(await navigator.serviceWorker.getRegistration()) && !(await caches.keys()).some(n => n.includes('shell')));
  await page.goto(url);
  await controlled(page);
  root = build('off', 'ccccccc', dir => fs.copyFileSync(path.join(repo, 'tools/sw-off.js'), path.join(dir, 'sw.js')));
  await page.reload();
  await page.waitForFunction(async () => !(await caches.keys()).some(n => n.includes('shell')));
  assert.equal((await page.evaluate(() => caches.keys())).includes('stickdesk-firmware'), true);
  await context.close();
});
