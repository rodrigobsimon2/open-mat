// Keeps the heavy, versioned files (model, WASM, fonts) on the phone. Pages,
// scripts and every API call always go to the network.
const CACHE = "openmat-v1";

self.addEventListener("install", () => self.skipWaiting());
self.addEventListener("activate", (event) => {
  event.waitUntil(caches.keys().then((keys) =>
    Promise.all(keys.filter((key) => key !== CACHE).map((key) => caches.delete(key)))
  ).then(() => self.clients.claim()));
});
self.addEventListener("fetch", (event) => {
  const url = new URL(event.request.url);
  const heavy = url.origin === location.origin && /^\/static\/(vendor|fonts)\//.test(url.pathname);
  if (!heavy || event.request.method !== "GET") return;
  event.respondWith(caches.open(CACHE).then(async (cache) => {
    const hit = await cache.match(event.request);
    if (hit) return hit;
    const response = await fetch(event.request);
    if (response.ok) await cache.put(event.request, response.clone());
    return response;
  }));
});
