"""Local fit. Run with .venv-face/bin/python tools/roster_scrape/faces.py after
photos.py and export_roster_presets.gd, then apply_faces.py.

    faces.py --calibrate SHEET.png   skin tone of every preset and shade, measured on
                                     the game's own render (roster_sheet.gd ... calibration)
    faces.py                         fit every photo, write fits.json, review.tsv and
                                     crops/<id>.png for the side by side sheet

The head is fitted to all 468 points of MediaPipe's face mesh, each tied to a
triangle of the game's head on the neutral front render.
"""
import csv
import json
from collections import Counter
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageOps
from scipy.optimize import least_squares
from scipy.sparse import coo_matrix
from scipy.spatial import cKDTree
from scipy.spatial.transform import Rotation

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "processor"))
import anchors
import detect
import eos_fit
import face_core
import mesh
import residual_mesh
from grooming import Grooms, beard_choice, ita
from photos import CACHE, neutral_photos, photo_url, replace_shapes

HEAD = ROOT / "processor/head/mesh"
SPAN = 130.0  # processor/fit.py normalises the distance between outer eye corners
PULL = 90.0
LIMIT = 10.0  # px of RMS at SPAN before a fit is refused
DIM = 10.0  # ITA a competition photo loses to the even light of the game's render (my calibration)
UNREAD_TONE = 35.0
YEAR, OLDER = 2026, 35  # the middle-aged skins are for athletes of 35 or more
# Face presets by the skin HumanLooks.TABLE paints them with: (young, middle-aged).
HEADS = {"african": ([1, 5], [8]), "asian": ([2, 6], [10]), "other": ([0, 7, 9, 11], [3])}


BROWN = 15.0  # ITA of the brown shade on a light skin


def origin(rows, tone):
    """Family of base heads and the tone to paint, from CLIP's reading over all his
    photos. The African skins start very dark (ITA -25 and below), so a lighter Black
    athlete keeps a light skin painted brown instead of the African head."""
    said = {key: float(np.mean([row["suggestion"]["said"]["origin"][key] for row in rows])) for key in HEADS}
    if said["african"] >= 0.2 and tone < 0:
        return "african", tone
    if said["african"] >= 0.5:
        return "other", min(tone, BROWN)
    return ("asian" if said["asian"] >= 0.5 else "other"), tone  # ITA assumed when no photo of his has colour: the MEDIUM shade
CELL = (192, 224)  # godot/tools/roster_sheet.gd
# A smile moves the lips, not the skull: they count for little.
LIPS = [0, 13, 14, 17, 37, 39, 40, 61, 78, 80, 81, 82, 84, 87, 88, 91, 95, 146, 178, 181, 185, 191,
        267, 269, 270, 291, 308, 310, 311, 312, 314, 317, 318, 321, 324, 375, 402, 405, 409, 415]


def dense(model, table, detector):
    """Every MediaPipe face point on a triangle of the head: anchors.py with all 468."""
    path = CACHE / "dense.npz"
    if path.exists():
        saved = np.load(path)
        if str(saved["mesh_version"]) == model.version:
            return saved
    frontal = np.asarray(Image.open(ROOT / "processor/models/front/0000.png").convert("RGB"))
    face = detector(frontal)
    camera = anchors.render_camera(frontal.shape[1], frontal.shape[0])
    projected, z = face_core.projetar(model.base, np.r_[0, 0, 0, 0, 0, anchors.DISTANCE_M], camera)
    hits = [(i, anchors.cast(face.points[i], projected, z, model.triangles)) for i in range(468)]
    points = np.array([i for i, hit in hits if hit])
    corners = np.array([model.triangles[hit[0]] for _, hit in hits if hit])
    shares = np.array([hit[1] for _, hit in hits if hit])
    # The render must be of this very mesh: the reviewed sparse table has to agree.
    mine = np.einsum("ij,ijk->ik", shares, model.base[corners])[[list(points).index(p) for p in table["points"]]]
    theirs = np.einsum("ij,ijk->ik", table["shares"], model.base[table["corners"]])
    if np.abs(mine - theirs).max() > 0.004:
        raise ValueError("processor/models/front/0000.png is not a render of this head")
    np.savez(path, mesh_version=model.version, points=points, corners=corners, shares=shares)
    return np.load(path)


