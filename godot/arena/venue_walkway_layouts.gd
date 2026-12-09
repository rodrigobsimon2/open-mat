class_name VenueWalkwayLayouts
extends RefCounted
## The walkable areas of each career venue, drawn on the occupancy map of its
## geometry (props between 6 cm and 2 m high, run_venue_walkway_tests.gd keeps
## every area clear): a warm-up area off the field of play, a lane to the mat
## in play and a lane to the front of the awards podium.
## Example: var way: VenueWalkway = VenueWalkwayLayouts.ibjjf()

## Lanes are wide enough for one athlete and an official beside him.
const LANE_M: float = 1.2


static func ibjjf() -> VenueWalkway:
	## Warm-up behind the front barricade on the right, in through its gap,
	## along the front band of the mat block; the awards gap on the left.
	var way: VenueWalkway = VenueWalkway.new()
	way.floor_height = -IbjjfPavilion.MAT_THICKNESS_M
	way.add_level(IbjjfPavilion.BLOCK_MIN, IbjjfPavilion.BLOCK_MAX, IbjjfPavilion.MAT_TOP_Y)
	var warmup_x: float = IbjjfPavilionProps.WARMUP_GAP_X
	way.add_area(VenueWalkway.WARMUP, Vector2(14.2, 6.5), Vector2(25.0, 10.0))
	way.add_area("warmup_gap", Vector2(warmup_x - 0.8, 3.2), Vector2(warmup_x + 0.8, 6.6))
	# The safety band of the front mats: the technical seats sit on the
	# block edge (z 4.5-5.0) at every mat corner.
	way.add_area("front_band", Vector2(-22.0, 3.2), Vector2(warmup_x + 0.8, 4.3))
	way.add_area(VenueWalkway.MAT, Vector2(-4.2, -4.2), Vector2(4.2, 4.2))
	var podium: Vector3 = IbjjfHallSignage.PODIUM_SPOT
	way.add_area(VenueWalkway.PODIUM, Vector2(podium.x - 2.5, 3.2), Vector2(podium.x + 2.5, 6.8))
	way.warmup_start = Vector2(21.0, 8.4)
	way.warmup_facing = Vector2(-1, -0.4).normalized()
	way.podium_mark = Vector2(podium.x, podium.z - AwardsPodium.SIZE.z * 0.5 - 0.7)
	return way


static func ufc_opens() -> VenueWalkway:
	## Warm-up on the floor left of the podium, through a gap in the front
	## barricade to the octagon; the podium faces the front stand.
	var way: VenueWalkway = VenueWalkway.new()
	way.floor_height = -UfcOpensVenue.MAT_THICKNESS_M
	var field: Rect2 = UfcOpensVenue.mat_field()
	way.add_level(field.position, field.end, 0.0)
	var gate: float = UfcOpensProps.ENTRANCE_X
	var front: float = UfcOpensProps.barricade_line().end.y
	way.add_area(VenueWalkway.WARMUP, Vector2(-26.0, 10.0), Vector2(-12.0, 15.5))
	# The lane passes the podium on its left: the banner stands behind it.
	way.add_area("outer_lane", Vector2(-26.0, front + 0.5), Vector2(-3.2, front + 0.5 + LANE_M))
	way.add_area("gate", Vector2(gate - 0.7, 3.0), Vector2(gate + 0.7, front + 0.6))
	way.add_area(VenueWalkway.MAT, Vector2(-4.5, -4.5), Vector2(4.5, 4.5))
	way.add_area("podium_side", Vector2(-4.4, front + 0.5), Vector2(-3.1, 12.8))
	way.add_area(VenueWalkway.PODIUM, Vector2(-3.2, 11.2), Vector2(2.6, 12.8))
	way.warmup_start = Vector2(-20.0, 13.0)
	way.warmup_facing = Vector2(1, -0.3).normalized()
	way.podium_mark = Vector2(0.0, 10.5 + AwardsPodium.SIZE.z * 0.5 + 0.7)
	return way


