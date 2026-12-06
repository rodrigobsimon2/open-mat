"""Export the original fighter ragdoll (game_x sys/ragd) for Godot.

sys/ragd is a Havok 2010.1 big-endian packfile ("HAVOK_Fighter"): 27 rigid
bodies named "Ragdoll_Bip ...", their capsule/sphere shapes, inverse inertia
("file_inertia"; "inertia" is what the running game uses, RUNNING_INERTIA) and
mass, and 26 constraints (ragdoll or limited hinge) to the parent body. The
bodies map by name to the Bip bones; "Wrist" and "Ankle" are the lower halves
of the forearm and calf ("ForeTwist", "CalfTwist" in the file's own Bip
skeleton). Shapes and pivots are in the body's frame, metres; Godot's bone
frame is (x, z, -y) of it (checked on the rest pose: bone origins, lengths and
the hand/forearm axes agree).
Example: python3 -m tools.export_ragdoll godot/assets/fighters/ragdoll_bodies.json
"""

import json
import struct
import sys
from pathlib import Path

SOURCE = Path("extracted/mpc_catalogs/game_x/root/sys/ragd")
MAGIC = b"\x57\xe0\xe0\x57"
RENAME = {"Wrist": "ForeTwist", "Ankle": "CalfTwist"}
Capsule = list[float]  # ax, ay, az, bx, by, bz, radius (Godot bone frame)
# Inertia (kg m2, body frame x, y, z) of each body in the running game: 1 / the
# inverse inertia at hkpRigidBody +0x1a0, read from the Xenia heap dumps of
# session3 (06/12/2026; heap_00, 05 and 13; both fighters' ragdolls agree to
# the last digit; the referee's differ). The game does not simulate with the
# file's tensors: it raises them 2 to 140 times (hand 10x, wrist 19-71x, root
# 20000x), which is what makes contact translate a hand instead of turning it.
# The code that computes them was not read (it looks like Havok's
# hkpInertiaTensorComputer::optimizeInertiasOfConstraintTree after a scale).
RUNNING_INERTIA: dict[str, tuple[float, float, float]] = {
    "Ragdoll_Bip": (0.207137, 0.207137, 0.207137),
    "Ragdoll_Bip Pelvis": (2.58922, 0.414275, 0.414275),
    "Ragdoll_Bip L Thigh": (0.570177, 0.68713, 0.686789),
    "Ragdoll_Bip R Thigh": (0.570177, 0.686694, 0.690458),
    "Ragdoll_Bip Spine": (1.6083, 0.257328, 0.257328),
    "Ragdoll_Bip R Calf": (0.393745, 0.607214, 0.608188),
    "Ragdoll_Bip L Calf": (0.393745, 0.607214, 0.608189),
    "Ragdoll_Bip Spine1": (1.49066, 0.238506, 0.238506),
    "Ragdoll_Bip L Ankle": (0.393745, 0.393745, 0.393745),
    "Ragdoll_Bip R Ankle": (0.393745, 0.393745, 0.393745),
    "Ragdoll_Bip Spine2": (1.49066, 0.238506, 0.238506),
    "Ragdoll_Bip R Foot": (0.363, 0.138001, 0.363),
    "Ragdoll_Bip L Foot": (0.363, 0.138001, 0.363),
    "Ragdoll_Bip L Clavicle": (0.573319, 0.573319, 0.573319),
    "Ragdoll_Bip Neck": (0.404149, 0.404149, 0.404149),
    "Ragdoll_Bip R Clavicle": (0.573319, 0.573319, 0.573319),
    "Ragdoll_Bip L UpperArm": (0.266633, 0.30577, 0.30577),
    "Ragdoll_Bip L Toe0": (0.013767, 0.030745, 0.030745),
    "Ragdoll_Bip Head": (0.057751, 3.37344, 0.538865),
    "Ragdoll_Bip R Toe0": (0.013767, 0.030745, 0.030745),
    "Ragdoll_Bip R UpperArm": (0.266591, 0.30577, 0.30577),
    "Ragdoll_Bip L Forearm": (0.156196, 0.175724, 0.177755),
    "Ragdoll_Bip R Forearm": (0.156206, 0.175722, 0.177727),
    "Ragdoll_Bip L Wrist": (0.156196, 0.156196, 0.156196),
    "Ragdoll_Bip R Wrist": (0.156206, 0.156206, 0.156206),
    "Ragdoll_Bip L Hand": (0.078349, 0.156196, 0.144904),
    "Ragdoll_Bip R Hand": (0.078357, 0.156206, 0.144908),
}


