"""MediaPipe on one photo: face points in pixels, head angles and expression."""

import math
import pathlib
from dataclasses import dataclass

import numpy as np

MODEL = pathlib.Path(__file__).resolve().parents[1] / "web/ui/vendor/face_landmarker.task"


@dataclass
class Face:
    points: np.ndarray  # [478,2] pixels
    yaw: float          # degrees, negative to the player's left
    pitch: float        # degrees, positive chin up
    blink: float
    mouth_open: float


class Detector:
    def __init__(self, model=MODEL):
        import mediapipe as mp
        from mediapipe.tasks.python import BaseOptions, vision

        self.mp = mp
        options = vision.FaceLandmarkerOptions(
            base_options=BaseOptions(model_asset_path=str(model)), num_faces=2,
            output_face_blendshapes=True, output_facial_transformation_matrixes=True)
        self.model = vision.FaceLandmarker.create_from_options(options)

    def __call__(self, rgb):
        """The single face in an RGB uint8 image, or None (no face, or two)."""
        image = self.mp.Image(image_format=self.mp.ImageFormat.SRGB, data=np.ascontiguousarray(rgb))
        found = self.model.detect(image)
        if len(found.face_landmarks) != 1:
            return None
        height, width = rgb.shape[:2]
        points = np.array([[p.x * width, p.y * height] for p in found.face_landmarks[0]])
        forward = found.facial_transformation_matrixes[0][:3, 2]
        forward = forward / np.linalg.norm(forward)
        shapes = {c.category_name: c.score for c in found.face_blendshapes[0]}
        return Face(points, -math.degrees(math.atan2(forward[0], forward[2])),
                    math.degrees(math.asin(forward[1])),
                    max(shapes["eyeBlinkLeft"], shapes["eyeBlinkRight"]), shapes["jawOpen"])
