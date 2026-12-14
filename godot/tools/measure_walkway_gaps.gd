extends SceneTree
## Invisible walls of the walkable venues (operator 13/12/2026: "revise todas as arenas e
## remova colisões invisíveis"): floor with nothing standing on it that VenueWalkway still
## refuses. For each venue it rasterises the geometry between ankle and head height, floods
## the free floor from the walkable areas and reports how much of it is not walkable, with a
## map: green walkable, grey something standing there, blue another mat's combat area,
## orange refused by a `blocked` footprint, red free floor outside every area.
## Headless MultiMeshes carry no instances (only IbjjfPavilion.multi keeps them) and the
## ADCC and Opens halls are lighter there: run it with a display.
##   xvfb-run -a godot --path godot --rendering-driver opengl3 -s tools/measure_walkway_gaps.gd -- <folder> [ruleset…]

const RULESETS: PackedStringArray = ["ibjjf_open", "ufc_bjj_opens", "adcc_open", "adcc_worlds"]
const CELL_M: float = WalkwayRaster.CELL_M
## How far past the areas the free floor is followed.
const REACH_M: float = 6.0
const WALKABLE: Color = Color("#2f9e44")
const STANDING: Color = Color("#555b66")
const FIGHT: Color = Color("#1c4fa0")
const BLOCKED: Color = Color("#f08c00")
const REFUSED: Color = Color("#e03131")
const BEYOND: Color = Color("#111318")


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.is_empty():
		push_error("usage: measure_walkway_gaps.gd -- <folder> [ruleset…]")
		quit(1)
		return
	var ids: PackedStringArray = args.slice(1) if args.size() > 1 else RULESETS
	for id: String in ids:
		await _measure(id, args[0])
	quit(0)


func _measure(id: String, folder: String) -> void:
	var rules: BoutRules = BoutRules.named(id)
	var holder: Node3D = Node3D.new()
	root.add_child(holder)
	var venue: Node3D = EventVenue.install(holder, rules)
	await process_frame
	var way: VenueWalkway = VenueWalkway.for_rules(rules)
	var bounds: Rect2 = WalkwayRaster.bounds(way).grow(REACH_M)
	var size: Vector2i = Vector2i((bounds.size / CELL_M).ceil())
	var standing: Dictionary = WalkwayRaster.standing(venue, way, bounds)
	var free: Dictionary = _free_floor(way, bounds, size, standing)
	var image: Image = Image.create(size.x, size.y, false, Image.FORMAT_RGB8)
	var counts: Dictionary = {REFUSED: 0, BLOCKED: 0}
	for y: int in size.y:
		for x: int in size.x:
			var colour: Color = _colour(way, bounds, Vector2i(x, y), standing, free)
			counts[colour] = int(counts.get(colour, 0)) + 1
			image.set_pixel(x, y, colour)
	image.resize(size.x * 4, size.y * 4, Image.INTERPOLATE_NEAREST)
	image.save_png(folder.path_join("walkway_%s.png" % id))
	var cell: float = CELL_M * CELL_M
	print("%s: map from %s, %.0f px/m; free floor refused %.0f m2 outside the areas, %.0f m2 by footprints" % [id, bounds.position, 4.0 / CELL_M, counts[REFUSED] * cell, counts[BLOCKED] * cell])
	holder.queue_free()
	await process_frame


func _in_fight_area(way: VenueWalkway, point: Vector2) -> bool:
	for rect: Rect2 in way.fight_areas:
		if rect.has_point(point):
			return true
	return false


func _free_floor(way: VenueWalkway, bounds: Rect2, size: Vector2i, standing: Dictionary) -> Dictionary:
	## Floor reached from the walkable cells without crossing anything that stands.
	var seen: Dictionary = {}
	var queue: Array[Vector2i] = []
	for y: int in size.y:
		for x: int in size.x:
			if way.contains(WalkwayRaster.point(bounds, Vector2i(x, y))):
				seen[Vector2i(x, y)] = true
				queue.append(Vector2i(x, y))
	while not queue.is_empty():
		var cell: Vector2i = queue.pop_back()
		for offset: Vector2i in [Vector2i.LEFT, Vector2i.RIGHT, Vector2i.UP, Vector2i.DOWN]:
			var next: Vector2i = cell + offset
			if seen.has(next) or standing.has(next) or next.x < 0 or next.y < 0 or next.x >= size.x or next.y >= size.y:
				continue
			if _in_fight_area(way, WalkwayRaster.point(bounds, next)):
				continue
			seen[next] = true
			queue.append(next)
	return seen


func _colour(way: VenueWalkway, bounds: Rect2, cell: Vector2i, standing: Dictionary, free: Dictionary) -> Color:
	var point: Vector2 = WalkwayRaster.point(bounds, cell)
	if way.contains(point):
		return WALKABLE
	if _in_fight_area(way, point):
		return FIGHT
	if standing.has(cell):
		return STANDING
	if not free.has(cell):
		return BEYOND
	for rect: Rect2 in way.blocked:
		if rect.has_point(point):
			return BLOCKED
	return REFUSED
