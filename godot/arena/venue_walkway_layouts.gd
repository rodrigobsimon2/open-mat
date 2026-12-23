class_name VenueWalkwayLayouts
extends RefCounted
## The walkable areas of each career venue, drawn on the occupancy map of its
## geometry (props between 6 cm and 2 m high, run_venue_walkway_tests.gd keeps
## every area clear): a warm-up area off the field of play, a lane to the mat
## in play and a lane to the front of the awards podium.
## Example: var way: VenueWalkway = VenueWalkwayLayouts.ibjjf()

## Lanes are wide enough for one athlete and an official beside him.
const LANE_M: float = 1.2
## ADCC combat area: 8 x 8 m.
const ADCC_COMBAT_HALF_M: float = 4.0


## Between the two ADCC mat columns: the lane, and how far it widens toward
## the active column's combat edge to get around a corner chair.
const ADCC_LANE_X: Vector2 = Vector2(5.15, 6.05)
const ADCC_DETOUR_X: float = 4.1
const ADCC_DETOUR_REACH_M: float = 1.0
## A seated coach's knees reach this far toward his mat, and the room kept round him.
const ADCC_KNEES_M: float = 0.15
const ADCC_SEAT_ROOM_M: float = 0.2
const MIN_PASS_M: float = 0.3
## Half the floor an IBJJF corner scoreboard blocks (its stand is 1 m across the diagonal).
const MONITOR_HALF_M: float = 0.5


static func _adcc_column_edge(way: VenueWalkway) -> void:
	## Lane from the mat in play to the podium between the two columns (the
	## combat areas end at x 4.0 and 7.2). The corner chairs of both columns
	## (AdccHallProps, diagonal corners) stand in it, so it is cut in z
	## strips around them; near a chair it widens to 10 cm off the combat
	## edge so the walk can go round.
	var chairs: Array[Rect2] = _adcc_lane_chairs()
	var cuts: Array[float] = [0.0, 36.2]
	for chair: Rect2 in chairs:
		cuts.append_array([chair.position.y, chair.end.y, chair.position.y - ADCC_DETOUR_REACH_M, chair.end.y + ADCC_DETOUR_REACH_M])
	cuts = cuts.filter(func(z: float) -> bool: return z >= 0.0 and z <= 36.2)
	cuts.sort()
	for index: int in range(cuts.size() - 1):
		var strip: Vector2 = Vector2(cuts[index], cuts[index + 1])
		if strip.y - strip.x < 0.01:
			continue
		for span: Vector2 in _free_spans(strip, chairs):
			way.add_area("column_edge_%d_%.1f" % [index, span.x], Vector2(span.x, strip.x), Vector2(span.y, strip.y))


static func _adcc_lane_chairs() -> Array[Rect2]:
	var chairs: Array[Rect2] = []
	var half: Vector2 = Vector2.ONE * AdccHallProps.CHAIR_HALF_M
	for center: Vector2 in AdccArenaVenue.centers():
		for side: float in [-1.0, 1.0]:
			var chair: Vector2 = center - AdccArenaVenue.ACTIVE_CENTER + AdccHallProps.CHAIR_OFFSET * side
			if chair.x + half.x > ADCC_DETOUR_X and chair.x - half.x < ADCC_LANE_X.y:
				chairs.append(Rect2(chair - half, half * 2.0))
	return chairs


static func _free_spans(strip: Vector2, chairs: Array[Rect2]) -> Array[Vector2]:
	## x spans of the lane free of chairs over the z strip.
	var near: bool = false
	var blocked: Array[Vector2] = []
	for chair: Rect2 in chairs:
		near = near or (strip.y > chair.position.y - ADCC_DETOUR_REACH_M and strip.x < chair.end.y + ADCC_DETOUR_REACH_M)
		if strip.y > chair.position.y and strip.x < chair.end.y:
			blocked.append(Vector2(chair.position.x, chair.end.x))
	blocked.sort_custom(func(a: Vector2, b: Vector2) -> bool: return a.x < b.x)
	var spans: Array[Vector2] = []
	var from: float = ADCC_DETOUR_X if near else ADCC_LANE_X.x
	for block: Vector2 in blocked:
		if block.x - from >= MIN_PASS_M:
			spans.append(Vector2(from, block.x))
		from = maxf(from, block.y)
	if ADCC_LANE_X.y - from >= MIN_PASS_M:
		spans.append(Vector2(from, ADCC_LANE_X.y))
	return spans


