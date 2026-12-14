import { FaceLandmarker, type FaceLandmarkerResult } from "@mediapipe/tasks-vision";
import { poseOf, type Face, type Pose } from "./pose.ts";

declare const VENDOR: string;
export type Reading = Face & Pose;

export function detector(): Promise<FaceLandmarker> {
  const fileset = {
    wasmLoaderPath: `${VENDOR}/vision_wasm_internal.js`,
    wasmBinaryPath: `${VENDOR}/vision_wasm_internal.wasm`,
  };
  return FaceLandmarker.createFromOptions(fileset, {
    baseOptions: { modelAssetPath: `${VENDOR}/face_landmarker.task` },
    runningMode: "VIDEO",
    numFaces: 2,
    outputFaceBlendshapes: true,
    outputFacialTransformationMatrixes: true,
  });
}

export function read(result: FaceLandmarkerResult): Reading {
  const points = result.faceLandmarks[0];
  const empty = { faces: 0, blink: 0, mouthOpen: 0, yaw: 0, pitch: 0, box: { x: 0, y: 0, width: 0, height: 0 } };
  if (!points) return empty;
  const xs = points.map((p) => p.x);
  const ys = points.map((p) => p.y);
  const x = Math.min(...xs);
  const y = Math.min(...ys);
  const shapes = new Map(result.faceBlendshapes[0]?.categories.map((c) => [c.categoryName, c.score]));
  return {
    faces: result.faceLandmarks.length,
    blink: Math.max(shapes.get("eyeBlinkLeft") ?? 0, shapes.get("eyeBlinkRight") ?? 0),
    mouthOpen: Math.max(shapes.get("jawOpen") ?? 0, ((shapes.get("mouthSmileLeft") ?? 0) + (shapes.get("mouthSmileRight") ?? 0)) / 2 - 0.2),
    box: { x, y, width: Math.max(...xs) - x, height: Math.max(...ys) - y },
    ...poseOf(result.facialTransformationMatrixes[0]!.data),
  };
}
