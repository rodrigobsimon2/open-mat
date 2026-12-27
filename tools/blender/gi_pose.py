"""Takes the sculpted gi from its own T-pose to the CAF rest pose.

The sculpture (inputs/gi_models/gi_full.fbx, Tripo 27/12/2026) wears a
mannequin of other proportions, so each part is laid along the base body's
own middle line: the torso by heights, each leg slice by slice, each arm along
its axis. The tables pair a place of the sculpture with the place of our body
where it belongs, both measured on the meshes.

Pure numpy, called by human_gi.py. Blender axes (x to the fighter's left, -y
the way he faces, z up); the sculpture is one unit tall.
"""

from __future__ import annotations

import numpy as np

import human_fit

## Height in the sculpture -> height on our body, and what x and y are multiplied by there.
TORSO_Z = ((0.035, 0.127), (0.557, 0.930), (0.6225, 1.030), (0.900, 1.528), (0.918, 1.544), (0.954, 1.574))
TORSO_X = ((0.50, 1.70), (0.60, 1.66), (0.70, 1.52), (0.80, 1.50), (0.90, 1.40))
TORSO_Y = ((0.50, 1.50), (0.62, 1.38), (0.75, 1.46), (0.90, 1.26))
## Middle of the cloth from front to back.
TORSO_MIDDLE_Y = ((0.50, 0.002), (0.62, -0.002), (0.90, 0.006))
LEG_Z = TORSO_Z[:3]
## Middle line of the trousers' left leg: height, x, y.
LEG_AXIS = ((0.05, 0.1345, 0.040), (0.10, 0.131, 0.032), (0.20, 0.1205, 0.018), (0.30, 0.1035, 0.0), (0.40, 0.083, -0.001), (0.50, 0.080, 0.002), (0.60, 0.078, 0.0))
LEG_SCALE = ((0.05, 1.45), (0.30, 1.52), (0.42, 1.68), (0.52, 1.70))
## The arm inside the left sleeve, near its top: x, y, z.
ARM_AXIS = ((0.10, 0.022, 0.842), (0.20, 0.022, 0.838), (0.25, 0.025, 0.830), (0.30, 0.016, 0.827), (0.35, 0.007, 0.823), (0.38, -0.005, 0.823), (0.42, -0.014, 0.826))
## x along the sleeve -> share of the way: 0 the shoulder, 1 the elbow, 2 the hand.
ARM_SHARE = ((0.125, 0.0), (0.262, 1.0), (0.415, 1.93))
ARM_SCALE = ((0.13, 1.52), (0.25, 1.46), (0.40, 1.34))


def table(rows: tuple, at: np.ndarray, column: int = 1) -> np.ndarray:
    """Linear between the rows, and on past both ends."""
    keys, values = np.array([r[0] for r in rows]), np.array([r[column] for r in rows])
    inside = np.interp(at, keys, values)
    first, last = (values[1] - values[0]) / (keys[1] - keys[0]), (values[-1] - values[-2]) / (keys[-1] - keys[-2])
    return inside + np.minimum(at - keys[0], 0.0) * first + np.maximum(at - keys[-1], 0.0) * last


def middle_of_torso(body: np.ndarray, heights: np.ndarray) -> np.ndarray:
    """y halfway between the chest and the back, at each height."""
    rows = np.arange(0.80, 1.52, 0.02)
    near = [body[(np.abs(body[:, 2] - z) < 0.015) & (np.abs(body[:, 0]) < 0.12)][:, 1] for z in rows]
    return np.interp(heights, rows, [(y.min() + y.max()) * 0.5 for y in near])


def middle_of_leg(body: np.ndarray, heights: np.ndarray) -> np.ndarray:
    """(x, y) of the middle of the left leg at each height."""
    rows = np.arange(0.14, 0.80, 0.02)
    near = [body[(np.abs(body[:, 2] - z) < 0.015) & (body[:, 0] > 0.0)][:, :2] for z in rows]
    middles = np.array([(p.min(axis=0) + p.max(axis=0)) * 0.5 for p in near])
    # A curve through them: a slice of so few points wavers.
    return np.column_stack([np.polyval(np.polyfit(rows, middles[:, axis], 3), np.clip(heights, rows[0], rows[-1])) for axis in (0, 1)])


