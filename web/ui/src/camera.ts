// The front camera, the analysis loop and the best photo of every angle.
import { detector, read, type Reading } from "./landmarker.ts";
import { STILLS, improves, match, measure, nextStage, quality, refusal, type Stage } from "./pose.ts";

export interface Photo { index: number; source: "frame" | "still"; blob: Blob; width: number; height: number; quality: number; sharpness: number }
export type Photos = Map<number, Photo>;

const ANALYSIS_SIDE = 480;
const CROP = 128;
const MAX_BYTES = 8 * 1024 * 1024;

export async function openCamera(video: HTMLVideoElement): Promise<MediaStreamTrack> {
  const stream = await navigator.mediaDevices.getUserMedia({
    audio: false,
    video: { facingMode: { ideal: "user" }, width: { ideal: 1920 }, height: { ideal: 1080 } },
  });
  video.muted = true;
  video.playsInline = true;
  video.srcObject = stream;
  await video.play();
  const track = stream.getVideoTracks()[0]!;
  if (track.getSettings().facingMode === "environment") {
    closeCamera(video);
    throw new Error("Use a câmera frontal.");
  }
  return track;
}

export function closeCamera(video: HTMLVideoElement): void {
  (video.srcObject as MediaStream | null)?.getTracks().forEach((track) => track.stop());
  video.srcObject = null;
}

/** MediaPipe in a worker, or on this thread when the worker cannot start. */
export async function analyser(): Promise<{ run(bitmap: ImageBitmap, time: number): Promise<Reading>; close(): void }> {
  const worker = new Worker("/static/face.worker.js");
  const waiting = new Map<number, (message: any) => void>();
  const started = await new Promise<boolean>((resolve) => {
    worker.onerror = () => resolve(false);
    worker.onmessage = (event) => {
      if (event.data.ready) resolve(true);
      else if (event.data.id === undefined) resolve(false);
      else waiting.get(event.data.id)?.(event.data);
    };
  });
  if (!started) {
    worker.terminate();
    const landmarker = await detector();
    return {
      async run(bitmap, time) {
        try { return read(landmarker.detectForVideo(bitmap, time)); } finally { bitmap.close(); }
      },
      close: () => landmarker.close(),
    };
  }
  let next = 0;
  return {
    run(bitmap, time) {
      const id = ++next;
      return new Promise((resolve, reject) => {
        waiting.set(id, (data) => {
          waiting.delete(id);
          data.failed ? reject(new Error(data.failed)) : resolve(data.face);
        });
        worker.postMessage({ id, bitmap, time }, [bitmap]);
      });
    },
    close: () => worker.terminate(),
  };
}

function jpeg(canvas: HTMLCanvasElement, q: number): Promise<Blob> {
  return new Promise((resolve, reject) => canvas.toBlob(
    (blob) => (blob && blob.size > 0 ? resolve(blob) : reject(new Error("Recapture este ângulo."))), "image/jpeg", q));
}

/** A JPEG within the limit, lowering quality and then size if needed. */
async function encode(canvas: HTMLCanvasElement): Promise<Blob> {
  for (const q of [0.92, 0.85, 0.75]) {
    const blob = await jpeg(canvas, q);
    if (blob.size <= MAX_BYTES) return blob;
  }
  const smaller = document.createElement("canvas");
  smaller.width = Math.round(canvas.width * 0.75);
  smaller.height = Math.round(canvas.height * 0.75);
  smaller.getContext("2d")!.drawImage(canvas, 0, 0, smaller.width, smaller.height);
  return encode(smaller);
}

/** Grey crop of the face at a fixed size, so sharpness compares across sizes. */
function cropMetrics(source: HTMLCanvasElement, box: Reading["box"], scratch: CanvasRenderingContext2D) {
  const side = Math.max(box.width * source.width, box.height * source.height);
  const x = (box.x + box.width / 2) * source.width - side / 2;
  const y = (box.y + box.height / 2) * source.height - side / 2;
  scratch.drawImage(source, x, y, side, side, 0, 0, CROP, CROP);
  const rgba = scratch.getImageData(0, 0, CROP, CROP).data;
  const grey = new Uint8Array(CROP * CROP);
  for (let i = 0; i < grey.length; i++) {
    grey[i] = (rgba[i * 4]! * 299 + rgba[i * 4 + 1]! * 587 + rgba[i * 4 + 2]! * 114) / 1000;
  }
  return measure(grey, CROP);
}

export interface Update { stage: Stage | null; instruction: string; blocked: boolean; added: number | null }

export class Capture {
  readonly photos: Photos = new Map();
  private full = document.createElement("canvas");
  private scratch: CanvasRenderingContext2D;
  private neutral = { yaw: 0, pitch: 0 };
  private last = { yaw: 0, pitch: 0, time: 0 };
  private running = false;
  private neutralSet = false;
  private interval = 100;
  private session = 0;
  private video: HTMLVideoElement;
  private model: Awaited<ReturnType<typeof analyser>>;

  constructor(video: HTMLVideoElement, model: Awaited<ReturnType<typeof analyser>>) {
    this.video = video;
    this.model = model;
    const crop = document.createElement("canvas");
    crop.width = crop.height = CROP;
    this.scratch = crop.getContext("2d", { willReadFrequently: true })!;
  }

  private freeze(source: CanvasImageSource, width: number, height: number): Promise<ImageBitmap> {
    this.full.width = width;
    this.full.height = height;
    this.full.getContext("2d")!.drawImage(source, 0, 0, width, height);
    const scale = Math.min(1, ANALYSIS_SIDE / Math.max(width, height));
    return createImageBitmap(this.full, { resizeWidth: Math.round(width * scale), resizeHeight: Math.round(height * scale) });
  }