static func adcc() -> VenueWalkway:
	## Warm-up on the open floor right of the podium, past the last mat row,
	## then up the inner edge of the mat column to the mat in play.
	var way: VenueWalkway = VenueWalkway.new()
	way.floor_height = -0.05
	for column: float in [0.0, 2.0 * AdccArenaVenue.COLUMN_X]:
		way.add_level(Vector2(column - 4.7, -25.5), Vector2(column + 4.7, 35.0), 0.0)
	way.add_area(VenueWalkway.WARMUP, Vector2(6.5, 36.0), Vector2(15.5, 40.0))
	# Clear of the corner chair of the last row (backrest to z 35.7).
	way.add_area("bottom_lane", Vector2(-2.6, 35.8), Vector2(15.5, 36.8))
	way.add_area("column_edge", Vector2(3.4, 0.0), Vector2(4.5, 36.2))
	way.add_area(VenueWalkway.MAT, Vector2(-4.5, -4.5), Vector2(4.5, 4.5))
	way.add_area(VenueWalkway.PODIUM, Vector2(-2.6, 35.2), Vector2(2.6, 36.8))
	way.warmup_start = Vector2(12.5, 38.2)
	way.warmup_facing = Vector2(-1, -0.2).normalized()
	var podium_z: float = AdccHallProps.PODIUM_SPOT.z - AdccArenaVenue.ACTIVE_CENTER.y
	way.podium_mark = Vector2(0.0, podium_z - AwardsPodium.SIZE.z * 0.5 - 0.7)
	return way


static func adcc_worlds(active: int) -> VenueWalkway:
	## The Worlds walkout: warm-up behind the LED stage, through the gap
	## between its wings, down the runway to the deck. The podium stands on
	## the arena floor beside the runway (a 25 cm step off its side).
	var way: VenueWalkway = VenueWalkway.new()
	way.floor_height = -0.5
	var shift: float = (2 - active) * AdccWorldsVenue.PITCH
	var at: Callable = func(x: float, z: float) -> Vector2: return Vector2(x, z + shift)
	way.add_level(at.call(-9.0, -22.0), at.call(9.0, 22.0), -0.05)
	for number: int in range(1, 4):
		var z: float = (number - 2) * AdccWorldsVenue.PITCH
		way.add_level(at.call(-5.0, z - 5.0), at.call(5.0, z + 5.0), 0.0)
	var ramp: Vector2 = AdccWorldsProduction.RAMP_Z
	way.add_level(at.call(-1.6, ramp.x), at.call(1.6, ramp.y), -0.5, -0.05)
	way.add_area(VenueWalkway.WARMUP, at.call(-8.0, -47.0), at.call(8.0, -37.0))
	way.add_area("stage_gap", at.call(-1.3, -37.5), at.call(1.3, ramp.x))
	way.add_area("runway", at.call(-1.3, ramp.x - 0.1), at.call(1.3, ramp.y + 1.2))
	# Along the deck beside the mats, not across the other bouts.
	# Outside the corner chairs (x 5.6-5.8) of each mat.
	way.add_area("deck_turn", at.call(-1.3, ramp.y), at.call(7.3, ramp.y + 1.2))
	way.add_area("deck_side", Vector2(6.1, ramp.y + shift), Vector2(7.3, 0.6))
	way.add_area("deck_entry", Vector2(4.4, -0.6), Vector2(7.3, 0.6))
	way.add_area(VenueWalkway.MAT, Vector2(-4.5, -4.5), Vector2(4.5, 4.5))
	way.add_area("runway_exit", at.call(1.2, -28.2), at.call(4.0, -26.8))
	way.add_area(VenueWalkway.PODIUM, at.call(3.5, -27.6), at.call(8.5, -25.3))
	way.warmup_start = at.call(0.0, -42.0)
	way.warmup_facing = Vector2(0, 1)
	way.podium_mark = at.call(6.0, -24.5 - AwardsPodium.SIZE.z * 0.5 - 0.7)
	return way
