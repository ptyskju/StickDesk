// Service worker of the install page. tools/site.py fills in the two lines below when the site is published.
// To switch it off after a bad release, see "The offline copy" in BUILDING.md.
const VERSION = 'dev';
const FILES = {}; // path: SHA-256

const PREFIX = 'stickdesk-shell-';
const SHELL = PREFIX + VERSION;
const ROOT = new URL('./', self.location).href;
const TIMEOUT = 5000; // on a bad connection, use the saved copy after this long

// The copy is taken as a whole: every file must be the one from this release, or the old worker stays.
self.addEventListener('install', event => event.waitUntil((async () => {
  const cache = await caches.open(SHELL);
  await Promise.all(Object.entries(FILES).map(async ([path, hash]) => {
    // ?v= gets past the 10 minutes GitHub Pages lets files be cached
    const res = await fetch(new URL(path + '?v=' + hash.slice(0, 16), ROOT), { cache: 'no-store' });
    if (!res.ok) throw new Error(path + ': ' + res.status);
    const body = await res.arrayBuffer();
    const digest = new Uint8Array(await crypto.subtle.digest('SHA-256', body));
    if (Array.from(digest, b => b.toString(16).padStart(2, '0')).join('') !== hash) throw new Error(path + ': not this release yet');
    await cache.put(new URL(path, ROOT), new Response(body, { headers: res.headers }));
  }));
})()));

self.addEventListener('message', event => {
  if (event.data === 'SKIP_WAITING') self.skipWaiting();
});

// Only old copies of the page go. The saved firmware (stickdesk-firmware) is left alone.
self.addEventListener('activate', event => event.waitUntil((async () => {
  for (const name of await caches.keys()) {
    if (name.startsWith(PREFIX) && name !== SHELL) await caches.delete(name);
  }
  await self.clients.claim();
})()));

self.addEventListener('fetch', event => {
  const req = event.request;
  const url = new URL(req.url);
  if (req.method !== 'GET' || !url.href.startsWith(ROOT)) return;
  const path = url.href.slice(ROOT.length).split(/[?#]/)[0];
  // The test page, the firmware and version.json always come from the network; app.js checks and saves the firmware itself.
  if (path === 'test' || path.startsWith('test/') || path.startsWith('firmware/') || path === 'version.json') return;
  event.respondWith(networkFirst(req, path === 'index.html' ? '' : path));
});

async function networkFirst(req, path) {
  const saved = await (await caches.open(SHELL)).match(new URL(path || './', ROOT));
  const net = fetch(req, { cache: 'no-cache' }); // asks the server each time, whatever the browser still has
  if (!saved) return net;
  let timer;
  try {
    const res = await Promise.race([net, new Promise((_, reject) => { timer = setTimeout(reject, TIMEOUT); })]);
    return res.status >= 500 ? saved : res;
  } catch {
    return saved;
  } finally {
    clearTimeout(timer);
  }
}
