class_name StandingRange
extends RefCounted
## How well measured a standing entry is. Each entry has a reach and a sweet
## spot: the distance its original clips were authored for (StandingEntry
## gap_m) or, for grips, an arm's length inside the reach. The range meter
## shows it like a 2K shot meter (operator 03/12/2026) and the measure decides
## how long the defender has to react.
## Example: StandingRange.quality("takedown", route, 1.3) -> Quality.GOOD

enum Quality { TOO_CLOSE, GOOD, EDGE, TOO_FAR }

const CLINCH_REACH_M: float = 1.28
const SHOT_REACH_M: float = 1.80
## Half width of the sweet spot around an entry's authored distance.
const SWEET_HALF_WIDTH_M: float = 0.20
## A grip is well measured this far inside its reach (bent arm, not a lunge).
const GRIP_SWEET_INSET_M: float = 0.18
## Frames added to the defender's block window (GrapplingArena.defense_window_for).
const GOOD_WINDOW_FRAMES: int = -4
const EDGE_WINDOW_FRAMES: int = 3


static func reach(slot: String, route: Dictionary) -> float:
	return float(route.get("max_range_m", SHOT_REACH_M if slot == "takedown" else CLINCH_REACH_M))


static func minimum(route: Dictionary) -> float:
	return float(route.get("min_range_m", 0.0))


static func sweet_spot(slot: String, route: Dictionary) -> Vector2:
	## (near, far) in metres. sweet_spot("takedown", shot) -> (1.10, 1.50)
	var near: float = minimum(route)
	var far: float = reach(slot, route)
	if not StandingEntry.has_entry(route):
		return Vector2(near, maxf(near, far - GRIP_SWEET_INSET_M))
	var gap: float = float((route["entry"] as Dictionary).get("gap_m", (near + far) * 0.5))
	return Vector2(maxf(near, gap - SWEET_HALF_WIDTH_M), minf(far, gap + SWEET_HALF_WIDTH_M))


static func quality(slot: String, route: Dictionary, distance_m: float) -> Quality:
	if distance_m > reach(slot, route):
		return Quality.TOO_FAR
	if distance_m < minimum(route):
		return Quality.TOO_CLOSE
	var sweet: Vector2 = sweet_spot(slot, route)
	if distance_m >= sweet.x and distance_m <= sweet.y:
		return Quality.GOOD
	return Quality.EDGE


static func window_frames(measure: Quality) -> int:
	## A well-measured entry is read later; a stretched one is seen coming.
	match measure:
		Quality.GOOD:
			return GOOD_WINDOW_FRAMES
		Quality.EDGE:
			return EDGE_WINDOW_FRAMES
	return 0