class Packfile:
    """Objects, class names and pointer fixups of a Havok packfile's data section."""

    def __init__(self, blob: bytes) -> None:
        if blob[:4] != MAGIC:
            raise ValueError(f"not a Havok packfile: magic {blob[:4].hex()}, expected {MAGIC.hex()}")
        self.blob = blob
        names_at, *_ = struct.unpack_from(">I", blob, 0x40 + 20)
        fields = struct.unpack_from(">7I", blob, 0x40 + 2 * 48 + 20)
        self.base, local, glob, virt, exports = fields[0], fields[1], fields[2], fields[3], fields[4]
        self.pointers: dict[int, int] = {}
        for at in range(self.base + local, self.base + glob, 8):
            source, target = struct.unpack_from(">ii", blob, at)
            if source >= 0:
                self.pointers[source] = target
        for at in range(self.base + glob, self.base + virt, 12):
            source, _, target = struct.unpack_from(">iii", blob, at)
            if source >= 0:
                self.pointers[source] = target
        self.classes: dict[int, str] = {}
        for at in range(self.base + virt, self.base + exports, 12):
            source, _, name_at = struct.unpack_from(">iii", blob, at)
            if source >= 0:
                self.classes[source] = self._text(names_at + name_at)

    def _text(self, at: int) -> str:
        return self.blob[at : self.blob.index(b"\0", at)].decode("latin1")

    def floats(self, at: int, count: int) -> tuple[float, ...]:
        return struct.unpack_from(f">{count}f", self.blob, self.base + at)

    def word(self, at: int) -> int:
        return struct.unpack_from(">I", self.blob, self.base + at)[0]

    def text(self, pointer_at: int) -> str:
        return self._text(self.base + self.pointers[pointer_at])

    def of_class(self, name: str) -> list[int]:
        return sorted(at for at, cls in self.classes.items() if cls == name)


def to_godot(vector: tuple[float, ...]) -> list[float]:
    """Havok body frame -> Godot bone frame; e.g. to_godot((1, 2, 3)) == [1, 3, -2]."""
    return [round(vector[0], 5), round(vector[2], 5), round(-vector[1], 5)]


def _moved(pack: Packfile, at: int, capsules: list[Capsule]) -> list[Capsule]:
    """Apply the 3x4 transform stored at `at` (three columns, then translation)."""
    columns = [pack.floats(at + 16 * index, 3) for index in range(4)]

    def point(p: list[float]) -> list[float]:
        return [sum(columns[c][axis] * p[c] for c in range(3)) + columns[3][axis] for axis in range(3)]

    return [point(c[0:3]) + point(c[3:6]) + [c[6]] for c in capsules]


def capsules_of(pack: Packfile, at: int) -> list[Capsule]:
    """Flatten a shape tree into capsules in the body frame (a sphere has a == b)."""
    cls = pack.classes.get(at, "")
    if cls == "hkpCapsuleShape":
        return [list(pack.floats(at + 0x20, 3)) + list(pack.floats(at + 0x30, 3)) + [pack.floats(at + 0x10, 1)[0]]]
    if cls == "hkpSphereShape":
        return [[0.0] * 6 + [pack.floats(at + 0x10, 1)[0]]]
    if cls == "hkpConvexTranslateShape":
        shift = pack.floats(at + 0x20, 3)
        inner = capsules_of(pack, pack.pointers[at + 24])
        return [[c[i] + shift[i % 3] for i in range(6)] + [c[6]] for c in inner]
    if cls == "hkpConvexTransformShape":
        return _moved(pack, at + 0x20, capsules_of(pack, pack.pointers[at + 24]))
    if cls == "hkpListShape":
        children = pack.pointers[at + 0x18]
        return [c for index in range(pack.word(at + 0x1C)) for c in capsules_of(pack, pack.pointers[children + 16 * index])]
    if cls == "hkpMoppBvTreeShape":  # the head: a bounding tree over a list shape
        return capsules_of(pack, pack.pointers[at + 52])
    raise ValueError(f"unsupported shape class {cls!r} at {at:#x}; expected a capsule, sphere, list or transform")


