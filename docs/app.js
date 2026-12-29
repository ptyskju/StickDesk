// The install page as an app: saves and checks the firmware, and offers new versions of the page.
const $ = id => document.getElementById(id);
const appVersion = document.querySelector('meta[name="app-version"]').content;
const FW_CACHE = 'stickdesk-firmware';
const CURRENT = new URL('firmware-cache/current', location.href).href; // only a key in the cache, not a real file
const blobKey = hash => new URL('firmware-cache/' + hash, location.href).href;
const buttons = [...document.querySelectorAll('esp-web-install-button')];
const canInstall = 'serial' in navigator || 'usb' in navigator;
const iOS = /iPad|iPhone|iPod/.test(navigator.userAgent) || (navigator.platform === 'MacIntel' && navigator.maxTouchPoints > 1);

let ready = null;      // the version.json whose files are checked and handed to the install buttons
let checking = null;
let registration = null;
let reloadWanted = false;

function status(text) {
  document.querySelectorAll('.fwstate').forEach(el => { el.textContent = text; });
}
function filled() {
  document.querySelector('.act').classList.remove('wait');
}
function showVersions() {
  $('versions').textContent = 'App ' + appVersion + ' · Firmware ' + (ready ? ready.version : 'not loaded');
}

async function sha256(buffer) {
  const digest = new Uint8Array(await crypto.subtle.digest('SHA-256', buffer));
  return Array.from(digest, b => b.toString(16).padStart(2, '0')).join('');
}
async function checked(buffer, file) {
  return buffer.byteLength === file.size && await sha256(buffer) === file.sha256;
}

// The cache may be missing or full; installing still works then, only without the offline copy.
const openCache = () => caches.open(FW_CACHE).catch(() => null);

async function savedVersion(cache) {
  try { return await (await cache.match(CURRENT)).json(); } catch { return null; }
}

// Every file of one version, each checked against its SHA-256. Throws if any of them fails.
async function collect(info, cache, online) {
  return Promise.all(info.files.map(async file => {
    const saved = cache && await cache.match(blobKey(file.sha256));
    if (saved) {
      const buffer = await saved.arrayBuffer();
      if (await checked(buffer, file)) return buffer;
      await cache.delete(blobKey(file.sha256)); // damaged: get it again
    }
    if (!online) throw new Error(file.path + ' is damaged or missing');
    const res = await fetch(file.path + '?sha=' + file.sha256.slice(0, 16), { cache: 'no-store', signal: AbortSignal.timeout(180000) });
    if (!res.ok) throw new Error(file.path + ': ' + res.status);
    const buffer = await res.arrayBuffer();
    if (!await checked(buffer, file)) throw new Error(file.path + ' failed the check');
    return buffer;
  }));
}

// The new version replaces the saved one only after all its files passed. One put switches over.
async function save(cache, info, buffers) {
  try {
    await Promise.all(info.files.map((file, i) => cache.put(blobKey(file.sha256), new Response(buffers[i]))));
    await cache.put(CURRENT, new Response(JSON.stringify(info)));
    const keep = new Set([CURRENT, ...info.files.map(f => blobKey(f.sha256))]);
    for (const req of await cache.keys()) if (!keep.has(req.url)) await cache.delete(req);
    return true;
  } catch {
    return false;
  }
}

// ESP Web Tools gets the checked bytes themselves, so nothing is downloaded again while installing.
function hand(info, buffers) {
  const url = blob => URL.createObjectURL(blob); // never revoked: an open install window may still need them
  const manifest = {
    name: info.name, version: info.version, new_install_prompt_erase: true, new_install_improv_wait_time: 0,
    builds: [{ chipFamily: info.chipFamily, parts: info.files.map((f, i) => ({ path: url(new Blob([buffers[i]])), offset: f.offset })) }]
  };
  const href = url(new Blob([JSON.stringify(manifest)], { type: 'application/json' }));
  buttons.forEach(b => { b.setAttribute('manifest', href); b.hidden = false; });
  const app = info.files.findIndex(f => f.path.endsWith('/stickdesk.bin'));
  $('bin').href = url(new Blob([buffers[app]], { type: 'application/octet-stream' }));
  $('bin').download = 'stickdesk-' + info.version.replace('+', '-') + '.bin';
  $('binsize').textContent = (info.files[app].size / 1e6).toFixed(1) + ' MB';
  $('bin').hidden = false;
  filled();
  ready = info;
}