  private async analyse(source: CanvasImageSource, width: number, height: number) {
    const bitmap = await this.freeze(source, width, height);
    const time = performance.now();
    const face = await this.model.run(bitmap, time);
    const elapsed = Math.max((time - this.last.time) / 1000, 0.001);
    const speed = Math.hypot(face.yaw - this.last.yaw, face.pitch - this.last.pitch) / elapsed;
    this.last = { yaw: face.yaw, pitch: face.pitch, time };
    const metrics = face.faces === 1 ? cropMetrics(this.full, face.box, this.scratch) : { sharpness: 0, exposure: 0 };
    const pose = { yaw: face.yaw - this.neutral.yaw, pitch: face.pitch - this.neutral.pitch };
    return { face, metrics, pose, speed: elapsed > 1 ? 0 : speed };
  }

  /** Reads frames until the 21 angles are filled or stop() is called. */
  async run(report: (update: Update) => void): Promise<boolean> {
    const session = ++this.session;
    this.running = true;
    while (this.running && session === this.session) {
      // A new session, or a return from another app, fixes the neutral pose again.
      const stage = this.neutralSet ? nextStage((i) => this.photos.has(i)) : "center";
      if (!stage) return true;
      await new Promise((resolve) => setTimeout(resolve, this.interval));
      if (document.hidden) this.neutralSet = false;
      if (document.hidden || this.video.readyState < 2) continue;
      const started = performance.now();
      const found = await this.analyse(this.video, this.video.videoWidth, this.video.videoHeight);
      // Stutter: 5 frames a second instead of 10.
      if (performance.now() - started > 150) this.interval = 200;
      if (session !== this.session) return false;
      report(await this.consider(stage, found));
    }
    return false;
  }

  private async consider(stage: Stage, found: Awaited<ReturnType<Capture["analyse"]>>): Promise<Update> {
    const { face, metrics, pose, speed } = found;
    const problem = refusal(face, speed, metrics.exposure);
    if (problem) return { stage, instruction: problem, blocked: true, added: null };
    if (stage === "center") {
      if (Math.abs(face.yaw) > 8 || Math.abs(face.pitch) > 15) {
        return { stage, instruction: "Olhe direto para a câmera.", blocked: false, added: null };
      }
      this.neutral = { yaw: face.yaw, pitch: face.pitch };
      this.neutralSet = true;
      pose.yaw = pose.pitch = 0;
    }
    const target = match(pose, stage, (i) => this.photos.has(i));
    if (!target) return { stage, instruction: "", blocked: false, added: null };
    const score = quality(metrics.sharpness, metrics.exposure, 1 - Math.min(1, speed / 30));
    if (!improves(score, this.photos.get(target.index)?.quality)) return { stage, instruction: "", blocked: false, added: null };
    this.photos.set(target.index, { index: target.index, source: "frame", blob: await encode(this.full),
      width: this.full.width, height: this.full.height, quality: score, sharpness: metrics.sharpness });
    return { stage, instruction: "", blocked: false, added: target.index };
  }

  /** Drops those angles so run() asks for them again. */
  redo(indices: number[]): void {
    indices.forEach((index) => this.photos.delete(index));
  }

  stop(): void {
    this.running = false;
    this.session++;
  }

  /** The five still poses, one exposure each. Ends early on skip or failure. */
  async stills(track: MediaStreamTrack, prompt: (text: string, step: number) => void, skipped: () => boolean): Promise<void> {
    const Camera = (globalThis as any).ImageCapture;
    if (typeof Camera !== "function" || typeof new Camera(track).takePhoto !== "function") return;
    const camera = new Camera(track);
    for (const [step, still] of STILLS.entries()) {
      const word = still.yaw === 0 ? "Olhe para a frente" : `Vire ${Math.abs(still.yaw)}° para a ${still.yaw < 0 ? "esquerda" : "direita"}`;
      prompt(`${word} e segure um instante.`, step);
      let steady = 0;
      const deadline = performance.now() + 15000;
      while (!skipped() && performance.now() < deadline) {
        await new Promise((resolve) => setTimeout(resolve, 100));
        const live = await this.analyse(this.video, this.video.videoWidth, this.video.videoHeight);
        const posed = Math.abs(live.pose.yaw - still.yaw) < 5 && !refusal(live.face, live.speed, live.metrics.exposure);
        steady = posed ? steady || performance.now() : 0;
        if (steady && performance.now() - steady >= 300) break;
      }
      if (skipped()) return;
      if (track.readyState !== "live") return;
      if (steady) await this.still(camera, still).catch(() => undefined);
    }
  }

  private async still(camera: any, target: (typeof STILLS)[number]): Promise<void> {
    const image = await createImageBitmap(await camera.takePhoto());
    const found = await this.analyse(image, image.width, image.height);
    image.close();
    const nearest = [...this.photos.values()].find((p) => p.index <= 16 && Math.abs(found.pose.yaw - target.yaw) < 5);
    // A larger photo can still be blurred: it has to beat the video frame.
    if (refusal(found.face, 0, found.metrics.exposure) || Math.abs(found.pose.yaw - target.yaw) >= 5) return;
    if (nearest && found.metrics.sharpness < nearest.sharpness) return;
    this.photos.set(target.index, { index: target.index, source: "still", blob: await encode(this.full),
      width: this.full.width, height: this.full.height, quality: found.metrics.sharpness, sharpness: found.metrics.sharpness });
  }
}
