// Two uploads at a time, asking the server what arrived before repeating.
import { api, supabase } from "./api.ts";
import type { Photo } from "./camera.ts";
import type { Item } from "./resume.ts";

const fileName = (index: number) => `${String(index).padStart(2, "0")}.jpg`;

export async function sha256(blob: Blob): Promise<string> {
  const digest = await crypto.subtle.digest("SHA-256", await blob.arrayBuffer());
  return [...new Uint8Array(digest)].map((byte) => byte.toString(16).padStart(2, "0")).join("");
}

export interface Result { failedExtras: number[] }

export async function describe(photo: Photo): Promise<Item> {
  return { index: photo.index, source: photo.source, width: photo.width, height: photo.height,
    bytes: photo.blob.size, sha256: await sha256(photo.blob) };
}

export async function upload(owner: string, capture: string, photos: Photo[], progress: (sent: number, total: number) => void,
  arrived: (item: Item) => void = () => undefined): Promise<Result> {
  const received = async () => new Set((await api<{ present: number[] }>("GET", `/captures/${capture}/received`)).present);
  const present = await received();
  for (const photo of photos.filter((p) => present.has(p.index))) arrived(await describe(photo));
  const queue = photos.filter((photo) => !present.has(photo.index));
  let sent = photos.length - queue.length;
  progress(sent, photos.length);
  const failed: number[] = [];
  const send = async (photo: Photo) => {
    for (let attempt = 0; attempt < 4; attempt++) {
      const { error } = await supabase.storage.from("face-input")
        .upload(`${owner}/${capture}/${fileName(photo.index)}`, photo.blob, { contentType: "image/jpeg", upsert: false });
      // A lost response may mean the file is there: ask before trying again.
      if (!error || (await received()).has(photo.index)) return true;
      await new Promise((resolve) => setTimeout(resolve, 800 * 2 ** attempt));
    }
    return false;
  };
  const worker = async () => {
    for (let photo = queue.shift(); photo; photo = queue.shift()) {
      if (await send(photo)) {
        arrived(await describe(photo));
        progress(++sent, photos.length);
      } else failed.push(photo.index);
    }
  };
  await Promise.all([worker(), worker()]);
  if (failed.some((index) => index <= 20)) {
    throw new Error("Algumas fotos não foram. Confira a rede e toque em Tentar de novo.");
  }
  return { failedExtras: failed };
}

export async function finalize(capture: string, items: Item[]): Promise<void> {
  const unique = new Map(items.map((item) => [item.index, item]));
  await api("POST", `/captures/${capture}/finalize`, { schema: 2, items: [...unique.values()].sort((a, b) => a.index - b.index) });
}