def bone_name(body_name: str) -> str:
    """ "Ragdoll_Bip L Wrist" -> "Bip L ForeTwist"."""
    words = body_name.removeprefix("Ragdoll_").split(" ")
    return " ".join(words[:-1] + [RENAME.get(words[-1], words[-1])])


def body_record(pack: Packfile, at: int) -> dict:
    """One hkpRigidBody. Its hkpMaterial sits at +0x8c: response type (1 byte),
    friction at +0x90, restitution at +0x94. Checked on the file's 28 bodies:
    the unnamed helper "Box01" holds Havok's defaults there (0.5, 0.4)."""
    inverse = pack.floats(at + 0x1A0, 4)
    capsules = capsules_of(pack, pack.pointers[at + 16])
    return {
        "bone": bone_name(pack.text(at + 120)),
        "mass": round(1.0 / inverse[3], 4),
        "inertia": [RUNNING_INERTIA[pack.text(at + 120)][axis] for axis in (0, 2, 1)],  # a diagonal has no sign
        "file_inertia": [round(1.0 / inverse[axis], 6) for axis in (0, 2, 1)],
        "friction": round(pack.floats(at + 0x90, 1)[0], 4),
        "restitution": round(pack.floats(at + 0x94, 1)[0], 4),
        "capsules": [to_godot(tuple(c[0:3])) + to_godot(tuple(c[3:6])) + [round(c[6], 5)] for c in capsules],
        "parent": "",
        "joint": {},
    }


def _columns(pack: Packfile, at: int) -> list[list[float]]:
    """Three basis columns stored 16 bytes apart, in Godot's bone frame."""
    return [to_godot(pack.floats(at + 16 * index, 3)) for index in range(3)]


def joint_record(pack: Packfile, data_at: int) -> dict:
    """One constraint: its frame in the child (+0x20) and in the parent (+0x60),
    columns [twist or hinge axis, plane axis, third], pivots at +0x50 / +0x90,
    and the limits in radians. The limits are measured between the two frames."""
    cls = pack.classes[data_at]
    record = {
        "pivot_in_child": to_godot(pack.floats(data_at + 0x50, 3)),
        "pivot_in_parent": to_godot(pack.floats(data_at + 0x90, 3)),
        "frame_in_child": _columns(pack, data_at + 0x20),
        "frame_in_parent": _columns(pack, data_at + 0x60),
    }
    if cls == "hkpLimitedHingeConstraintData":
        low, high = pack.floats(data_at + 0xC4, 2)
        return record | {"kind": "hinge", "min": round(low, 4), "max": round(high, 4)}
    twist = pack.floats(data_at + 0x104, 2)
    return record | {
        "kind": "ragdoll",
        "twist": [round(twist[0], 4), round(twist[1], 4)],
        "cone": round(pack.floats(data_at + 0x11C, 1)[0], 4),
        "plane": [round(v, 4) for v in pack.floats(data_at + 0x12C, 2)],
    }


def export() -> list[dict]:
    """The 27 bodies, parents first; e.g. export()[1]["bone"] == "Bip Pelvis"."""
    pack = Packfile(SOURCE.read_bytes())
    bodies = {at: body_record(pack, at) for at in pack.of_class("hkpRigidBody") if pack.text(at + 120).startswith("Ragdoll_")}
    for at in pack.of_class("hkpConstraintInstance"):
        child, parent = pack.pointers[at + 20], pack.pointers[at + 24]
        data_at = pack.pointers[at + 12]
        if child in bodies and parent in bodies and pack.classes[data_at] != "hkpPoweredChainData":
            bodies[child]["parent"] = bodies[parent]["bone"]
            bodies[child]["joint"] = joint_record(pack, data_at)
    return _parents_first(list(bodies.values()))


def _parents_first(bodies: list[dict]) -> list[dict]:
    ordered: list[dict] = []
    placed = {""}
    while len(ordered) < len(bodies):
        ready = [b for b in bodies if b["bone"] not in placed and b["parent"] in placed]
        if not ready:
            raise ValueError(f"ragdoll bodies do not form a tree: placed {sorted(placed)}")
        ordered += ready
        placed |= {b["bone"] for b in ready}
    return ordered


if __name__ == "__main__":
    Path(sys.argv[1]).write_text(json.dumps(export(), indent=1) + "\n")
    print(f"wrote {len(export())} ragdoll bodies to {sys.argv[1]}")