async function fetchVersion() {
  const abort = new AbortController();
  const timer = setTimeout(() => abort.abort(), 8000);
  try {
    const res = await fetch('version.json?t=' + Date.now(), { cache: 'no-store', signal: abort.signal });
    if (!res.ok) throw new Error('version.json: ' + res.status);
    return await res.json();
  } finally {
    clearTimeout(timer);
  }
}

async function refresh() {
  const cache = await openCache();
  const same = (a, b) => a && b && JSON.stringify(a) === JSON.stringify(b);

  // First the saved one, checked again: it can be installed right away, also on a connection that hangs.
  let damaged = false;
  const old = cache && await savedVersion(cache);
  if (old && !ready) {
    try { hand(old, await collect(old, cache, false)); } catch (e) { console.warn(e); damaged = true; }
  }

  let latest = null;
  try { latest = await fetchVersion(); } catch { /* offline */ }
  if (!latest) {
    if (ready) status('Offline. Firmware ' + ready.version);
    else status((damaged ? 'The saved firmware is damaged. ' : 'No firmware yet. ') + 'Connect to the internet to download it.');
    return;
  }

  try {
    if (same(latest, ready) && same(latest, old)) {
      status('Firmware ' + latest.version);
      return;
    }
    if (!same(latest, ready)) status('Downloading firmware ' + latest.version + ' …');
    const buffers = await collect(latest, cache, true);
    const stored = cache && await save(cache, latest, buffers);
    hand(latest, buffers);
    status('Firmware ' + latest.version + (stored ? '' : '. It could not be saved for offline use.'));
  } catch (e) {
    console.warn(e);
    status('The new firmware ' + latest.version + ' did not download correctly.' + (ready ? ' Using checked firmware ' + ready.version + '.' : ' Reload the page to try again.'));
  }
}

function check() {
  if (document.querySelector('ewt-install-dialog')) return checking; // leave an install in progress alone
  if (registration) registration.update().catch(() => {});
  if (!checking) {
    checking = refresh()
      .catch(e => { console.warn(e); status('The firmware could not be checked. Reload the page to try again.'); })
      .finally(() => { checking = null; filled(); showVersions(); updateButton(); });
    updateButton();
  }
  return checking;
}

function updateButton() {
  const waiting = !!(registration && registration.waiting && navigator.serviceWorker.controller);
  $('update').hidden = !(waiting || $('update').dataset.done);
  $('update').querySelector('button').disabled = !!checking || !!document.querySelector('ewt-install-dialog');
}

async function startWorker() {
  if (!('serviceWorker' in navigator)) return;
  // ?nosw removes the page's saved copy, in case a release breaks it
  if (new URLSearchParams(location.search).has('nosw')) {
    const scope = new URL('./', location.href).href;
    for (const r of await navigator.serviceWorker.getRegistrations()) if (r.scope === scope) await r.unregister();
    for (const name of await caches.keys()) if (name.startsWith('stickdesk-shell-')) await caches.delete(name);
    return;
  }
  const hadController = !!navigator.serviceWorker.controller;
  navigator.serviceWorker.addEventListener('controllerchange', () => {
    if (reloadWanted) location.reload();
    // another tab switched versions: offer a reload here, never do it unasked
    else if (hadController) { $('update').dataset.done = '1'; updateButton(); }
  });
  registration = await navigator.serviceWorker.register('sw.js', { updateViaCache: 'none' });
  const watch = worker => worker && worker.addEventListener('statechange', updateButton);
  watch(registration.installing);
  registration.addEventListener('updatefound', () => watch(registration.installing));
  updateButton();
}

$('update').querySelector('button').addEventListener('click', () => {
  if (registration && registration.waiting) {
    reloadWanted = true;
    registration.waiting.postMessage('SKIP_WAITING');
  } else location.reload();
});

new MutationObserver(updateButton).observe(document.body, { childList: true });
document.addEventListener('visibilitychange', () => { if (document.visibilityState === 'visible') check(); });
addEventListener('online', check);
addEventListener('pageshow', e => { if (e.persisted) check(); });

// An installer button stays hidden until there is checked firmware to install.
if (canInstall) buttons.forEach(b => { b.hidden = true; });
$('bin').hidden = true; // the same for the download
document.querySelector('.act').classList.add('wait'); // dashed boxes keep their place meanwhile, so nothing jumps
if (iOS) document.querySelectorAll('esp-web-install-button [slot="unsupported"]').forEach(el => {
  el.textContent = "iPhone and iPad can't install firmware: their browsers can't reach USB. Use Android or a computer.";
});
showVersions();
startWorker().catch(e => console.warn(e));
check();
