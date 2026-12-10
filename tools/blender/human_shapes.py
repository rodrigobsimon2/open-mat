"""The base body's morphs: which MPFB human each blend shape is sampled from.

Every shape is a delta from the neutral man (25 years, muscle and weight
0.5, the three ethnicities at a third each), measured after both humans were
laid on the CAF skeleton, so a shape changes volume, never the joints
(operator 09/12/2026: "volume + altura"; height is the original's uniform
scale, height_cm / 185).

How HumanAppearance weighs them (MakeHuman's own interpolation, exact):
- "grid": muscle and weight each pick two of the nodes 0, 0.5, 1 and blend
  them linearly; a node's shape weighs the product of its two blends. The
  male grid has no centre shape (the neutral man); the female grid has one
  (the woman at muscle and weight 0.5).
- "race": the ethnic mix (summing to 1) weighs each race shape directly.
- "age": (age - 0.5) / 0.5 past 25 years, 0 below (approximate; nodes at
  25 and 90 years).
- "face": a slider from -1 to 1 weighs its "_neg" or "_pos" shape.
"""

from __future__ import annotations

from dataclasses import dataclass

NEUTRAL = {"gender": 1.0, "age": 0.5, "muscle": 0.5, "weight": 0.5, "proportions": 0.5, "height": 0.5,
           "cupsize": 0.5, "firmness": 0.5}
THIRDS = {"african": 1 / 3, "asian": 1 / 3, "caucasian": 1 / 3}
NODES = (0.0, 0.5, 1.0)
RACES = ("african", "asian", "caucasian")


@dataclass(frozen=True)
class Shape:
    """A blend shape: sampled human (macros over NEUTRAL, race, targets)
    minus the human it is measured from ("male" neutral or "female")."""

    name: str
    kind: str
    macros: tuple = ()
    race: tuple = ()
    targets: tuple = ()
    base: str = "male"
    params: tuple = ()

    def macro_values(self) -> dict[str, float]:
        return {**NEUTRAL, **dict(self.macros)}

    def race_values(self) -> dict[str, float]:
        return dict(self.race) if self.race else dict(THIRDS)


def node_name(value: float) -> str:
    return {0.0: "min", 0.5: "avg", 1.0: "max"}[value]


def grid(sex: str, gender: float) -> list[Shape]:
    shapes = []
    for muscle in NODES:
        for weight in NODES:
            if sex == "male" and muscle == 0.5 and weight == 0.5:
                continue
            shapes.append(Shape(f"{sex}_muscle_{node_name(muscle)}_weight_{node_name(weight)}", "grid",
                                macros=(("gender", gender), ("muscle", muscle), ("weight", weight)),
                                params=(("sex", sex), ("muscle", muscle), ("weight", weight))))
    return shapes


def races(sex: str, gender: float) -> list[Shape]:
    return [Shape(f"{sex}_race_{race}", "race", macros=(("gender", gender),),
                  race=tuple((r, 1.0 if r == race else 0.0) for r in RACES),
                  base=sex, params=(("sex", sex), ("race", race))) for race in RACES]


def ages() -> list[Shape]:
    return [Shape(f"{sex}_age_old", "age", macros=(("gender", gender), ("age", 1.0)), base=sex,
                  params=(("sex", sex),)) for sex, gender in (("male", 1.0), ("female", 0.0))]