def candidates():
    neutral = neutral_photos()
    for athlete, path in neutral.items():
        yield athlete, path, 0.0
    for athlete, path, rank in found_photos():
        if athlete not in neutral:
            yield athlete, path, rank


def found_photos():
    inbox = CACHE / "inbox.tsv"
    if inbox.exists():
        with inbox.open() as source:
            for key, file, confidence, _ in csv.reader(source, delimiter="\t"):
                if confidence in ("alta", "média"):
                    yield key, CACHE / "photos/inbox" / Path(file).name, float(confidence != "alta")
    for line in (CACHE / "profiles.tsv").read_text().splitlines():
        athlete, page = line.split("\t")
        site = page.split("/")[0]
        url = photo_url(site, (CACHE / page).read_text(errors="replace"))
        if url:
            path = CACHE / "photos" / site / Path(url).name
            if path.exists():
                yield athlete, path, 0.0

    manifest = CACHE / "extra.tsv"
    if manifest.exists():
        names = json.loads((CACHE / "presets.json").read_text())["names"]
        with manifest.open() as source:
            for key, name, file, _ in csv.reader(source, delimiter="\t"):
                path = CACHE / "photos/extra" / Path(file).name
                if names.get(key) == name and path.is_file():
                    yield key, path, 0.5


def quality(face, width, height):
    if face is None:
        return "no single face"
    if abs(face.yaw) > 30 or abs(face.pitch) > 27:
        return "angle"
    if face.mouth_open > 0.38 or face.blink > 0.75:
        return "expression"
    if np.linalg.norm(face.points[33] - face.points[263]) < 32:
        return "resolution"
    if (face.points < 0).any() or (face.points >= [width, height]).any():
        return "cropped"
    return ""


