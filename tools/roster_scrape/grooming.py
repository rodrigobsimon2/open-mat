"""Suggest CAF colours and grooms from one photograph. MediaPipe's multiclass
segmenter separates hair from face skin (a beard counts as skin), and the iris
points of the face landmarker give the eye colour.

    curl -L -o analysis/cache/roster/models/selfie_multiclass_256x256.tflite \
      https://storage.googleapis.com/mediapipe-models/image_segmenter/selfie_multiclass_256x256/float32/latest/selfie_multiclass_256x256.tflite
"""
import cv2
import numpy as np
from scipy.ndimage import gaussian_filter

import mesh  # processor/, put on the path by faces.py
from photos import CACHE

MODEL = CACHE / "models/selfie_multiclass_256x256.tflite"
# A grid in units of outer eye span, with the midpoint between the eyes at zero.
TOP, BOTTOM, SIDE = -2.35, 1.65, 1.5
ROWS, COLS, FINE = 80, 60, 4
HAIR, FACE = 1, 3
# Cuts a silhouette can tell apart: straight cuts and fades, curls and afros. RivalBody
# refuses loose long hair, and braids, twists and dreads only differ in texture, so
# those are left to a line corrected by hand in review.tsv.
# The silhouette picks inside a family, and CLIP picks the family, because curls,
# braids and dreads differ from a straight cut in texture, not in outline. bald01 (16)
# is left out: thin short hair would fall to it. Loose long cuts (43-46) are out too.
CURLS = [26, 27, 52, 53, 54, *range(56, 64)]
STRAIGHT = [i for i in range(2, 41) if i != 16 and i not in CURLS]
GROWN = [41, 42, 47, 48, 50, 51]
BRAIDS = list(range(64, 73))
DREADS = [55, *range(73, 89)]
CUTS = STRAIGHT + CURLS + GROWN + BRAIDS + DREADS
SHAVED, BUZZ = 1, 2
LIGHT = np.array([0.3, 0.59, 0.11])


def ita(rgb):
    """Individual typology angle, the dermatology scale for skin tone, or None
    when the photo has no colour to read it from (black and white, blown out)."""
    lab = cv2.cvtColor(np.float32(rgb).reshape(1, 1, 3) / 255, cv2.COLOR_RGB2LAB)[0, 0]
    if np.hypot(lab[1], lab[2]) < 8 or lab[2] < 4 or not 15 < lab[0] < 92:
        return None
    return round(float(np.degrees(np.arctan2(lab[0] - 50, lab[2]))), 1)


def hair_colour(rgb):
    """Index of CafProfile.HAIR_COLORS for a median hair pixel."""
    r, g, b = rgb / 255
    light = float(rgb @ LIGHT)
    spread = (max(r, g, b) - min(r, g, b)) / max(r, g, b, 1e-3)
    if light < 50:
        return 1
    # Warm light reddens brown hair: only a strong, bright red counts. Pale hair
    # with no colour is bleached far more often than grey at a competitor's age.
    if r > 1.8 * b and g < 0.55 * r and spread > 0.6 and light > 80:
        return 5
    if light > 135:
        return 4
    return 3 if light > 85 else 2


# MediaPipe points where a beard grows, and bare skin to compare them with.
SKIN_POINTS = [50, 280, 117, 346]
MOUSTACHE = [164, 167, 393, 165, 391]
CHIN = [199, 175, 200, 208, 428]
SIDES = ([135, 138, 169, 172, 210, 214], [364, 367, 394, 397, 430, 434])
SOME, FULL = 0.24, 0.33


