class_name VenueWalkway
extends RefCounted
## Where the athlete may walk in a career venue (operator, 09/12/2026: "deixa
## as arenas caminháveis, somente área de aquecimento, ida até o MAT, e ir até
## o pódio"; the UFC BJJ bowl stays out). Each area is a rectangle on the floor
## plane (x, z), in arena space (the mat in play is at the origin, play_on); the walker
## may stand anywhere inside their union. Floor height comes from `levels`:
## the highest level under a point wins, ramps rise linearly along z.
## Besides the traced areas, `floors` are the whole floor of the hall: he walks anywhere on
## them that nothing stands on (operator 13/12/2026: "revise todas as arenas e remova
## colisões invisíveis"; the traced lanes left most of the floor he could see shut). What
## stands there comes from the venue's own geometry, baked by
## tools/build_walkway_obstacles.gd into one bitmap a venue (assets/venues/walkway/).
## Example:
##   var way: VenueWalkway = VenueWalkway.for_rules(BoutRules.named("ibjjf_open"))
##   if way != null and way.contains(Vector2(18, 8)): print(way.floor_y(Vector2(18, 8)))

const WARMUP: String = "warmup"
const MAT: String = "mat"
const PODIUM: String = "podium"
## Headings tried to each side of a blocked step, nearest first (rad).
const SLIDE_ANGLES: PackedFloat32Array = [0.3, -0.3, 0.6, -0.6, 0.9, -0.9, 1.2, -1.2]
const OBSTACLE_CELL_M: float = 0.2
const OBSTACLE_DIR: String = "res://assets/venues/walkway/"
const ORIGIN_META: StringName = &"origin"
## A step higher than this is a ledge he does not climb or drop from (the Worlds deck).
const LEDGE_M: float = 0.3
## The walk to the mat starts this near it at most (near_start); calibration.
const NEAR_START_M: float = 9.0
const NEAR_START_TURNS: int = 16
const WALK_PACE_M: float = 0.25

## name -> Rect2 on (x, z).
var areas: Dictionary = {}
## The open floor of the hall, walkable where `obstacles` is clear.
var floors: Array[Rect2] = []
## A bit a cell of OBSTACLE_CELL_M from `obstacle_origin`: set where something stands.
## None baked (null): the floors stay shut.
var obstacles: BitMap
var obstacle_origin: Vector2 = Vector2.ZERO
## Furniture inside the areas (WarmupArea.footprints): not walkable.
var blocked: Array[Rect2] = []
## Combat areas of the other mats (operator 09/12/2026: "to conseguindo entrar
## em alguns tatames que estão havendo lutas"): never walkable, whatever the
## areas say.
var fight_areas: Array[Rect2] = []
## The combat areas are octagons of that apothem, not squares (UFC BJJ Opens): the
## corners of the square were floor he could see and not step on.
var octagons: bool = false
## [Rect2, y at rect.position.y, y at rect.end.y] (a flat level repeats y).
var levels: Array[Array] = []
var floor_height: float = -0.05
## Where the walk-in starts, inside the warm-up area, and the way he faces.
var warmup_start: Vector2 = Vector2.ZERO
var warmup_facing: Vector2 = Vector2(0, -1)
## Point in front of the podium where he waits for the ceremony.
var podium_mark: Vector2 = Vector2.ZERO
## Where the athlete stops to talk to the press, where the hall sets one aside
## (PushPressReporter.mark; INF: beside the podium mark).
var shop_mark: Vector2 = Vector2.INF
var press_mark: Vector2 = Vector2.INF
## Points in front of the exit doors, where he leaves the event (VenueLife.EXITS).
var exit_marks: Array[Vector2] = []


## The areas that belong to the mat in play, whichever it is (play_on).
const MAT_AREAS: PackedStringArray = [MAT, "mat_entry"]


static func for_rules(rules: BoutRules) -> VenueWalkway:
	## The walkway of a ruleset's venue in arena space (the mat this bout is called to at
	## the origin), or null where nobody walks (the bowl).
	var way: VenueWalkway = for_hall(rules)
	if way != null:
		way.play_on(EventVenue.mat_center(rules))
	return way


