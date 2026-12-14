"""Photos in, face.json, albedo and preview out.

    python pipeline.py <mesh dir> <photos dir with 00.jpg...> <base skin.png> <out dir> [scan id]

Exit code 3 with the scan code on stdout when the photos cannot be used.
"""

import os

# The fit does many small matrix operations: several BLAS threads only fight.
os.environ.setdefault("OMP_NUM_THREADS", "1")
os.environ.setdefault("OPENBLAS_NUM_THREADS", "1")

import hashlib
import io
import json
import pathlib
import sys

import numpy as np
from PIL import Image, ImageDraw

import anchors
import face_core
import fit
import mesh as meshes
import raster
import residual_mesh
import texture
from detect import Detector
from eos_fit import Eos

MAX_PIXELS = 8192 * 8192
MIN_VIEWS = 12
# MediaPipe's face outline: the skin that is photographed lies inside it.
OVAL = {10, 338, 297, 332, 284, 251, 389, 356, 454, 323, 361, 288, 397, 365, 379, 378, 400, 377,
        152, 148, 176, 149, 150, 136, 172, 58, 132, 93, 234, 127, 162, 21, 54, 103, 67, 109}
MIN_COVERAGE = 0.5  # of the face texels, see coverage_share
# MediaPipe's eyelid contours: the eyeball is its own mesh in the game, so the
# photographed one must not be painted on the lids.
EYES = ([33, 7, 163, 144, 145, 153, 154, 155, 133, 173, 157, 158, 159, 160, 161, 246],
        [263, 249, 390, 373, 374, 380, 381, 382, 362, 398, 384, 385, 386, 387, 388, 466])


class ScanError(Exception):
    """A short code the player sees, such as INVALID_POSE or LOW_COVERAGE."""


def open_photo(data):
    image = Image.open(io.BytesIO(data))
    if image.format != "JPEG" or image.width * image.height > MAX_PIXELS:
        raise ScanError("INVALID_PHOTO")
    return np.array(image.convert("RGB"))


def measure(photos, detector):
    """{index: (rgb, face)} of the usable frames and stills."""
    out = {}
    for index, data in sorted(photos.items()):
        rgb = open_photo(data)
        face = detector(rgb)
        if face is not None and face.blink < 0.5 and face.mouth_open < 0.3:
            out[index] = (rgb, face)
    if sum(1 for i in out if i <= 20) < MIN_VIEWS or 0 not in out:
        raise ScanError("INVALID_POSE")
    return out


def anchor_table(mesh, folder):
    try:
        return anchors.load(mesh, folder)
    except ValueError as cause:
        raise ScanError("MESH_MISMATCH") from cause


def fit_faces(mesh, table, views, eos):
    faces = {i: (rgb.shape[:2], face) for i, (rgb, face) in views.items()}
    try:
        return fit.fit(mesh, table, faces, eos, texture.face_mask(mesh.base))
    except (ValueError, RuntimeError) as cause:
        raise ScanError("INVALID_POSE") from cause


def skin_mask(face, shape):
    """The face polygon of a photo without the eyes: hair and background stay out."""
    centre = face.points[sorted(OVAL)].mean(axis=0)
    ring = sorted(OVAL, key=lambda i: np.arctan2(*(face.points[i] - centre)[::-1]))
    image = Image.new("1", (shape[1], shape[0]))
    draw = ImageDraw.Draw(image)
    draw.polygon([tuple(face.points[i]) for i in ring], fill=1)
    for eye in EYES:
        draw.polygon([tuple(face.points[i]) for i in eye], fill=0)
    return np.array(image.convert("L")) > 0


def preview(mesh, shaped, albedo):
    """A small front view of the fitted head with its new skin."""
    size = 384
    camera = (size * 2.6, size * 2.6, size / 2, size / 2)
    xy, z = face_core.projetar(shaped, np.r_[0, 0, 0, 0, 0, 0.78], camera)
    out = np.full((size, size, 3), 30, np.uint8)
    nearest = np.full((size, size), np.inf)
    atlas = albedo.shape[0] - 1
    for index, xs, ys, share in raster.triangles_in(xy, mesh.triangles, size, size):
        corner = mesh.triangles[index]
        depth = share @ z[corner]
        front = depth < nearest[ys, xs]
        texel = np.clip(np.rint(share @ mesh.uv[corner] * atlas), 0, atlas).astype(int)
        out[ys[front], xs[front]] = albedo[texel[front, 1], texel[front, 0]]
        nearest[ys[front], xs[front]] = depth[front]
    return out