def beard_zones(rgb, points):
    """How much darker than the cheekbones the moustache, the chin and the jaw are. A shadow falls on one side
    of the jaw, a beard on both, so the lighter side speaks for the two."""
    span = np.linalg.norm(points[33] - points[263])

    def light(indices):
        reach = max(1, int(0.045 * span))
        y, x = np.mgrid[-reach:reach + 1, -reach:reach + 1]
        v = (points[indices, 1, None, None] + y).astype(int).clip(0, rgb.shape[0] - 1)
        u = (points[indices, 0, None, None] + x).astype(int).clip(0, rgb.shape[1] - 1)
        return float(np.median(rgb[v, u] @ LIGHT))

    skin = max(light(SKIN_POINTS), 1.0)
    moustache, chin = (1 - light(zone) / skin for zone in (MOUSTACHE, CHIN))
    sides = min(1 - light(side) / skin for side in SIDES)
    return [round(float(v), 2) for v in (moustache, chin, sides)]


def beard_choice(said, zones):
    """CLIP says what kind of beard, the zones say how dark the skin there is. The
    game's stubble already reads as a beard, so a doubtful face stays shaved."""
    moustache, chin, sides = zones
    dark = sum(zone > 0.35 for zone in zones)
    heavy = said["full"] + said["long"]
    if heavy >= 0.7 and dark >= 2:
        return 5 if said["long"] > 0.5 else 4 if sides > 0.5 else 6
    if said["goatee"] >= 0.7 and chin > 0.35:
        return 3
    if said["moustache"] >= 0.6 and moustache > 0.45:
        return 2
    if heavy >= 0.45 or said["stubble"] >= 0.3 or (dark >= 2 and said["clean"] < 0.15):
        return 1
    return 0


def hair_family(said, covered):
    if said["shaved"] >= 0.5 or covered < 0.25:
        return []
    if said["dreads"] >= 0.55:
        return DREADS
    if said["braids"] >= 0.55:
        return BRAIDS
    if said["long"] >= 0.4:
        return GROWN
    return CURLS if said["curly"] + said["afro"] >= 0.55 else STRAIGHT


def eye_colour(rgb, points):
    """A key of CafProfile.EYE_NAMES, or "" when the irises are too small to read."""
    pixels = []
    for centre, ring in ((468, [469, 470, 471, 472]), (473, [474, 475, 476, 477])):
        radius = np.linalg.norm(points[ring] - points[centre], axis=1).mean()
        if radius < 3.5:
            continue
        reach = int(radius)
        y, x = np.mgrid[-reach:reach + 1, -reach:reach + 1]
        far = np.hypot(x, y) / radius
        # The sides of the iris: away from the pupil, the lids and the lashes.
        keep = (far > 0.5) & (far < 0.9) & (np.abs(y) < 0.45 * radius)
        v = (points[centre][1] + y[keep]).astype(int).clip(0, rgb.shape[0] - 1)
        u = (points[centre][0] + x[keep]).astype(int).clip(0, rgb.shape[1] - 1)
        pixels.append(rgb[v, u])
    if not pixels:
        return ""
    pixels = np.vstack(pixels).astype(float)
    light = pixels @ LIGHT
    r, g, b = np.median(pixels[light <= np.percentile(light, 85)], axis=0)
    value = max(r, g, b) / 255
    spread = (max(r, g, b) - min(r, g, b)) / max(r, g, b, 1.0)
    if value < 0.28:
        return "brown"
    if b > 1.08 * r and spread > 0.1:
        return "blue"
    if spread < 0.12 and value > 0.4:
        return "grey"
    if g > 1.04 * r and g >= b:
        return "green"
    if value > 0.5 and r > g > b and spread < 0.55:
        return "brownlight"
    return "brown"


class Segmenter:
    def __init__(self):
        import mediapipe as mp
        from mediapipe.tasks.python import BaseOptions, vision

        self.mp = mp
        self.model = vision.ImageSegmenter.create_from_options(vision.ImageSegmenterOptions(
            base_options=BaseOptions(model_asset_path=str(MODEL)), output_category_mask=True))

    def __call__(self, rgb):
        image = self.mp.Image(image_format=self.mp.ImageFormat.SRGB, data=np.ascontiguousarray(rgb))
        return self.model.segment(image).category_mask.numpy_view().reshape(rgb.shape[:2]).copy()


