"""Decode every original clip once: per-frame local quaternions of the core bones.

Same convention as the 06/12 forensics (match.py / match8.py): YANM rotation keys,
nlerp between keys with sign continuity, one row per frame (30 fps).
Output (read by tools/clip_match): analysis/cache/clip_library.bin, little-endian f32
frames x bones x xyzw, and clip_library.tsv (name, first row, frame count).
Usage: python3 -m tools.clip_library
"""
import json

from pathlib import Path

import numpy as np


from tools.export_paired_motion_library import _fighter_model
from tools.ycx_reader import CORE_BONE_NAMES, bone_hash
from tools.yanm_chunks import split_chunks
from tools.yanm_decoder import decode_yanm

SKIP = ("camera", "audience", "cameraman", "curcamera", "EIF", "EventIF")
MAX_FRAMES = 3000

model = _fighter_model()
by_name = {b.name: i for i, b in enumerate(model.bones)}
parent = [b.parent for b in model.bones]
names_all = [b.name for b in model.bones]
CORE = list(CORE_BONE_NAMES)


def core_parent(name):
    p = parent[by_name[name]]
    while p >= 0 and names_all[p] not in CORE:
        p = parent[p]
    return names_all[p] if p >= 0 else None


BONES = [n for n in CORE if core_parent(n)]
HASHES = [bone_hash(n) for n in BONES]


def track(keys, dur):
    f = np.array([k[0] for k in keys], float)
    q = np.array([k[1] for k in keys], float)
    for i in range(1, len(q)):
        if q[i] @ q[i - 1] < 0:
            q[i] = -q[i]
    x = np.arange(dur + 1)
    out = np.stack([np.interp(x, f, q[:, c]) for c in range(4)], 1)
    return out / np.linalg.norm(out, axis=1, keepdims=True)


def main():
    root = Path(__file__).resolve().parent.parent
    leaves = json.loads((root / "analysis/motion_assets/motion_leaves.json").read_text())
    names, starts, durs, chunks = [], [], [], []
    total = 0
    for mpc, rows in leaves.items():
        if not isinstance(rows, list) or any(s.lower() in mpc.lower() for s in SKIP):
            continue
        blob = (root / "extracted/DAT/motion" / mpc).read_bytes()
        for r in rows:
            try:
                ch = split_chunks(blob[r["offset"] : r["offset"] + r["size"]])
                if "YANM" not in ch:
                    continue
                clip = decode_yanm(ch["YANM"])
            except Exception:
                continue
            dur = clip.duration_frames
            if dur < 1 or dur > MAX_FRAMES:
                continue
            tracks = {t.bone_hash: [(k.frame, k.quat_xyzw) for k in t.rotations] for t in clip.tracks if t.rotations}
            if any(h not in tracks for h in HASHES):
                continue
            try:
                q = np.stack([track(tracks[h], dur) for h in HASHES], 1).astype(np.float32)
            except Exception:
                continue
            names.append(mpc + ":" + r["path"])
            starts.append(total)
            durs.append(dur + 1)
            chunks.append(q)
            total += dur + 1
    out = root / "analysis/cache"
    out.mkdir(parents=True, exist_ok=True)
    np.concatenate(chunks).astype("<f4").tofile(out / "clip_library.bin")
    rows = [f"{n}\t{s}\t{d}" for n, s, d in zip(names, starts, durs)]
    header = "# bones: " + ",".join(BONES)
    (out / "clip_library.tsv").write_text(header + "\n" + "\n".join(rows) + "\n")
    print(len(names), "clips,", total, "frames,", len(BONES), "bones")

if __name__ == "__main__":
    main()
