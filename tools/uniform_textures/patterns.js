// Seeded so a render is repeatable. Each function paints the whole 2048 px atlas.
const SIZE = 2048;
function rng(seed) { let s = seed >>> 0; return () => ((s = (s * 1664525 + 1013904223) >>> 0) / 4294967296); }
function token(name) { return getComputedStyle(document.documentElement).getPropertyValue(name).trim(); }

function classic(g) {
  g.fillStyle = token('--ink-black'); g.fillRect(0, 0, SIZE, SIZE);
  // A soft lift towards the middle of each band keeps the black from reading as a flat hole.
  const sheen = g.createLinearGradient(0, 0, SIZE, 0);
  sheen.addColorStop(0, 'rgba(255,255,255,0)'); sheen.addColorStop(0.5, 'rgba(255,255,255,0.05)'); sheen.addColorStop(1, 'rgba(255,255,255,0)');
  g.fillStyle = sheen; g.fillRect(0, 0, SIZE, SIZE);
  g.fillStyle = token('--ink-chalk');
  for (let x = 40; x < SIZE; x += 128) { g.fillRect(x, 0, 6, SIZE); g.fillRect(x + 22, 0, 2, SIZE); }
}

function checker(g) {
  const cell = 128;
  for (let y = 0; y < SIZE / cell; y++) for (let x = 0; x < SIZE / cell; x++) {
    g.fillStyle = (x + y) % 2 ? token('--ink-chalk') : token('--ink-black');
    g.fillRect(x * cell, y * cell, cell, cell);
  }
}

function leopard(g) {
  const rand = rng(11);
  g.fillStyle = token('--cat-coat'); g.fillRect(0, 0, SIZE, SIZE);
  const step = 150;
  for (let gy = -1; gy <= SIZE / step + 1; gy++) for (let gx = -1; gx <= SIZE / step + 1; gx++) {
    const cx = gx * step + (gy % 2 ? step / 2 : 0) + (rand() - 0.5) * 60;
    const cy = gy * step + (rand() - 0.5) * 60;
    const r = 34 + rand() * 18;
    g.fillStyle = token('--cat-shade');
    g.beginPath(); g.ellipse(cx, cy, r * 0.95, r * 0.8, rand() * 3, 0, Math.PI * 2); g.fill();
    g.fillStyle = token('--cat-ring');
    const blobs = 6 + Math.floor(rand() * 3), start = rand() * 6.28;
    for (let i = 0; i < blobs; i++) {
      if (rand() < 0.12) continue; // a rosette is never a closed ring
      const a = start + (i / blobs) * Math.PI * 2, bx = cx + Math.cos(a) * r * 1.15, by = cy + Math.sin(a) * r * 0.95;
      g.beginPath(); g.ellipse(bx, by, r * 0.42, r * 0.3, a + 1.4, 0, Math.PI * 2); g.fill();
    }
  }
}

function zebra(g) {
  const rand = rng(23);
  g.fillStyle = token('--zebra-coat'); g.fillRect(0, 0, SIZE, SIZE);
  g.fillStyle = token('--zebra-stripe');
  for (let x0 = -60; x0 < SIZE + 60; x0 += 96) {
    const phase = rand() * 6.28, bend = 18 + rand() * 20, base = 26 + rand() * 18;
    const left = [], right = [];
    for (let y = -20; y <= SIZE + 20; y += 16) {
      const centre = x0 + Math.sin(y / 190 + phase) * bend + Math.sin(y / 61 + phase * 2) * 6;
      const half = (base + Math.sin(y / 140 + phase * 3) * 12) / 2;
      left.push([centre - half, y]); right.push([centre + half, y]);
    }
    g.beginPath(); left.forEach(([x, y], i) => (i ? g.lineTo(x, y) : g.moveTo(x, y)));
    right.reverse().forEach(([x, y]) => g.lineTo(x, y)); g.closePath(); g.fill();
  }
}

function paint(name) {
  const canvas = document.getElementById('atlas');
  canvas.width = SIZE; canvas.height = SIZE;
  ({ classic, checker, leopard, zebra })[name](canvas.getContext('2d'));
}
