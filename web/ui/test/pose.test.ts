import { test } from "node:test";
import assert from "node:assert/strict";
import { STILLS, TARGETS, improves, match, measure, nextStage, poseOf, refusal } from "../src/pose.ts";

test("21 frame targets and 5 stills have the indices of the upload contract", () => {
  assert.deepEqual(TARGETS.map((t) => t.index), [...Array(21).keys()]);
  assert.deepEqual(STILLS.map((s) => s.index), [21, 22, 23, 24, 25]);
  assert.equal(TARGETS[8]!.yaw, -45);
  assert.equal(TARGETS[16]!.yaw, 45);
});

test("a pose matches only the targets of the current stage", () => {
  assert.equal(match({ yaw: -11, pitch: 1 }, "left")?.index, 2);
  assert.equal(match({ yaw: -11, pitch: 1 }, "right"), null);
  assert.equal(match({ yaw: 0, pitch: 19 }, "up")?.index, 20);
  assert.equal(match({ yaw: 30, pitch: 25 }, "right"), null);
});

test("a missing angle wins over a nearer filled one", () => {
  assert.equal(match({ yaw: 42, pitch: 0 }, "right")?.index, 15);
  assert.equal(match({ yaw: 42, pitch: 0 }, "right", (i) => i === 15)?.index, 16);
});

test("stages follow each other as they fill", () => {
  const have = new Set<number>();
  assert.equal(nextStage((i) => have.has(i)), "center");
  have.add(0);
  assert.equal(nextStage((i) => have.has(i)), "left");
  TARGETS.forEach((t) => have.add(t.index));
  assert.equal(nextStage((i) => have.has(i)), null);
});

test("turning to the player's left is negative yaw, chin up positive pitch", () => {
  const left = Math.sin(Math.PI / 6);
  const matrix = (x: number, y: number, z: number) => [1, 0, 0, 0, 0, 1, 0, 0, x, y, z, 0, 0, 0, 0, 1];
  assert.ok(Math.abs(poseOf(matrix(left, 0, Math.cos(Math.PI / 6))).yaw + 30) < 1e-6);
  assert.ok(Math.abs(poseOf(matrix(0, left, Math.cos(Math.PI / 6))).pitch - 30) < 1e-6);
});

test("two faces, closed eyes and fast movement block the frame", () => {
  const good = { faces: 1, blink: 0, mouthOpen: 0, box: { x: 0.2, y: 0.2, width: 0.5, height: 0.6 } };
  assert.equal(refusal(good, 5, 1), "");
  assert.match(refusal({ ...good, faces: 2 }, 0, 1), /uma pessoa/);
  assert.match(refusal({ ...good, blink: 0.9 }, 0, 1), /olhos/);
  assert.match(refusal(good, 80, 1), /devagar/);
  assert.match(refusal(good, 0, 0.3), /luz/);
});

test("a kept photo is replaced only by a clearly better one", () => {
  assert.ok(improves(0.5, undefined));
  assert.ok(!improves(0.52, 0.5));
  assert.ok(improves(0.6, 0.5));
});

test("a flat crop has no sharpness and a burnt one no exposure", () => {
  assert.equal(measure(new Uint8Array(64).fill(128), 8).sharpness, 0);
  assert.equal(measure(new Uint8Array(64).fill(255), 8).exposure, 0);
});
