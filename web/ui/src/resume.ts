// What a reload keeps (plan v4, section 2, items 1 and 6): the capture's ID and
// the description of each photo already uploaded, never the photos.

export interface Item { index: number; source: "frame" | "still"; width: number; height: number; bytes: number; sha256: string }
export interface Pending { capture: string; owner: string; items: Item[] }

const KEY = "openmat.capture";

export function remember(pending: Pending): void {
  try { sessionStorage.setItem(KEY, JSON.stringify(pending)); } catch { /* private mode: no resume */ }
}

export function recall(): Pending | null {
  try {
    const found = JSON.parse(sessionStorage.getItem(KEY) ?? "null") as Pending | null;
    return found && typeof found.capture === "string" && Array.isArray(found.items) ? found : null;
  } catch {
    return null;
  }
}

export function forget(): void {
  try { sessionStorage.removeItem(KEY); } catch { /* nothing kept */ }
}

/** The items the server still has; the others must be photographed again. */
export function stillThere(pending: Pending, present: number[]): Item[] {
  const found = new Set(present);
  return pending.items.filter((item) => found.has(item.index));
}
