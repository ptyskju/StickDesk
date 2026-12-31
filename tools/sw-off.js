// Emergency stand-in for docs/sw.js: removes the service worker and its copy of the page.
// The saved firmware stays. See "The offline copy" in BUILDING.md.
self.addEventListener('install', () => self.skipWaiting());
self.addEventListener('activate', event => event.waitUntil((async () => {
  for (const name of await caches.keys()) if (name.startsWith('stickdesk-shell-')) await caches.delete(name);
  await self.registration.unregister();
})()));