## Face sliders: name -> (targets lowering it, targets raising it). "l-"/"r-"
## pairs are loaded together (the face stays symmetric).
SLIDERS = {
    "head_fat": ("head/head-fat-decr", "head/head-fat-incr"),
    "head_width": ("head/head-scale-horiz-decr", "head/head-scale-horiz-incr"),
    "head_height": ("head/head-scale-vert-decr", "head/head-scale-vert-incr"),
    "head_depth": ("head/head-scale-depth-decr", "head/head-scale-depth-incr"),
    "forehead_height": ("forehead/forehead-scale-vert-decr", "forehead/forehead-scale-vert-incr"),
    "forehead_slope": ("forehead/forehead-trans-backward", "forehead/forehead-trans-forward"),
    "brow_height": ("eyebrows/eyebrows-trans-down", "eyebrows/eyebrows-trans-up"),
    "brow_angle": ("eyebrows/eyebrows-angle-down", "eyebrows/eyebrows-angle-up"),
    "brow_depth": ("eyebrows/eyebrows-trans-backward", "eyebrows/eyebrows-trans-forward"),
    "eye_size": ("eyes/?-eye-scale-decr", "eyes/?-eye-scale-incr"),
    "eye_height": ("eyes/?-eye-trans-down", "eyes/?-eye-trans-up"),
    "eye_spacing": ("eyes/?-eye-trans-in", "eyes/?-eye-trans-out"),
    "eye_opening": ("eyes/?-eye-height2-decr", "eyes/?-eye-height2-incr"),
    "eye_tilt": ("eyes/?-eye-corner1-down", "eyes/?-eye-corner1-up"),
    "eye_fold": ("eyes/?-eye-epicanthus-in", "eyes/?-eye-epicanthus-out"),
    "eye_bags": ("eyes/?-eye-bag-decr", "eyes/?-eye-bag-incr"),
    "nose_width": ("nose/nose-scale-horiz-decr", "nose/nose-scale-horiz-incr"),
    "nose_length": ("nose/nose-scale-vert-decr", "nose/nose-scale-vert-incr"),
    "nose_depth": ("nose/nose-scale-depth-decr", "nose/nose-scale-depth-incr"),
    "nose_bridge": ("nose/nose-hump-decr", "nose/nose-hump-incr"),
    "nose_nostrils": ("nose/nose-flaring-decr", "nose/nose-flaring-incr"),
    "nose_tip": ("nose/nose-point-width-decr", "nose/nose-point-width-incr"),
    "nose_height": ("nose/nose-trans-down", "nose/nose-trans-up"),
    "nose_volume": ("nose/nose-volume-decr", "nose/nose-volume-incr"),
    "cheekbones": ("cheek/?-cheek-bones-decr", "cheek/?-cheek-bones-incr"),
    "cheeks": ("cheek/?-cheek-volume-decr", "cheek/?-cheek-volume-incr"),
    "mouth_width": ("mouth/mouth-scale-horiz-decr", "mouth/mouth-scale-horiz-incr"),
    "mouth_height": ("mouth/mouth-trans-down", "mouth/mouth-trans-up"),
    "lips_upper": ("mouth/mouth-upperlip-volume-decr", "mouth/mouth-upperlip-volume-incr"),
    "lips_lower": ("mouth/mouth-lowerlip-volume-decr", "mouth/mouth-lowerlip-volume-incr"),
    "mouth_corners": ("mouth/mouth-angles-down", "mouth/mouth-angles-up"),
    "chin_width": ("chin/chin-width-decr", "chin/chin-width-incr"),
    "chin_height": ("chin/chin-height-decr", "chin/chin-height-incr"),
    "chin_prominence": ("chin/chin-prominent-decr", "chin/chin-prominent-incr"),
    "jaw": ("chin/chin-bones-decr", "chin/chin-bones-incr"),
    "jaw_forward": ("chin/chin-prognathism-decr", "chin/chin-prognathism-incr"),
    "ear_size": ("ears/?-ear-scale-decr", "ears/?-ear-scale-incr"),
    "ear_flap": ("ears/?-ear-flap-decr", "ears/?-ear-flap-incr"),
    "neck_width": ("neck/neck-scale-horiz-decr", "neck/neck-scale-horiz-incr"),
}
## Whole-head shapes (one-sided, 0 to 1).
HEAD_SHAPES = ("oval", "round", "square", "rectangular", "triangular", "invertedtriangular", "diamond")


def expand(target: str) -> tuple:
    """"eyes/?-eye-scale-incr" -> both sides at weight 1."""
    if "?" not in target:
        return ((target, 1.0),)
    return tuple((target.replace("?", side), 1.0) for side in ("l", "r"))


def faces() -> list[Shape]:
    shapes = []
    for slider, (lower, raise_) in SLIDERS.items():
        shapes.append(Shape(f"face_{slider}_neg", "face", targets=expand(lower), params=(("slider", slider), ("sign", -1))))
        shapes.append(Shape(f"face_{slider}_pos", "face", targets=expand(raise_), params=(("slider", slider), ("sign", 1))))
    for shape in HEAD_SHAPES:
        shapes.append(Shape(f"head_{shape}", "head", targets=((f"head/head-{shape}", 1.0),), params=(("shape", shape),)))
    return shapes


def all_shapes() -> list[Shape]:
    """Every blend shape of the base body, in export order."""
    return grid("male", 1.0) + races("male", 1.0) + grid("female", 0.0) + races("female", 0.0) + ages() + faces()


## The neutral humans the shapes are measured from.
BASES = {"male": Shape("male", "base"), "female": Shape("female", "base", macros=(("gender", 0.0),))}


def self_check() -> None:
    shapes = all_shapes()
    names = [shape.name for shape in shapes]
    assert len(names) == len(set(names)), "duplicate shape names"
    assert sum(shape.kind == "grid" for shape in shapes) == 17
    assert expand("eyes/?-eye-scale-incr") == (("eyes/l-eye-scale-incr", 1.0), ("eyes/r-eye-scale-incr", 1.0))
    assert races("male", 1.0)[0].race_values() == {"african": 1.0, "asian": 0.0, "caucasian": 0.0}
    print("human_shapes: ok")


if __name__ == "__main__":
    self_check()
