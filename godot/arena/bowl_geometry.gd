class_name BowlGeometry
extends RefCounted
## Bowl venue (UFC BJJ "The Bowl": sunken pit whose graduated walls return the
## action to the centre; no official measurements published, 24/11/2026).
## Adapted: flat centre = the original game's octagon fighting area (apothem
## 4.63 m, octagon.ycx; ~30 ft like the UFC cage), 1.5 m graduated walls rising
## 0.90 m, rim to 6.43 m. The operator's package (centre 3.21 m) set the shape;
## the studio scales by STUDIO_SCALE. Face normals = OctagonBoundary.WALL_NORMALS.
## Example: BowlGeometry.floor_height(Vector2(5.5, 0.0)) -> wall height (m).

const CENTER_APOTHEM_M: float = 4.63
const RAMP_APOTHEM_M: float = 6.13
const HALF_WIDTH_M: float = 6.43
const RAMP_HEIGHT_M: float = 0.90
const RAMP_EXPONENT: float = 1.85
const PACKAGE_CENTER_APOTHEM_M: float = 3.21
const STUDIO_SCALE: float = CENTER_APOTHEM_M / PACKAGE_CENTER_APOTHEM_M
const RAMP_STEPS: int = 18
## Studio floor outside the bowl (build_bowl_arena.gd PisoExterno top): the
## rim stands 1.43 m above it, chest-high for someone standing behind it.
const OUTER_FLOOR_Y_M: float = -0.47 * STUDIO_SCALE + 0.15


static func apothem_distance(xz: Vector2) -> float:
	## Octagonal "radius": the largest projection on the eight face normals.
	var distance: float = 0.0
	for normal: Vector2 in OctagonBoundary.WALL_NORMALS:
		distance = maxf(distance, xz.dot(normal))
	return distance


static func floor_height(xz: Vector2) -> float:
	var distance: float = apothem_distance(xz)
	if distance <= CENTER_APOTHEM_M:
		return 0.0
	if distance >= RAMP_APOTHEM_M:
		return RAMP_HEIGHT_M
	return ramp_height((distance - CENTER_APOTHEM_M) / (RAMP_APOTHEM_M - CENTER_APOTHEM_M))


static func ramp_height(t: float) -> float:
	## Same curve as the package generator's perfil(): RAMP_HEIGHT * t^1.85.
	return RAMP_HEIGHT_M * pow(clampf(t, 0.0, 1.0), RAMP_EXPONENT)


static func lift_for(spheres: Array[Vector4]) -> float:
	## Vertical shift that rests the lowest-reaching contact sphere on the bowl.
	var lift: float = -INF
	for sphere: Vector4 in spheres:
		lift = maxf(lift, floor_height(Vector2(sphere.x, sphere.z)) - (sphere.y - sphere.w))
	return lift