class Grooms:
    def __init__(self, ids, anchors, indices):
        eyes = anchors[np.isin(indices, [33, 263]), :2]
        origin = eyes.mean(axis=0)
        span = np.linalg.norm(eyes[0] - eyes[1])
        self.segment = Segmenter()
        self.read = Reader()
        rows = TOP + (np.arange(ROWS) + 0.5) * (BOTTOM - TOP) / ROWS
        cols = -SIDE + (np.arange(COLS) + 0.5) * 2 * SIDE / COLS
        self.y, self.x = np.meshgrid(rows, cols, indexing="ij")
        self.library = {"hair": {}}
        for name, index in ids.items():
            kind = name.split("_")[0]
            if kind != "hair" or index not in CUTS:
                continue
            xyz = np.fromfile(CACHE / (name + ".f32"), "<f4").reshape(-1, 3)
            # Strands are in the game's frame and the anchors in the fitting one.
            # Ignore strands behind the skull in the central part of the face.
            xy = (((xyz - mesh.CENTRE) * mesh.FLIP)[:, :2] - origin) / span
            visible = (xyz[:, 2] > .072) | (np.abs(xy[:, 0]) > .74) | (xy[:, 1] < -.94)
            counts, _, _ = np.histogram2d(*xy[visible, ::-1].T, bins=(ROWS, COLS),
                                         range=((TOP, BOTTOM), (-SIDE, SIDE)))
            self.library[kind][index] = gaussian_filter(np.minimum(counts, 1), 1)

    def patch(self, rgb, points):
        """The photo resampled on the grid, eyes level: [ROWS*FINE, COLS*FINE, 3] and its validity."""
        across = points[263] - points[33]
        down = np.array([-across[1], across[0]])
        step_x, step_y = 2 * SIDE / (COLS * FINE), (BOTTOM - TOP) / (ROWS * FINE)
        origin = (points[33] + points[263]) / 2 + (-SIDE + step_x / 2) * across + (TOP + step_y / 2) * down
        matrix = np.column_stack((across * step_x, down * step_y, origin))
        size = (COLS * FINE, ROWS * FINE)
        flags = cv2.INTER_LINEAR | cv2.WARP_INVERSE_MAP
        image = cv2.warpAffine(rgb, matrix, size, flags=flags, borderMode=cv2.BORDER_REPLICATE)
        valid = cv2.warpAffine(np.ones(rgb.shape[:2], np.uint8), matrix, size, flags=flags)
        return image, valid > 0

    def suggest(self, rgb, points):
        image, valid = self.patch(rgb, points)
        classes = self.segment(image)

        def coarse(values):
            return values.reshape(ROWS, FINE, COLS, FINE, -1).mean(axis=(1, 3)).squeeze()

        x, y = self.x, self.y
        inside = coarse(valid.astype(float)) > 0.9
        hair = coarse((classes == HAIR).astype(float))
        face = coarse((classes == FACE).astype(float))
        colour = coarse(image.astype(float))
        light = colour @ LIGHT
        cheeks = (np.abs(x) > .24) & (np.abs(x) < .5) & (y > .14) & (y < .38)
        skin_cells = cheeks & (face > 0.9) if (cheeks & (face > 0.9)).sum() >= 6 else cheeks
        skin = np.median(colour[skin_cells], axis=0)
        height, width = image.shape[:2]
        said = self.read(image[int(.18 * height):int(.92 * height), int(.12 * width):int(.88 * width)])
        result = {"ita": ita(skin), "eyes": eye_colour(rgb, points), "said": said}
        # The face itself says nothing about the cut, and the shoulders belong to the clothes.
        around = inside & (y < .9) & ~((np.abs(x) < .62) & (y > -.45))
        dark = np.clip((skin @ LIGHT - light) / max(1, .55 * skin @ LIGHT), 0, 1)
        # The segmenter calls a buzz cut skin: a scalp darker than the cheeks is hair.
        scalp = np.where((y < -.6) & (face > .5), dark, 0)
        seen = np.maximum(hair, scalp)
        # Thin short hair never overlaps a library cut cell by cell, and the empty
        # mask would win: first ask whether the scalp has hair at all.
        cap = around & (self.library["hair"][BUZZ] > .3)
        covered = float((seen[cap] > .4).mean()) if cap.any() else 0.0
        result["hair_cover"] = round(covered, 2)
        family = hair_family(said["hair"], covered)
        result["hair_style"] = self.nearest(seen, around, family) if family else SHAVED
        crown = (classes == HAIR) & valid & (np.repeat(np.repeat(y, FINE, 0), FINE, 1) < -.3)
        result["hair_color"] = hair_colour(np.median(image[crown], axis=0)) if crown.sum() > 150 else 1
        result["beard_dark"] = beard_zones(rgb, points)
        result["beard"] = beard_choice(said["beard"], result["beard_dark"])
        return result, image

    def nearest(self, seen, region, family):
        masks = self.library["hair"]
        return int(min(family, key=lambda index: np.sum((masks[index][region] - seen[region]) ** 2)))


