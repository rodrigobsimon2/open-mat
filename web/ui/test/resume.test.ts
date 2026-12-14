import assert from "node:assert/strict";
import { test } from "node:test";
import { forget, recall, remember, stillThere } from "../src/resume.ts";

const item = (index: number) => ({ index, source: "frame" as const, width: 1, height: 1, bytes: 1, sha256: "a" });

test("a reload keeps the photo descriptions", () => {
  const store = new Map<string, string>();
  (globalThis as any).sessionStorage = {
    setItem: (k: string, v: string) => store.set(k, v),
    getItem: (k: string) => store.get(k) ?? null,
    removeItem: (k: string) => store.delete(k),
  };
  remember({ capture: "c1", owner: "o1", items: [item(0), item(3)] });
  assert.equal(recall()!.capture, "c1");
  assert.deepEqual(stillThere(recall()!, [3]).map((i) => i.index), [3]);
  forget();
  assert.equal(recall(), null);
});
