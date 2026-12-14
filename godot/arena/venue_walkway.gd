class_name VenueWalkway
extends RefCounted
## Where the athlete may walk in a career venue (operator, 09/12/2026: "deixa
## as arenas caminháveis, somente área de aquecimento, ida até o MAT, e ir até
## o pódio"; the UFC BJJ bowl stays out). Each area is a rectangle on the floor
## plane (x, z), in arena space (the mat in play is at the origin); the walker
## may stand anywhere inside their union. Floor height comes from `levels`:
## the highest level under a point wins, ramps rise linearly along z.
## Example:
##   var way: VenueWalkway = VenueWalkway.for_rules(BoutRules.named("ibjjf_open"))
##   if way != null and way.contains(Vector2(18, 8)): print(way.floor_y(Vector2(18, 8)))

const WARMUP: String = "warmup"
const MAT: String = "mat"
const PODIUM: String = "podium"
## Headings tried to each side of a blocked step, nearest first (rad).
const SLIDE_ANGLES: PackedFloat32Array = [0.3, -0.3, 0.6, -0.6, 0.9, -0.9, 1.2, -1.2]

## name -> Rect2 on (x, z).
var areas: Dictionary = {}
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
## Point in front of the exit door, where he leaves the event (VenueLife.EXITS).
var exit_mark: Vector2 = Vector2.ZERO


static func for_rules(rules: BoutRules) -> VenueWalkway:
	## The walkway of a ruleset's venue, or null where nobody walks (the bowl).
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
		way.exit_mark = VenueLife.exit_mark(rules)
	return way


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
	for rect: Rect2 in fight_areas:
		if rect.has_point(point) and (not octagons or BowlGeometry.apothem_distance(point - rect.get_center()) < rect.size.x * 0.5):
			return false
	for rect: Rect2 in blocked:
		if rect.has_point(point):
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
	if contains(wanted):
		return wanted
	for along: Vector2 in [Vector2(wanted.x, from.y), Vector2(from.x, wanted.y)]:
		if along != from and contains(along):
			return along  # exact along the straight walls
	var move: Vector2 = wanted - from
	for angle: float in SLIDE_ANGLES:
		var aside: Vector2 = from + move.rotated(angle) * cos(angle)
		if contains(aside):
			return aside
	return from


func area_center(label: String) -> Vector2:
	var rect: Rect2 = areas.get(label, Rect2()) as Rect2
	return rect.get_center()