def webp(rgb):
    buffer = io.BytesIO()
    Image.fromarray(rgb).save(buffer, "WEBP", quality=92)
    return buffer.getvalue()


def run(mesh_dir, photos, base_skin, scan_id, detector, eos, backend=""):
    """photos: {index: jpeg bytes}. Returns ({file name: bytes}, metrics)."""
    mesh = meshes.load(mesh_dir)
    views = measure(photos, detector)
    found = fit_faces(mesh, anchor_table(mesh, mesh_dir), views, eos)
    shaped = mesh.shaped(found.weights) + found.residual
    normals = meshes.normals(shaped, mesh.triangles)
    baked = [{"rgb": rgb, "mask": skin_mask(face, rgb.shape), "camera": found.cameras[i], "pose": found.poses[i],
              "quality": 1.0} for i, (rgb, face) in views.items() if i in found.poses]
    base = np.array(Image.open(base_skin).convert("RGB"))
    mask = texture.face_mask(mesh.base)
    bake = lambda skin: texture.bake(shaped, normals, mesh.triangles, mesh.uv, mask, baked, skin, backend)
    base = matched_tone(bake, base)
    albedo, coverage = bake(base)
    share = coverage_share(mesh, mask, coverage)
    if share < MIN_COVERAGE:
        raise ScanError("LOW_COVERAGE")
    albedo = texture.finish(albedo, coverage, base)
    files = {"face_albedo.webp": webp(albedo), "face_preview.webp": webp(preview(mesh, shaped, albedo))}
    manifest = {"schema": 1, "scan_id": scan_id, "mesh_version": mesh.version,
                "weights": mesh.sliders(found.weights), "albedo": describe(files, "face_albedo.webp"),
                "preview": describe(files, "face_preview.webp"), "residual": None}
    if np.abs(found.residual).max() > 0:
        files["face_residual.bin"], count = residual_mesh.encode(found.residual * meshes.FLIP, mesh.surface)
        manifest["residual"] = {**describe(files, "face_residual.bin"), "count": count}
    files["face.json"] = json.dumps(manifest).encode()
    return files, {"views": len(baked), "coverage": share, **found.report}


def matched_tone(bake, base):
    """The base skin in the colour the painted face ends up with, after the
    room's light is taken out of it, so face and body match."""
    albedo, coverage = bake(base)
    if not coverage.any():
        raise ScanError("LOW_COVERAGE")
    painted = texture.finish(albedo, coverage, base)
    return texture.tone(base, base[coverage].astype(float), painted[coverage].astype(float))


def coverage_share(mesh, mask, coverage):
    """How much of the front of the face the photos painted."""
    front = (mask > 0.99).astype(float)
    _, _, weight = raster.unwrap(mesh.base, mesh.base, front, mesh.uv, mesh.triangles, coverage.shape[0])
    wanted = weight > 0.99
    return float(coverage[wanted].mean()) if wanted.any() else 0.0


def describe(files, name):
    return {"file": name, "sha256": hashlib.sha256(files[name]).hexdigest()}


if __name__ == "__main__":
    mesh_dir, photos_dir, base_skin, out = sys.argv[1:5]
    scan_id = sys.argv[5] if len(sys.argv) > 5 else "local"
    inputs = {int(p.stem): p.read_bytes() for p in pathlib.Path(photos_dir).glob("[0-2][0-9].jpg")}
    try:
        files, metrics = run(mesh_dir, inputs, base_skin, scan_id, Detector(), Eos())
    except ScanError as error:
        print(error)
        sys.exit(3)
    target = pathlib.Path(out)
    target.mkdir(parents=True, exist_ok=True)
    for name, data in files.items():
        (target / name).write_bytes(data)
    print(json.dumps(metrics))