class Heads:
    def __init__(self, data, detector):
        model = mesh.load(HEAD)
        table = np.load(HEAD / "anchors.npz")
        if model.version != data["version"] or model.version != str(table["mesh_version"]):
            raise ValueError("head and anchor versions differ")
        self.ibug, self.few = table["ibug"], table["points"]
        table = dense(model, table, detector)
        self.points = table["points"]
        self.sparse = np.array([list(self.points).index(p) for p in self.few])
        # Same total pull as the 50 points the regularisation was tuned for.
        self.even = np.sqrt(50 / len(self.points))
        self.weights = np.where(np.isin(self.points, LIPS), 0.3, 1.0) * self.even
        # The 50 fixed anchors miss the entire jaw slider. Compare silhouettes
        # along outward normals, letting the supporting vertex change with pose.
        _, y, z = (model.base * mesh.FLIP + mesh.CENTRE).T
        self.rim = np.where((y > 1.54) & (y < 1.665) & (z > .055))[0]
        angles = np.deg2rad([25, 35, 45, 55, 65, 75])
        right = np.column_stack((np.cos(angles), np.sin(angles)))
        self.normals = np.vstack((right, right * [-1, 1])).T
        self.corners, self.shares = table["corners"], table["shares"]
        self.base = self.vertices("base")
        self.presets = [self.vertices(f"preset_{i:02}") for i in range(len(data["presets"]))]
        self.names = [name[5:-4] for name in model.morphs]
        self.sign = np.array([1 if name.endswith("_pos") else -1 for name in model.morphs])
        self.sliders = [s for s in data["sliders"] if s in self.names]
        self.offsets = np.array([[preset.get(k, 0) for k in self.names] for preset in data["presets"]])
        self.axes = np.equal.outer(self.sliders, self.names).astype(float)
        self.deltas = np.array([self.sample(d) for d in model.deltas])

    def sample(self, vertices):
        anchors = np.einsum("ij,ijk->ik", self.shares, vertices[self.corners])
        return np.vstack((anchors, vertices[self.rim]))

    def vertices(self, name):
        raw = np.fromfile(CACHE / (name + ".f32"), "<f4").reshape(-1, 3)
        return self.sample((raw - mesh.CENTRE) * mesh.FLIP)

    def proportions(self, points):
        # A smile moves 20 lip anchors together. Give independent facial
        # proportions a vote in preset selection as well as raw point error.
        p = dict(zip(self.points, points))
        def length(a, b):
            return np.linalg.norm(p[a] - p[b])
        return np.array([length(168, 152), length(2, 152), length(168, 2),
                         length(98, 327), length(133, 362), length(61, 291),
                         length(105, 158) + length(334, 385)]) / length(33, 263)

    def pose(self, eos, points, size):
        height, width = size
        vertices, expression = eos.fit(points, width, height)
        aligned = eos_fit.similar(eos.points(vertices, self.ibug), self.base[self.sparse])
        focal = 1.1 * max(width, height)
        found = eos_fit.solve_pose(aligned, points[self.few], (focal, focal, width/2, height/2))
        return found[0][:3] if found else None

    def fit(self, athlete, points, population, rotation, family):
        span = np.linalg.norm(points[33] - points[263])
        target = points[self.points]
        centre = target.mean(axis=0)
        target = (target - centre) * SPAN / span
        outline = (points[eos_fit.IBUG[:17]] - centre) * SPAN / span
        support = (outline @ self.normals).max(axis=0)
        build = self.vertices(athlete) - self.base

        def residual(x, index):
            # Assume a portrait distance of 1.1 m. A single image cannot
            # distinguish focal length from distance. Centre both sets.
            weights = np.clip((self.offsets[index] + x[4:] @ self.axes) * self.sign, 0, 1)
            vertices = self.presets[index] + build + np.einsum("i,ijk->jk", weights, self.deltas)
            rotated = Rotation.from_rotvec(x[:3]).apply(vertices)
            projected = rotated[:, :2] * np.exp(x[3]) / (1 + rotated[:, 2:] / 1.1)
            projected -= projected[:len(target)].mean(axis=0)
            rim = projected[len(target):] @ self.normals
            return np.concatenate((((projected[:len(target)] - target) * self.weights[:, None]).ravel(),
                                   1.25 * (rim.max(axis=0) - support),
                                   18 * (x[:3] - rotation), np.sqrt(PULL) * x[4:]))

        start = np.zeros(4 + len(self.sliders))
        start[:3] = rotation.clip(-.49, .49)
        start[3] = np.log(1400)
        bounds = np.array([0.5, 0.5, 0.7, 10] + [1] * len(self.sliders))
        # Select by the unmodified preset before fitting the sliders.
        def pose_only(pose, index):
            return residual(np.concatenate((pose, start[4:])), index)

        fits = [least_squares(pose_only, start[:4], args=(i,), bounds=(-bounds[:4], bounds[:4]),
                              max_nfev=12) for i in range(len(self.presets))]
        # A tint multiplies the preset texture and cannot lighten a dark
        # albedo enough for a pale reference. Keep both texture ranges.
        # Compare relative proportions within each population. The generic
        # game heads have a narrower range of shapes than actual photographs.
        def standardize(values):
            return (values - values.mean(axis=0)) / np.maximum(values.std(axis=0), 1e-4)

        reference = np.array([self.proportions(self.presets[i] + build +
                              np.einsum("i,ijk->jk", np.clip(self.offsets[i] * self.sign, 0, 1),
                                        self.deltas)) for i in range(len(fits))])
        observed = (self.proportions(target) - population.mean(axis=0)) / np.maximum(population.std(axis=0), 1e-4)
        distance = np.mean((standardize(reference) - observed.clip(-2, 2)) ** 2, axis=1)
        def score(i):
            return np.sqrt(2 * fits[i].cost / len(target)) / self.even + 0.8 * distance[i]

        return [self.result(min(family, key=score), fits, residual, target.size, bounds)]

    def result(self, index, fits, residual, size, bounds):
        start = np.concatenate((fits[index].x, np.zeros(len(self.sliders))))
        values = least_squares(residual, start, args=(index,), bounds=(-bounds, bounds),
                               max_nfev=20).x
        values[4:] = values[4:].round(3)
        errors = residual(values, index)[:size].reshape(-1, 2) / self.weights[:, None]
        rms = float(np.sqrt((errors ** 2).sum(axis=1).mean()))
        shape = {key: float(v) for key, v in zip(self.sliders, values[4:]) if v}
        return {"face": index, "shape": shape, "rms": round(rms, 2)}