CLIP = CACHE / "models/clip"  # Xenova/clip-vit-base-patch16 on Hugging Face: onnx/vision_model.onnx,
#                               onnx/text_model.onnx and tokenizer.json
# What a silhouette and a brightness cannot say. One answer per question; answers
# that share a key add up.
QUESTIONS = {
    "beard": [("clean", "a clean-shaven man with no facial hair"), ("stubble", "a man with light stubble"),
              ("moustache", "a man with a moustache and a shaved chin"), ("goatee", "a man with a goatee"),
              ("full", "a man with a full beard"), ("long", "a man with a long bushy beard")],
    "hair": [("shaved", "a bald man with a shaved head"), ("buzz", "a man with a buzz cut"),
             ("short", "a man with short straight hair"), ("curly", "a man with short curly hair"),
             ("afro", "a man with an afro"), ("braids", "a man with braids or cornrows"),
             ("dreads", "a man with dreadlocks"), ("long", "a man with long hair")],
    "origin": [("african", "a Black man"), ("asian", "an East Asian man"), ("other", "a white man"),
               ("other", "a Latino man"), ("other", "a Middle Eastern man")],
}


class Reader:
    """CLIP zero-shot on a face crop: {"beard": {"clean": 0.7, ...}, ...}."""

    def __init__(self):
        import onnxruntime
        from tokenizers import Tokenizer

        self.vision = onnxruntime.InferenceSession(str(CLIP / "vision_model.onnx"))
        text = onnxruntime.InferenceSession(str(CLIP / "text_model.onnx"))
        tokens = Tokenizer.from_file(str(CLIP / "tokenizer.json")).compile()
        self.texts = {}
        for question, answers in QUESTIONS.items():
            ids = np.full((len(answers), 77), 49407, np.int64)  # padded with the end token
            for row, (_, words) in enumerate(answers):
                found = tokens.encode("a photo of the face of " + words).ids[:77]
                ids[row, :len(found)] = found
            feeds = {"input_ids": ids, "attention_mask": np.ones_like(ids)}
            wanted = {entry.name for entry in text.get_inputs()}
            vectors = text.run(["text_embeds"], {k: v for k, v in feeds.items() if k in wanted})[0]
            self.texts[question] = vectors / np.linalg.norm(vectors, axis=1, keepdims=True)

    def __call__(self, image):
        pixels = cv2.resize(image, (224, 224), interpolation=cv2.INTER_CUBIC) / 255.0
        pixels = (pixels - [0.4815, 0.4578, 0.4082]) / [0.2686, 0.2613, 0.2758]
        seen = self.vision.run(["image_embeds"], {"pixel_values": pixels.transpose(2, 0, 1)[None].astype(np.float32)})[0][0]
        seen /= np.linalg.norm(seen)
        out = {}
        for question, answers in QUESTIONS.items():
            scores = np.exp(100 * (self.texts[question] @ seen))
            scores /= scores.sum()
            out[question] = {}
            for (key, _), score in zip(answers, scores):
                out[question][key] = round(out[question].get(key, 0) + float(score), 2)
        return out