def middle_of_arm(body: np.ndarray, caf: dict, share: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
    """Middle of the left arm and its direction, `share` of the way (0 shoulder, 1 elbow, 2 hand)."""
    joints = np.array([caf["Bip L UpperArm"], caf["Bip L Forearm"], caf["Bip L Hand"]])
    marks = np.linspace(0.25, 1.95, 18)
    found = []
    for mark in marks:
        part = min(int(mark), 1)
        way = human_fit.unit(joints[part + 1] - joints[part])
        place = joints[part] + (joints[part + 1] - joints[part]) * (mark - part)
        near = body[(np.abs((body - place) @ way) < 0.015) & (np.linalg.norm(body - place, axis=1) < 0.10) & (body[:, 0] > 0.2)]
        found.append((near.min(axis=0) + near.max(axis=0)) * 0.5)
    line = tuple((mark, *place) for mark, place in zip(marks, smooth(np.array(found), 4)))
    middle = np.column_stack([table(line, share, axis) for axis in (1, 2, 3)])
    ahead = np.column_stack([table(line, share + 0.12, axis) - table(line, share - 0.12, axis) for axis in (1, 2, 3)])
    return middle, ahead / np.linalg.norm(ahead, axis=1, keepdims=True)


def smooth(rows: np.ndarray, rounds: int) -> np.ndarray:
    for _ in range(rounds):
        rows = np.concatenate([rows[:1], rows[1:-1] * 0.5 + (rows[:-2] + rows[2:]) * 0.25, rows[-1:]])
    return rows


def on_torso(points: np.ndarray, body: np.ndarray) -> np.ndarray:
    z = table(TORSO_Z, points[:, 2])
    y = middle_of_torso(body, z) + (points[:, 1] - table(TORSO_MIDDLE_Y, points[:, 2])) * np.interp(points[:, 2], *np.array(TORSO_Y).T)
    return np.column_stack([points[:, 0] * np.interp(points[:, 2], *np.array(TORSO_X).T), y, z])


def on_leg(points: np.ndarray, body: np.ndarray) -> np.ndarray:
    """For the left leg; mirror the right one."""
    z = table(LEG_Z, points[:, 2])
    axis = np.column_stack([table(LEG_AXIS, points[:, 2], column) for column in (1, 2)])
    return np.column_stack([middle_of_leg(body, z) + (points[:, :2] - axis) * table(LEG_SCALE, points[:, 2])[:, None], z])


def on_arm(points: np.ndarray, body: np.ndarray, caf: dict) -> np.ndarray:
    """For the left arm; mirror the right one."""
    middle, way = middle_of_arm(body, caf, table(ARM_SHARE, points[:, 0]))
    up = np.array([0.0, 0.0, 1.0]) - way * way[:, 2:3]
    up /= np.linalg.norm(up, axis=1, keepdims=True)
    side = np.cross(up, way)
    scale = np.interp(points[:, 0], *np.array(ARM_SCALE).T)
    off = [(points[:, column] - table(ARM_AXIS, points[:, 0], column)) * scale for column in (1, 2)]
    return middle + side * off[0][:, None] + up * off[1][:, None]


def ramp(t: np.ndarray, start: float, end: float) -> np.ndarray:
    return human_fit.ramp(t, start, end)


def to_rest(points: np.ndarray, body: np.ndarray, caf: dict) -> np.ndarray:
    """Every point of the sculpture on our body in the rest pose."""
    turn = np.where(points[:, 0] >= 0.0, 1.0, -1.0)[:, None] * np.array([1.0, 0.0, 0.0]) + np.array([0.0, 1.0, 1.0])
    left = points * turn
    arm = ramp(left[:, 0], 0.095, 0.170) * ramp(points[:, 2], 0.70, 0.76)
    leg = 1.0 - ramp(points[:, 2], 0.44, 0.56)
    torso = on_torso(points, body)
    out = torso * (1.0 - leg)[:, None] + on_leg(left, body) * turn * leg[:, None]
    return out * (1.0 - arm)[:, None] + on_arm(left, body, caf) * turn * arm[:, None]
