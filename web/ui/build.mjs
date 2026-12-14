// Builds dist/: the two bundles, the styles, the fonts and the MediaPipe files.
// Everything is served by the Go binary, nothing comes from a CDN.
import { build } from "esbuild";
import { createHash } from "node:crypto";
import { cp, mkdir, readFile, rm, writeFile } from "node:fs/promises";
import { existsSync } from "node:fs";

const MODEL_URL = "https://storage.googleapis.com/mediapipe-models/face_landmarker/face_landmarker/float16/1/face_landmarker.task";
const MODEL_SHA256 = "64184e229b263107bc2b804c6625db1341ff2bb731874b0bcc2fe6544e0bc9ff";

async function model() {
  const path = "vendor/face_landmarker.task";
  if (!existsSync(path)) {
    const response = await fetch(MODEL_URL);
    if (!response.ok) throw new Error(`model download: HTTP ${response.status}`);
    await mkdir("vendor", { recursive: true });
    await writeFile(path, Buffer.from(await response.arrayBuffer()));
  }
  const digest = createHash("sha256").update(await readFile(path)).digest("hex");
  if (digest !== MODEL_SHA256) throw new Error(`model SHA-256 ${digest}, expected ${MODEL_SHA256}`);
  return path;
}

const tasks = JSON.parse(await readFile("node_modules/@mediapipe/tasks-vision/package.json", "utf8"));
const vendor = `dist/vendor/mediapipe-${tasks.version}`;

await rm("dist", { recursive: true, force: true });
await mkdir(vendor, { recursive: true });
await cp(await model(), `${vendor}/face_landmarker.task`);
for (const name of ["vision_wasm_internal.js", "vision_wasm_internal.wasm"]) {
  await cp(`node_modules/@mediapipe/tasks-vision/wasm/${name}`, `${vendor}/${name}`);
}
await writeFile("dist/.keep", "");
await cp("fonts", "dist/fonts", { recursive: true });
await cp("static", "dist", { recursive: true });

const common = { bundle: true, minify: true, target: "es2022", define: { VENDOR: JSON.stringify(`/static/vendor/mediapipe-${tasks.version}`) } };
await build({ ...common, entryPoints: ["src/main.ts"], outfile: "dist/app.js", format: "esm" });
// Classic script: MediaPipe loads its WASM glue with importScripts.
await build({ ...common, entryPoints: ["src/face.worker.ts"], outfile: "dist/face.worker.js", format: "iife" });
console.log("dist/ ready");