func play_on(mat: Vector2) -> void:
	## The bout is on the mat at `mat` of the hall (EventVenue.play_on): everything moves
	## the other way, the mat's own areas stay at the origin, and the default mat, now a
	## neighbour, is fenced in its place.
	## Example: way.play_on(Vector2(-12, 0)); way.exit_marks[0].x is 12 m more
	if mat.is_zero_approx():
		return
	for label: String in areas:
		if not label in MAT_AREAS:
			areas[label] = _moved(areas[label], -mat)
	for index: int in floors.size():
		floors[index] = _moved(floors[index], -mat)
	for index: int in blocked.size():
		blocked[index] = _moved(blocked[index], -mat)
	for index: int in fight_areas.size():
		var there: Rect2 = _moved(fight_areas[index], -mat)
		fight_areas[index] = _moved(there, -mat) if there.get_center().is_zero_approx() else there
	for level: Array in levels:
		level[0] = _moved(level[0], -mat)
	for index: int in exit_marks.size():
		exit_marks[index] -= mat
	warmup_start -= mat
	podium_mark -= mat
	press_mark -= mat
	shop_mark -= mat
	obstacle_origin -= mat


static func _moved(rect: Rect2, by: Vector2) -> Rect2:
	return Rect2(rect.position + by, rect.size)


static func for_hall(rules: BoutRules) -> VenueWalkway:
	## The same in the hall's own space, the default mat at the origin: what the hall's
	## furniture is placed from (EventVenue.install).
	var way: VenueWalkway = null
	match rules.venue:
		BoutRules.VENUE_IBJJF_MAT:
			way = VenueWalkwayLayouts.ibjjf()
		BoutRules.VENUE_UFC_OPENS:
			way = VenueWalkwayLayouts.ufc_opens()
		BoutRules.VENUE_ADCC_MAT:
			way = VenueWalkwayLayouts.adcc()
		BoutRules.VENUE_ADCC_WORLDS:
			way = VenueWalkwayLayouts.adcc_worlds(rules.mat_label.right(2).to_int())
	if way != null:
		way.blocked.append_array(WarmupArea.footprints(way))
		way.blocked.append_array(VenueLife.footprints(rules))
		way.exit_marks = VenueLife.exit_marks(rules)
		if rules.venue == BoutRules.VENUE_IBJJF_MAT:
			way.blocked.append_array(WarmupArea.registrar_footprints(way))
		way.load_obstacles(obstacle_path(rules))
	return way


static func obstacle_path(rules: BoutRules) -> String:
	## The baked obstacle bitmap of a ruleset's venue (one for each mat in play at the Worlds).
	## Example: obstacle_path(BoutRules.named("ibjjf_open")) -> ".../ibjjf_mat.res"
	var mat: String = "_%d" % rules.mat_label.right(2).to_int() if rules.venue == BoutRules.VENUE_ADCC_WORLDS else ""
	return OBSTACLE_DIR + rules.venue + mat + ".res"


func load_obstacles(path: String) -> void:
	if not ResourceLoader.exists(path):
		return
	obstacles = load(path) as BitMap
	obstacle_origin = obstacles.get_meta(ORIGIN_META, Vector2.ZERO)


func obstructed(point: Vector2) -> bool:
	## Something stands on that floor point (or nothing was baked for it).
	if obstacles == null:
		return true
	var cell: Vector2i = Vector2i(((point - obstacle_origin) / OBSTACLE_CELL_M).floor())
	var size: Vector2i = obstacles.get_size()
	if cell.x < 0 or cell.y < 0 or cell.x >= size.x or cell.y >= size.y:
		return true
	return obstacles.get_bitv(cell)


func add_area(label: String, from: Vector2, to: Vector2) -> void:
	## Area between two corners. Example: add_area("lane", Vector2(-4, 1), Vector2(4, 2))
	areas[label] = Rect2(from, to - from).abs()


func add_level(from: Vector2, to: Vector2, y_near: float, y_far: float = NAN) -> void:
	## Floor height over a rectangle; with y_far it is a ramp from the smaller z
	## (y_near) to the larger z (y_far).
	var rect: Rect2 = Rect2(from, to - from).abs()
	levels.append([rect, y_near, y_near if is_nan(y_far) else y_far])


func block_mats(centers: Array[Vector2], half: float) -> void:
	## Fences the combat square of each mat centred at `centers` except the
	## one in play (the origin).
	## Example: block_mats([Vector2(10, 0)], 3.5) -> fight_areas [Rect2(6.5, -3.5, 7, 7)]
	for center: Vector2 in centers:
		if center.length() > 0.5:
			fight_areas.append(Rect2(center - Vector2(half, half), Vector2(half, half) * 2.0))


func contains(point: Vector2) -> bool:
	## He may stand there: a traced area, or open floor with nothing on it.
	if in_areas(point):
		return true
	if _shut(point) or obstructed(point):
		return false
	for rect: Rect2 in floors:
		if rect.has_point(point):
			return true
	return false


