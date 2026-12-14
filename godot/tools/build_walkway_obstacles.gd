extends SceneTree
## Bakes what stands on the floor of each walkable venue into the bitmap VenueWalkway reads
## (assets/venues/walkway/<venue>.res, one for each mat in play at the Worlds), so the
## athlete walks the whole floor and stops only at things he can see (operator 13/12/2026:
## "revise todas as arenas e remova colisões invisíveis"). Run it again whenever a venue
## gains, loses or moves something; run_venue_walkway_tests.gd fails when it is stale.
## With a display, so the MultiMesh crowds and chairs carry their instances and the venues
## are the full ones:
##   xvfb-run -a godot --path godot --rendering-driver opengl3 -s tools/build_walkway_obstacles.gd

const RULESETS: PackedStringArray = ["ibjjf_open", "ufc_bjj_opens", "adcc_open", "adcc_worlds"]
const WORLDS_MATS: PackedStringArray = ["MAT 01", "MAT 02", "MAT 03"]


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	if DisplayServer.get_name() == "headless":
		push_warning("build_walkway_obstacles: headless, MultiMesh instances are not read")
	for id: String in RULESETS:
		var rules: BoutRules = BoutRules.named(id)
		if rules.venue != BoutRules.VENUE_ADCC_WORLDS:
			_bake(rules)
			continue
		for mat: String in WORLDS_MATS:
			rules.mat_label = mat
			_bake(rules)
	quit(0)


func _bake(rules: BoutRules) -> void:
	var holder: Node3D = Node3D.new()
	root.add_child(holder)
	var venue: Node3D = EventVenue.install(holder, rules)
	var way: VenueWalkway = VenueWalkway.for_rules(rules)
	var box: Rect2 = WalkwayRaster.bounds(way)
	var cells: Dictionary = WalkwayRaster.grown(WalkwayRaster.standing(venue, way, box))
	var size: Vector2i = Vector2i((box.size / WalkwayRaster.CELL_M).ceil())
	var map: BitMap = BitMap.new()
	map.create(size)
	var count: int = 0
	for cell: Vector2i in cells:
		if cell.x >= 0 and cell.y >= 0 and cell.x < size.x and cell.y < size.y:
			map.set_bitv(cell, true)
			count += 1
	map.set_meta(VenueWalkway.ORIGIN_META, box.position)
	var path: String = VenueWalkway.obstacle_path(rules)
	var error: Error = ResourceSaver.save(map, path)
	print("%s: %d x %d cells from %s, %d taken (save %s)" % [path, size.x, size.y, box.position, count, error_string(error)])
	holder.free()
