"""Reader of NBA 2K25 hair files (.iff): a zip with a scene in text, raw vertex and index
buffers and DDS textures. Centimetres, y up, z forward, +x the person's left."""

from __future__ import annotations

import io
import json
import re
import zipfile
from dataclasses import dataclass
from pathlib import Path

import numpy as np
from PIL import Image

HAIR_MATERIAL = "hair_shader"


@dataclass
class Cards:
    """One mesh: vertices, where each is in the texture, and its triangles."""

    points: np.ndarray
    uv: np.ndarray
    triangles: np.ndarray
    material: str


def read_scene(text: str) -> dict:
    """The scene text as a dictionary; a repeated VertexBuffer becomes a list."""

    def joined(pairs: list[tuple[str, object]]) -> dict:
        found: dict = {}
        for key, value in pairs:
            if key == "VertexBuffer" and key in found:
                earlier = found[key]
                found[key] = (earlier if isinstance(earlier, list) else [earlier]) + [value]
            else:
                found[key] = value
        return found

    text = re.sub(r"(?m)^\s*null,?\s*$", "", text.strip())
    text = text if text.startswith("{") else "{" + text + "}"
    return json.loads(re.sub(r",\s*([}\]])", r"\1", text), object_pairs_hook=joined)


def read_cards(path: Path) -> dict[str, Cards]:
    """The meshes of a file at their finest level. Example: read_cards(p)["hair_01Shape"].uv"""
    found: dict[str, Cards] = {}
    with zipfile.ZipFile(path) as pack:
        for name in (entry for entry in pack.namelist() if entry.endswith(".SCNE")):
            for part in read_scene(pack.read(name).decode()).values():
                for model in ((part.get("Model") or {}) if isinstance(part, dict) else {}).values():
                    found.update(_meshes(pack, model))
    return found


def _meshes(pack: zipfile.ZipFile, model: dict) -> dict[str, Cards]:
    streams = model["VertexStream"]["VertexBuffer"]
    streams = streams if isinstance(streams, list) else [streams]
    points = _attribute(pack, model, streams, "POSITION0")
    uv = _attribute(pack, model, streams, "TEXCOORD0")
    index = np.frombuffer(_blob(pack, model["IndexBuffer"]), "<u2" if model["IndexBuffer"]["Format"] == "R16_UINT" else "<u4")
    found: dict[str, Cards] = {}
    for part in model["Prim"]:
        triangles = index[part["Start"] : part["Start"] + part["Count"]].reshape(-1, 3).astype(np.int64)
        used, local = np.unique(triangles, return_inverse=True)
        found[part.get("Mesh", "")] = Cards(points[used], uv[used], local.reshape(-1, 3), part.get("Material", ""))
    return found


def _blob(pack: zipfile.ZipFile, buffer: dict) -> bytes:
    return pack.read(buffer["Binary"].replace(".gz", ".bin"))


def _attribute(pack: zipfile.ZipFile, model: dict, streams: list[dict], key: str) -> np.ndarray:
    layout = model["VertexFormat"][key]
    stream = streams[layout.get("Stream", 0)]
    rows = np.frombuffer(_blob(pack, stream), np.uint8).reshape(-1, stream["Stride"])[:, layout.get("ByteOffset", 0) :]
    kind = layout["Format"]
    if kind == "R32G32B32_FLOAT":
        values = rows[:, :12].copy().view("<f4").astype(float)
    elif kind == "R16G16_SNORM":
        values = np.maximum(rows[:, :4].copy().view("<i2") / 32767.0, -1.0)
    else:
        raise ValueError(f"{key} is {kind}; expected R32G32B32_FLOAT or R16G16_SNORM")
    width = values.shape[1]
    return values * np.array(layout.get("Scale", [1.0] * 4)[:width]) + np.array(layout.get("Offset", [0.0] * 4)[:width])


def read_texture(path: Path, name: str) -> np.ndarray | None:
    """A texture as (height, width, 4) bytes, None when the file has none of that name."""
    with zipfile.ZipFile(path) as pack:
        files = [entry for entry in pack.namelist() if entry.startswith(name) and entry.endswith(".dds")]
        return np.asarray(Image.open(io.BytesIO(pack.read(files[0]))).convert("RGBA")) if files else None
