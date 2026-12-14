// MediaPipe off the interface thread. One image in, one reading out.
import { detector, read } from "./landmarker.ts";

declare const self: any;
const ready = detector();

self.onmessage = async (event: MessageEvent<{ id: number; bitmap: ImageBitmap; time: number }>) => {
  const { id, bitmap, time } = event.data;
  try {
    const landmarker = await ready;
    self.postMessage({ id, face: read(landmarker.detectForVideo(bitmap, time)) });
  } catch (error) {
    self.postMessage({ id, failed: String(error) });
  } finally {
    bitmap.close();
  }
};
ready.then(() => self.postMessage({ ready: true }), (error: unknown) => self.postMessage({ failed: String(error) }));
