"""Downloads the EOS model of the pinned release into models/eos, checking each
file's SHA-256. The Surrey Face Model (sfm_shape_3448.bin) is free for
non-commercial use only (plan v4, "Decisões do piloto").

    python fetch_models.py
"""

import hashlib
import pathlib
import urllib.request

SOURCE = "https://raw.githubusercontent.com/patrikhuber/eos/v1.5.0/share/"
FOLDER = pathlib.Path(__file__).resolve().parent / "models/eos"
FILES = {
    "sfm_shape_3448.bin": "43750338ae533e7fb981e924b6f67ebde3d292f15ec4fc886ae5af14308ad980",
    "expression_blendshapes_3448.bin": "a77c81712fc5e8b08a1be4cd2824d51514e5bde6578109ae5240dfb3489efd43",
    "ibug_to_sfm.txt": "810810c457184526c7d54305ecbc5da764e2431b5e66025d921a7d424aebfac9",
    "sfm_3448_edge_topology.json": "5934e5ec34dd6779fda06d28a1f8d02ca9a238bff882e5ccd6da5af9fffe61d5",
    "sfm_model_contours.json": "c9e69bfa995ab19ac6b27abb07729eb0520a00bb192be12426ca6bce76f3fded",
}


def fetch(folder=FOLDER, opener=urllib.request.urlopen):
    folder.mkdir(parents=True, exist_ok=True)
    for name, digest in FILES.items():
        path = folder / name
        if path.exists() and hashlib.sha256(path.read_bytes()).hexdigest() == digest:
            continue
        with opener(SOURCE + name, timeout=120) as response:
            data = response.read()
        if hashlib.sha256(data).hexdigest() != digest:
            raise OSError(f"{name} does not match its SHA-256")
        path.write_bytes(data)


if __name__ == "__main__":
    fetch()
    print(FOLDER)