static func ibjjf() -> VenueWalkway:
	## Warm-up behind the front barricade on the right, in through its gap,
	## along the front band of the mat block; the awards gap on the left.
	var way: VenueWalkway = VenueWalkway.new()
	way.floor_height = -IbjjfPavilion.MAT_THICKNESS_M
	way.add_level(IbjjfPavilion.BLOCK_MIN, IbjjfPavilion.BLOCK_MAX, IbjjfPavilion.MAT_TOP_Y)
	var warmup_x: float = IbjjfPavilionProps.WARMUP_GAP_X
	# Operator 13/12/2026 ("aumente as áreas caminháveis"): the warm-up takes
	# the whole right end of the front walkway, to the steel barrier.
	way.add_area(VenueWalkway.WARMUP, Vector2(14.2, 6.5), Vector2(29.2, 10.0))
	way.add_area("side_nook", Vector2(26.7, 2.7), Vector2(29.2, 6.6))
	way.add_area("warmup_gap", Vector2(warmup_x - 0.8, 3.2), Vector2(warmup_x + 0.8, 6.6))
	# The safety band of the front mats, outside their combat areas (z 3.5):
	# the technical seats sit on the block edge (z 4.5-5.0) at every corner.
	way.add_area("front_band", Vector2(-25.8, IbjjfPavilion.COMBAT_HALF_M + 0.1), Vector2(warmup_x + 0.8, 4.3))
	# Round the mat block: past the scoring tables on the left, along the back
	# of the mats and into the bullpen behind the drapes.
	way.add_area("west_lane", Vector2(-25.8, -14.0), Vector2(-24.2, 4.3))
	way.add_area("back_band", Vector2(-25.8, -14.0), Vector2(6.4, -13.56))
	way.add_area("bullpen_gate", Vector2(-7.4, -17.0), Vector2(-6.15, -13.9))
	way.add_area("bullpen", Vector2(-13.9, -19.0), Vector2(3.9, -17.1))
	way.add_area(VenueWalkway.MAT, Vector2(-4.2, -4.2), Vector2(4.2, 4.2))
	var podium: Vector3 = IbjjfHallSignage.PODIUM_SPOT
	way.add_area(VenueWalkway.PODIUM, Vector2(podium.x - 2.5, 3.2), Vector2(podium.x + 2.5, 6.8))
	# Past the podium's right end to the second way out (VenueLife.EXITS), through the gap
	# of the yellow barricade.
	# Two pieces: the awards backdrop is 5.6 m wide and its end stands at z 8.45.
	# Operator 19/12/2026: beside the podium mark the press board crossed "uma pontinha do
	# tatame e uma grade amarela" (the barricade starts again 4 m from the podium, at z 5.8).
	# The press stands behind the barricade line, at the podium's left end.
	way.press_mark = Vector2(podium.x - 2.9, 7.0)
	way.add_area("podium_exit", Vector2(podium.x + 2.3, 4.5), Vector2(-14.95, 8.0))
	way.add_area("podium_door", Vector2(podium.x + 3.0, 7.9), Vector2(-14.95, 8.9))
	# To the vendor tents (operator 10/12/2026): between two mat columns,
	# beside the corner chairs and monitors, out through the gap in the back
	# boards and along the front of the sales tables.
	var gate: Vector2 = IbjjfHallSignage.VENDOR_GAP_X
	way.add_area("vendor_lane", Vector2(5.85, -15.2), Vector2(6.4, 4.3))
	way.shop_mark = Vector2(IbjjfPavilionProps.TENT_XS[IbjjfPavilionProps.SHOP_INDEX], IbjjfPavilionProps.TENT_Z + 2.6)
	way.add_area("vendor_gate", Vector2(5.85, way.shop_mark.y), Vector2(gate.y - 0.6, -15.0))
	way.add_area("vendor_row", Vector2(5.85, way.shop_mark.y), Vector2(29.0, -19.5))
	way.add_area("vendor_corner", Vector2(26.6, way.shop_mark.y), Vector2(29.2, -13.0))
	# The whole mat block is floor to walk on, the yellow bands and the blue squares of the
	# free mats; only the squares where two athletes are fighting stay shut (operator
	# 13/12/2026: "só me deixa caminhar pela área amarela do tatame, deixe eu andar pelo
	# canto na área azul, o que eu não posso fazer é entrar lá onde tem 2 atletas lutando").
	# The dark blue strips between the mats and round the block too: he saw floor there and
	# could not step on it (same day: "ainda tem colisões invisíveis, e eu não posso andar
	# pela parte do canto azul do tatame").
	way.add_area("mat_block", IbjjfPavilion.BLOCK_MIN, IbjjfPavilion.BLOCK_MAX)
	way.floors.append(Rect2(IbjjfPavilion.HALL_MIN, IbjjfPavilion.HALL_MAX - IbjjfPavilion.HALL_MIN).grow(-0.3))
	for mat: Vector2 in IbjjfMatDetails.mat_centers():
		# The scoreboard on its stand at the corner of each mat, and no more floor than it takes.
		var monitor: Vector2 = mat + Vector2(IbjjfMatDetails.CORNER_M, -IbjjfMatDetails.CORNER_M)
		way.blocked.append(Rect2(monitor, Vector2.ZERO).grow(MONITOR_HALF_M))
	var fought: Array[Vector2] = []
	fought.assign(IbjjfBackgroundBouts.MAT_CENTERS)
	way.block_mats(fought, IbjjfPavilion.COMBAT_HALF_M)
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
	# Operator 13/12/2026: the whole floor. Inside the barricades around the
	# six octagons, out the open back between the scoring tables to the tent
	# row, and round the outside of the barricades to the front of the stand.
	way.add_area("infield", Vector2(-19.6, -18.3), Vector2(19.6, 6.2))
	var gaps: PackedVector2Array = [Vector2(-19.6, -10.4), Vector2(-7.6, 1.6), Vector2(4.4, 13.6), Vector2(16.4, 19.6)]
	for index: int in gaps.size():
		way.add_area("back_gap_%d" % index, Vector2(gaps[index].x, -20.7), Vector2(gaps[index].y, -18.2))
	way.add_area("tent_row", Vector2(-25.5, -21.9), Vector2(25.5, -20.6))
	way.add_area("west_walk", Vector2(-25.5, -21.9), Vector2(-21.4, 9.1))
	way.add_area("east_walk", Vector2(21.4, -21.9), Vector2(25.5, 16.3))
	way.add_area("front_walk", Vector2(-12.0, 13.0), Vector2(25.5, 16.3))
	# The grey floor to the foot of the stands, and to the front one past its edge.
	way.floors.append(Rect2(UfcOpensVenue.FLOOR_MIN, Vector2(64.0, 45.2)).grow(-0.1))
	# The two back corners between the stands, out to the arena wall and its exit doors.
	var shell: Rect2 = UfcOpensStands.shell_bounds().grow(-0.2)
	for x: float in [shell.position.x, UfcOpensVenue.FLOOR_MAX.x - 5.0]:
		way.floors.append(Rect2(x, shell.position.y, 18.0, 14.0))
	way.block_mats(UfcOpensVenue.centers(), UfcOpensVenue.OCTAGON_APOTHEM_M)
	way.octagons = true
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
	way.add_area("bottom_lane", Vector2(-2.6, 35.8), Vector2(18.8, 36.8))
	# Operator 13/12/2026: round the mat island. Outside both columns (between
	# the corner chairs and the officials' desks), under the LED backdrop,
	# across between mat rows and the open floor left of the podium.
	way.add_area("west_lane", Vector2(-7.4, -28.4), Vector2(-5.7, 34.7))
	way.add_area("north_floor", Vector2(-7.4, -28.4), Vector2(18.8, -25.6))
	way.add_area("east_lane", Vector2(16.7, -28.4), Vector2(18.8, 36.8))
	way.add_area("cross_14", Vector2(-7.4, 14.0), Vector2(5.2, 14.45))
	way.add_area("cross_24", Vector2(-7.4, 24.0), Vector2(5.2, 24.45))
	way.add_area("south_west", Vector2(-10.9, 34.6), Vector2(-3.1, 40.2))
	way.add_area("south_link", Vector2(-3.2, 35.8), Vector2(-2.5, 36.8))
	_adcc_column_edge(way)
	way.add_area("mat_entry", Vector2(4.0, -0.6), Vector2(6.05, 0.6))
	way.add_area(VenueWalkway.MAT, Vector2(-4.5, -4.5), Vector2(4.5, 4.5))
	way.add_area(VenueWalkway.PODIUM, Vector2(-2.6, 35.2), Vector2(2.6, 36.8))
	# The concrete floor inside the hall's walls.
	way.floors.append(Rect2(Vector2(-17.2, -30.7), Vector2(45.6, 71.5)))
	var others: Array[Vector2] = []
	for center: Vector2 in AdccArenaVenue.centers():
		others.append(center - AdccArenaVenue.ACTIVE_CENTER)
	way.block_mats(others, ADCC_COMBAT_HALF_M)
	way.warmup_start = Vector2(12.5, 38.2)
	way.warmup_facing = Vector2(-1, -0.2).normalized()
	var podium_z: float = AdccHallProps.PODIUM_SPOT.z - AdccArenaVenue.ACTIVE_CENTER.y
	way.podium_mark = Vector2(0.0, podium_z - AwardsPodium.SIZE.z * 0.5 - 0.7)
	# Operator 19/12/2026: the press board stood "em cima do tatame", and the reporter, in
	# sneakers, with half of each foot on it. Beside the podium mark is the edge of the mat
	# island (z 36.28); the press goes to the concrete east of the podium.
	way.press_mark = Vector2(3.4, podium_z - 0.2)
	way.blocked.append_array(_adcc_corner_seats())
	return way


