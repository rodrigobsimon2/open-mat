// Which photo each head angle is worth (plan v4, sections 2 and 6). Pure: no
// camera and no DOM. Yaw is negative to the player's left, pitch positive with
// the chin up, both in degrees from the neutral pose fixed at the centre shot.

export interface Target { index: number; yaw: number; pitch: number; stage: Stage }
export type Stage = "center" | "left" | "right" | "up" | "down";
export interface Pose { yaw: number; pitch: number }

export const STAGES: Stage[] = ["center", "left", "right", "up", "down"];
const STEPS = [1, 2, 3, 4, 5, 6, 7, 8];

export const TARGETS: Target[] = [
  { index: 0, yaw: 0, pitch: 0, stage: "center" },
  ...STEPS.map((i) => ({ index: i, yaw: (-i * 45) / 8, pitch: 0, stage: "left" as Stage })),
  ...STEPS.map((i) => ({ index: 8 + i, yaw: (i * 45) / 8, pitch: 0, stage: "right" as Stage })),
  { index: 17, yaw: 0, pitch: -20, stage: "down" },
  { index: 18, yaw: 0, pitch: -10, stage: "down" },
  { index: 19, yaw: 0, pitch: 10, stage: "up" },
  { index: 20, yaw: 0, pitch: 20, stage: "up" },
];

// The optional still photos, indices 21 to 25.
export const STILLS = [0, -25, -45, 25, 45].map((yaw, i) => ({ index: 21 + i, yaw, pitch: 0 }));

const TOLERANCE = 4;
const OFF_AXIS = 10;
const HYSTERESIS = 0.05;

/** The target of this stage that the pose serves, or null. A missing angle
 * within tolerance wins over a nearer one that already has its photo. */
export function match(pose: Pose, stage: Stage, has: (index: number) => boolean = () => false): Target | null {
  let best: Target | null = null;
  let distance = Infinity;
  for (const target of TARGETS) {
    if (target.stage !== stage) continue;
    const vertical = stage === "up" || stage === "down";
    const along = Math.abs(vertical ? pose.pitch - target.pitch : pose.yaw - target.yaw);
    const across = Math.abs(vertical ? pose.yaw - target.yaw : pose.pitch - target.pitch);
    const cost = along + (has(target.index) ? TOLERANCE : 0);
    if (along <= TOLERANCE && across <= OFF_AXIS && cost < distance) {
      best = target;
      distance = cost;
    }
  }
  return best;
}

export function quality(sharpness: number, exposure: number, stability: number): number {
  return 0.5 * sharpness + 0.3 * exposure + 0.2 * stability;
}

/** A new frame replaces the kept one only when it is clearly better. */
export function improves(found: number, kept: number | undefined): boolean {
  return kept === undefined || found > kept + HYSTERESIS;
}

export function filled(stage: Stage, has: (index: number) => boolean): boolean {
  return TARGETS.every((target) => target.stage !== stage || has(target.index));
}

/** The first stage still missing a photo, or null when all 21 are there. */
export function nextStage(has: (index: number) => boolean): Stage | null {
  return STAGES.find((stage) => !filled(stage, has)) ?? null;
}

/** Yaw and pitch from MediaPipe's column-major 4x4 face transform. The third
 * column is where the face looks: turning to the player's left moves it to the
 * right of the unmirrored image. */
export function poseOf(matrix: ArrayLike<number>): Pose {
  const x = matrix[8]!;
  const y = matrix[9]!;
  const z = matrix[10]!;
  const length = Math.hypot(x, y, z) || 1;
  return {
    yaw: -Math.atan2(x, z) * (180 / Math.PI),
    pitch: Math.asin(Math.max(-1, Math.min(1, y / length))) * (180 / Math.PI),
  };
}

export interface Face {
  faces: number;
  blink: number;
  mouthOpen: number;
  box: { x: number; y: number; width: number; height: number };
}

/** Why a frame cannot be used, as the instruction to show; "" when it can. */
export function refusal(face: Face, speed: number, exposure: number): string {
  if (face.faces === 0) return "Encaixe o rosto no oval.";
  if (face.faces > 1) return "Só uma pessoa pode aparecer.";
  const { x, y, width, height } = face.box;
  if (x < 0 || y < 0 || x + width > 1 || y + height > 1) return "Centralize o rosto no quadro.";
  if (Math.max(width, height) < 0.3) return "Aproxime um pouco o celular.";
  if (face.blink > 0.5) return "Mantenha os olhos abertos.";
  if (face.mouthOpen > 0.3) return "Relaxe a boca, sem sorrir.";
  if (exposure < 0.7) return "Procure uma luz uniforme de frente.";
  if (speed > 40) return "Mais devagar.";
  return "";
}

/** Sharpness (0..1) and exposure (0..1) of a square grey crop. */
export function measure(grey: Uint8Array | Uint8ClampedArray, size: number): { sharpness: number; exposure: number } {
  let sum = 0;
  let squares = 0;
  let clipped = 0;
  for (let y = 1; y < size - 1; y++) {
    for (let x = 1; x < size - 1; x++) {
      const i = y * size + x;
      const value = grey[i]!;
      const laplacian = 4 * value - grey[i - 1]! - grey[i + 1]! - grey[i - size]! - grey[i + size]!;
      sum += laplacian;
      squares += laplacian * laplacian;
      if (value > 250 || value < 8) clipped++;
    }
  }
  const count = (size - 2) * (size - 2);
  const variance = squares / count - (sum / count) ** 2;
  return { sharpness: variance / (variance + 120), exposure: 1 - clipped / count };
}
