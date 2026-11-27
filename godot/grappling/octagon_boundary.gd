class_name OctagonBoundary
extends RefCounted
## Exact 8-wall octagon boundary math mirroring octagon.ycx (apothem 4.63 m)
## and cage sensor table 0x82154e58 (4.60 m) / inner margin 0x833338e0 (4.50 m).

const WALL_APOTHEM_M: float = 4.63
## Active venue limit: the original octagon cage by default; the bowl venue sets
## its ramp-top limit (BowlArenaVenue). Same eight face normals in both venues.
static var apothem_m: float = WALL_APOTHEM_M
const CAGE_SENSOR_RADIUS_M: float = 4.60
const INNER_MARGIN_M: float = 4.50
const CAGE_TRIGGER_DIST_M: float = 0.55

const WALL_NORMALS: Array[Vector2] = [
	Vector2(1.0, 0.0),
	Vector2(-1.0, 0.0),
	Vector2(0.0, 1.0),
	Vector2(0.0, -1.0),
	Vector2(0.70710678, 0.70710678),
	Vector2(0.70710678, -0.70710678),
	Vector2(-0.70710678, 0.70710678),
	Vector2(-0.70710678, -0.70710678),
]


static func distance_to_nearest_wall(world_pos: Vector3) -> float:
	## Signed distance inside the 8-plane octagon (positive = inside, <= 0 = at/past wall).
	var xz: Vector2 = Vector2(world_pos.x, world_pos.z)
	var min_dist: float = apothem_m
	for normal: Vector2 in WALL_NORMALS:
		var dist: float = apothem_m - xz.dot(normal)
		if dist < min_dist:
			min_dist = dist
	return min_dist


static func is_against_cage(world_pos: Vector3) -> bool:
	## True when a fighter is close enough to trigger CAGE_STAND / CLINCH_*_CAGE.
	return distance_to_nearest_wall(world_pos) <= CAGE_TRIGGER_DIST_M


static func clamp_inside(world_pos: Vector3, body_radius_m: float = 0.30) -> Vector3:
	## Project a world position back inside all 8 octagon planes.
	var xz: Vector2 = Vector2(world_pos.x, world_pos.z)
	var limit: float = apothem_m - body_radius_m
	for normal: Vector2 in WALL_NORMALS:
		var proj: float = xz.dot(normal)
		if proj > limit:
			xz -= normal * (proj - limit)
	return Vector3(xz.x, world_pos.y, xz.y)