static func _adcc_corner_seats() -> Array[Rect2]:
	## Every corner chair with the knees of who sits on it (he faces his mat) and a
	## shoulder of room: the walker used to brush through both.
	var seats: Array[Rect2] = []
	for center: Vector2 in AdccArenaVenue.centers():
		for side: float in [-1.0, 1.0]:
			var chair: Vector2 = center - AdccArenaVenue.ACTIVE_CENTER + AdccHallProps.CHAIR_OFFSET * side
			var knees: Vector2 = chair - Vector2(side, side) * ADCC_KNEES_M
			seats.append(Rect2(knees, Vector2.ZERO).grow(AdccHallProps.CHAIR_HALF_M + ADCC_SEAT_ROOM_M))
	return seats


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
	# Operator 13/12/2026: all the black deck round the three mats, and the
	# arena floor between the stage and the podium.
	way.add_area("deck_east", at.call(6.6, -21.6), at.call(8.7, 21.6))
	way.add_area("deck_west", at.call(-8.7, -21.6), at.call(-6.6, 21.6))
	way.add_area("deck_north", at.call(-8.7, -21.6), at.call(8.7, -17.5))
	way.add_area("deck_south", at.call(-8.7, 17.5), at.call(8.7, 21.6))
	way.add_area("deck_gap_1", at.call(-8.7, -7.7), at.call(8.7, -4.8))
	way.add_area("deck_gap_2", at.call(-8.7, 4.8), at.call(8.7, 7.7))
	way.add_area("floor_east", at.call(2.1, -31.9), at.call(13.8, -27.5))
	way.add_area("floor_podium", at.call(9.1, -27.6), at.call(13.8, -23.3))
	way.add_area("deck_entry", Vector2(4.4, -0.6), Vector2(7.3, 0.6))
	way.add_area(VenueWalkway.MAT, Vector2(-4.5, -4.5), Vector2(4.5, 4.5))
	way.add_area("runway_exit", at.call(1.2, -28.2), at.call(4.0, -26.8))
	way.add_area(VenueWalkway.PODIUM, at.call(3.5, -27.6), at.call(8.5, -25.3))
	# Backstage, the arena floor between the LED rails and the deck (a ledge: VenueWalkway.LEDGE_M).
	way.floors.append(Rect2(at.call(-19.0, -48.0), Vector2(38.0, 89.0)))  # down to the door at the far end
	var mats: Array[Vector2] = []
	for number: int in range(1, 4):
		mats.append(at.call(0.0, (number - 2) * AdccWorldsVenue.PITCH))
	way.block_mats(mats, ADCC_COMBAT_HALF_M)
	way.warmup_start = at.call(0.0, -42.0)
	way.warmup_facing = Vector2(0, 1)
	way.podium_mark = at.call(6.0, -24.5 - AwardsPodium.SIZE.z * 0.5 - 0.7)
	return way