def calibrate(sheet, detector, grooms):
    """Skin tone (ITA) of each preset and shade as the game itself draws them."""
    image = np.asarray(Image.open(sheet).convert("RGB"))
    table = []
    for preset in range(image.shape[0] // CELL[1]):
        tones = []
        for shade in range(6):
            tile = Image.fromarray(image[preset * CELL[1]:(preset + 1) * CELL[1] - 26,
                                         shade * CELL[0]:(shade + 1) * CELL[0]])
            tile = np.asarray(tile.resize((tile.width * 3, tile.height * 3), Image.LANCZOS))
            face = detector(tile)
            if face is None:
                raise ValueError(f"no face in the tile of preset {preset}, shade {shade}")
            tones.append(grooms.suggest(tile, face.points)[0]["ita"])
        table.append(tones)
        print(preset, tones, flush=True)
    (CACHE / "calibration.json").write_text(json.dumps(table))


def opened(path, boxes):
    try:
        with Image.open(path) as image:
            if image.width * image.height > 20000000:
                return None
            if path.name in boxes:
                image = image.crop(tuple(boxes[path.name]))
            return np.asarray(ImageOps.exif_transpose(image).convert("RGB"))
    except (OSError, ValueError, Image.DecompressionBombError):
        return None


def found(detector, rgb):
    face = detector(rgb)
    if face is not None:
        return face
    # Wide podium shots can defeat the detector: look again at the centre.
    height, width = rgb.shape[:2]
    for fraction in (.65, .42, .28):
        side = round(min(height, width) * fraction)
        left = (width - side) // 2
        face = detector(rgb[:side, left:left+side])
        if face is not None:
            face.points[:, 0] += left
            return face
    return None


MICA = CACHE / "mica"  # in: the photos it reads; out: one folder a photo, from MICA's demo.py
SHAPES = ROOT / "godot/assets/career/faces"  # <id>.bin, the FaceResidual of each athlete
CEILING_M = 0.006  # eyebrows and lashes are separate pieces and do not follow the skin
GAIN = 3.0  # MICA leans to the average head; how much of the difference the sliders show (my calibration)


def mica_photos():
    """Write every photo the fit accepted as MICA's input, <id>__<n>.jpg.
    Then, in the MICA checkout: python demo.py -i <cache>/mica/in -o <cache>/mica/out -a <cache>/mica/arc"""
    crops = CACHE / "crops.json"
    boxes = json.loads(crops.read_text()) if crops.exists() else {}
    (MICA / "in").mkdir(parents=True, exist_ok=True)
    for athlete, rows in json.loads((CACHE / "fits.json").read_text()).items():
        for index, row in enumerate(r for r in rows if r["reason"] in ("", "fit")):
            rgb = opened(CACHE / row["photo"], boxes)
            if rgb is not None:
                Image.fromarray(rgb).save(MICA / "in" / f"{athlete}__{index}.jpg", quality=95)


def evened(triangles, count):
    """A pass that draws each vertex half way to the mean of its neighbours."""
    pairs = np.vstack([triangles[:, [0, 1]], triangles[:, [1, 2]], triangles[:, [2, 0]]])
    pairs = np.unique(np.vstack([pairs, pairs[:, ::-1]]), axis=0)
    near = coo_matrix((np.ones(len(pairs)), pairs.T), shape=(count, count)).tocsr()
    near = near.multiply(1 / np.maximum(near.sum(axis=1), 1)).tocsr()
    return lambda values: 0.5 * values + 0.5 * (near @ values)


def carried(sliders):
    """The head MICA rebuilt for each athlete (FLAME, metres, the median of his photos)
    on the game's head, as the Face Scan carries a scan: the average athlete is laid on
    the base head through the iBUG anchors, each vertex takes the displacement of the
    nearest FLAME vertex, the MakeHuman morphs are fitted to that field in 3D, and what
    no slider reproduces is kept a vertex (FaceResidual).
    ({athlete: {slider: value}}, {athlete: OMF1 bytes})"""
    found = {}
    for folder in sorted((MICA / "out").iterdir()):
        vertices = np.array([line.split()[1:4] for line in open(folder / "mesh.obj") if line.startswith("v ")], float)
        found.setdefault(folder.name.split("__")[0], []).append((vertices / 1000, np.load(folder / "kpt68.npy")[0] / 1000))
    people = sorted(found)
    heads = np.array([np.median([v for v, _ in found[p]], axis=0) for p in people])
    mean = heads.mean(axis=0)
    marks = np.mean([np.median([k for _, k in found[p]], axis=0) for p in people], axis=0)
    head, table = mesh.load(HEAD), np.load(HEAD / "anchors.npz")
    held = np.einsum("ij,ijk->ik", table["shares"], head.base[table["corners"]])
    # The two heads are not the same shape: a stretch an axis, not only a turn and a scale.
    lay = np.linalg.lstsq(np.c_[marks[table["ibug"] - 1], np.ones(len(held))], held, rcond=None)[0]
    distance, near = cKDTree(np.c_[mean, np.ones(len(mean))] @ lay).query(head.base)
    face = np.where(distance < 0.004)[0]
    names = [name[5:-4] for name in head.morphs]
    side = np.array([1 if name.endswith("_pos") else -1 for name in head.morphs])
    axes = np.equal.outer(sliders, names).astype(float)
    first, welded = residual_mesh.weld(head.base)
    even = evened(welded[head.triangles], len(first))
    # Nothing moves where the two heads do not meet, nor on the eyelids (the eyeball).
    lids = held[np.isin(table["ibug"], list(residual_mesh.EYE_IBUG))]
    lid = np.linalg.norm(head.base[first][:, None] - lids[None], axis=2).min(axis=1)
    soft = (np.clip((0.006 - distance[first]) / 0.003, 0, 1) * np.clip(lid / residual_mesh.LID_M - 1, 0, 1))[:, None]
    shapes, fine = {}, {}
    for athlete, vertices in zip(people, heads):
        field = GAIN * ((vertices - mean)[near] @ lay[:3])

        def mixed(x):
            return np.clip((x @ axes) * side, 0, 1)

        def miss(x):
            return np.concatenate(((np.einsum("i,ijk->jk", mixed(x), head.deltas[:, face]) - field[face]).ravel() * 1000, 0.3 * x))

        fit = least_squares(miss, np.zeros(len(sliders)), bounds=(-1, 1)).x
        shapes[athlete] = {key: round(float(v), 3) for key, v in zip(sliders, fit) if abs(v) >= 0.02}
        made = np.einsum("i,ijk->jk", mixed(fit), head.deltas)
        rest = even(even(even((field - made)[first] * soft))) * soft
        rest *= np.minimum(1, CEILING_M / np.maximum(np.linalg.norm(rest, axis=1), 1e-9))[:, None]
        rest = rest[welded]
        for _ in range(4):
            if not residual_mesh.flips(head.base + made, rest, head.triangles):
                break
            rest *= 0.5
        fine[athlete] = residual_mesh.encode(rest * mesh.FLIP, head.surface)[0]
    return shapes, fine


def review(report, patches):
    """One line per athlete for apply_faces.py, from his best photo, and its crop."""
    excluded = CACHE / "excluded.tsv"
    skipped = {line.split("\t")[0] for line in excluded.read_text().splitlines()} if excluded.exists() else set()
    (CACHE / "crops").mkdir(exist_ok=True)
    lines = []
    for key, rows in report.items():
        good = [row for row in rows if not row["reason"]]
        if key in skipped or not good:
            continue
        row = max(good, key=lambda r: min(r["span"], 160) / 160 - r["turn"] / 40
                  - min(o["rms"] for o in r["options"]) / 20 - r["rank"])
        # Light or dark base texture: the one whose shades reach his tone.
        options = row["options"]
        tone = min(range(len(options)), key=lambda i: (round(options[i]["skin_error"] / 4), options[i]["rms"]))
        look = row["suggestion"]
        name = Path(row["photo"]).name
        # Colours do not change between his photos, so they vote; the cut is this photo's.
        eyes = Counter(r["suggestion"]["eyes"] for r in good if r["suggestion"]["eyes"]).most_common(1)
        hair = Counter(r["suggestion"]["hair_color"] for r in good).most_common(1)[0][0]
        # Hair and beard share one colour in the game: bleached hair on a brown skin
        # would give a blond beard, so the beard goes.
        beard = beard_choice(look["said"]["beard"], look["beard_dark"])
        # Blond hair on a brown skin is bleached: the beard keeps its own black.
        beard_colour = 1 if hair == 4 and row["tone"] < 25 else 0
        lines.append(f'{key} {name} {tone * 6 + options[tone]["skin_shade"]} {hair} '
                     f'{look["hair_style"]} {beard} {eyes[0][0] if eyes else "brown"} {beard_colour}')
        Image.fromarray(patches[row["photo"]]).resize((168, 224), Image.LANCZOS).save(CACHE / "crops" / (key + ".png"))
    (CACHE / "review.tsv").write_text("\n".join(lines) + "\n")
    print(len(lines), "athletes for apply_faces.py")


def main():
    if "--mica" in sys.argv:
        mica_photos()
        return
    data = json.loads((CACHE / "presets.json").read_text())
    detector = detect.Detector()
    heads = Heads(data, detector)
    grooms = Grooms(data["grooms"], heads.base[:len(heads.points)], heads.points)
    if "--calibrate" in sys.argv:
        calibrate(sys.argv[sys.argv.index("--calibrate") + 1], detector, grooms)
        return
    tones = np.array(json.loads((CACHE / "calibration.json").read_text()))
    eos_model = eos_fit.Eos()
    report = {key: [] for key in data["names"]}
    usable = []
    patches = {}
    crops = CACHE / "crops.json"
    boxes = json.loads(crops.read_text()) if crops.exists() else {}
    for athlete, path, rank in candidates():
        if athlete not in report:  # a photo listed for an id the roster no longer has
            continue
        rgb = opened(path, boxes)
        if rgb is None:
            continue
        face = found(detector, rgb)
        reason = quality(face, rgb.shape[1], rgb.shape[0])
        row = {"photo": str(path.relative_to(CACHE)), "reason": reason, "rank": rank}
        report[athlete].append(row)
        if reason:
            continue
        rotation = heads.pose(eos_model, face.points, rgb.shape[:2])
        if rotation is None:
            row["reason"] = "pose"
            continue
        row["suggestion"], patches[row["photo"]] = grooms.suggest(rgb, face.points)
        row["span"] = round(float(np.linalg.norm(face.points[33] - face.points[263])))
        row["turn"] = round(abs(face.yaw) + abs(face.pitch))
        usable.append((athlete, row, face.points, rotation))
    population = np.array([heads.proportions(p[heads.points]) for _, _, p, _ in usable])
    # One photo's light says little about his skin: take the median of them all.
    seen = {}
    for athlete, row, _, _ in usable:
        if row["suggestion"]["ita"] is not None:
            seen.setdefault(athlete, []).append(row["suggestion"]["ita"])
    born = {row["id"]: row.get("born", YEAR - 28) for row in
            json.loads((ROOT / "godot/assets/career/roster.json").read_text())["athletes"]}
    for athlete, row, points, rotation in usable:
        row["tone"] = float(np.median(seen[athlete])) + DIM if athlete in seen else UNREAD_TONE
        row["origin"], row["tone"] = origin([r for a, r, _, _ in usable if a == athlete], row["tone"])
        family = HEADS[row["origin"]][YEAR - born[athlete] >= OLDER]
        row["options"] = heads.fit(athlete, points, population, rotation, family)
        for option in row["options"]:
            errors = np.abs(tones[option["face"]] - row["tone"])
            option["skin_shade"] = int(errors.argmin())
            option["skin_error"] = round(float(errors.min()), 1)
        rms = min(opt["rms"] for opt in row["options"])
        if rms > LIMIT:
            row["reason"] = "fit"
        print(athlete, row["photo"], rms, row["suggestion"], flush=True)
    shapes, fine = carried(heads.sliders)
    accepted = {a for a, row, _, _ in usable if not row["reason"]} & set(fine)
    replace_shapes(SHAPES, {athlete: fine[athlete] for athlete in accepted})
    for athlete, row, _, _ in usable:
        for option in row["options"]:
            option["shape"] = shapes.get(athlete, {})
    (CACHE / "fits.json").write_text(json.dumps(report, indent=2))
    review(report, patches)


if __name__ == "__main__":
    main()