func _shut(point: Vector2) -> bool:
	## Inside another mat's combat area or a footprint.
	for rect: Rect2 in fight_areas:
		if rect.has_point(point) and (not octagons or BowlGeometry.apothem_distance(point - rect.get_center()) < rect.size.x * 0.5):
			return true
	for rect: Rect2 in blocked:
		if rect.has_point(point):
			return true
	return false


func in_areas(point: Vector2) -> bool:
	## Inside the traced areas only (where the venue's own furniture is placed from).
	if _shut(point):
		return false
	for rect: Rect2 in areas.values():
		if rect.has_point(point):
			return true
	return false


func floor_y(point: Vector2) -> float:
	## Height of the floor under a point (ramps interpolated).
	var best: float = floor_height
	for level: Array in levels:
		var rect: Rect2 = level[0]
		if not rect.has_point(point):
			continue
		var t: float = clampf((point.y - rect.position.y) / maxf(rect.size.y, 0.001), 0.0, 1.0)
		best = maxf(best, lerpf(level[1], level[2], t))
	return best


func step(from: Vector2, wanted: Vector2) -> Vector2:
	## Where a walker at `from` ends up when he tries to move to `wanted`: the
	## full step if it stays inside, else its part along x or z, else the nearest
	## heading to either side that does, shortened to its part along the way he
	## pushed, else he stays. He slides along straight edges and round the slanted
	## ones (the octagons) and corners (operator 13/12/2026: "muitos pontos de
	## colisão invisíveis", "a navegação não está fluida").
	if _leaves_footprint(from, wanted):
		return wanted
	if _open(from, wanted):
		return wanted
	for along: Vector2 in [Vector2(wanted.x, from.y), Vector2(from.x, wanted.y)]:
		if along != from and _open(from, along):
			return along  # exact along the straight walls
	var move: Vector2 = wanted - from
	for angle: float in SLIDE_ANGLES:
		var aside: Vector2 = from + move.rotated(angle) * cos(angle)
		if _open(from, aside):
			return aside
	return from


func _leaves_footprint(from: Vector2, wanted: Vector2) -> bool:
	## Standing inside a footprint (a clip ended there, or a prop was placed over him), the
	## step away from its middle is his: every other one fell inside it again and he never
	## left (operator 18/12/2026: "fiquei preso na barra num quadrado invisivel").
	## Example: way._leaves_footprint(bar.get_center(), bar.get_center() + Vector2(0, 0.03)) -> true
	for rect: Rect2 in blocked:
		if rect.has_point(from):
			var middle: Vector2 = rect.get_center()
			return wanted.distance_squared_to(middle) > from.distance_squared_to(middle)
	return false


func _open(from: Vector2, to: Vector2) -> bool:
	## He may step there: floor, and no ledge between the two points.
	return contains(to) and absf(floor_y(to) - floor_y(from)) <= LEDGE_M


func area_center(label: String) -> Vector2:
	var rect: Rect2 = areas.get(label, Rect2()) as Rect2
	return rect.get_center()


func near_start(goal: Vector2, within: float = NEAR_START_M) -> Vector2:
	## Where the walk to `goal` starts: floor at most `within` from it, on the side of the
	## warm-up area when that side is open, from which walking straight at the goal gets
	## there (operator 18/12/2026: "estou tendo que andar muito para lutar"; it started in
	## the warm-up area, 21 to 42 m away). The warm-up start where nothing nearer serves.
	## Example: way.near_start(Vector2(-1.2, 0.0)).distance_to(Vector2(-1.2, 0.0)) <= 9.0
	var home: float = (warmup_start - goal).angle()
	for radius: float in [within, within * 0.75, within * 0.5]:
		for turn: int in range(NEAR_START_TURNS):
			var side: float = ceilf(turn * 0.5) * (1.0 if turn % 2 == 1 else -1.0)
			var spot: Vector2 = goal + Vector2.from_angle(home + side * TAU / NEAR_START_TURNS) * radius
			if contains(spot) and walks_to(spot, goal):
				return spot
	return warmup_start


func walks_to(from: Vector2, goal: Vector2, reach: float = 0.6) -> bool:
	## Pushing the stick straight at the goal from there arrives, sliding where he must.
	## Example: way.walks_to(way.near_start(corner), corner) -> true
	var at: Vector2 = from
	for _pace: int in range(int(from.distance_to(goal) / WALK_PACE_M * 3.0)):
		if at.distance_to(goal) <= reach:
			return true
		var next: Vector2 = step(at, at + (goal - at).limit_length(WALK_PACE_M))
		if next.distance_to(at) < WALK_PACE_M * 0.2:
			return false
		at = next
	return at.distance_to(goal) <= reach
