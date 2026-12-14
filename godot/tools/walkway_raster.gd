class_name WalkwayRaster
extends RefCounted
## What stands on a venue's floor, as cells of VenueWalkway.OBSTACLE_CELL_M: every visible
## piece of geometry between ankle and head height over the floor under it. Shared by the
## obstacle baker (tools/build_walkway_obstacles.gd), the measurement of invisible walls
## (tools/measure_walkway_gaps.gd) and the walkway tests.
## Example: WalkwayRaster.standing(venue, way, bounds).has(Vector2i(3, 4))

const CELL_M: float = VenueWalkway.OBSTACLE_CELL_M
## Lower than this over the floor is walked over (prints, tape, mat seams).
const LOW_M: float = 0.06
const HEAD_M: float = 2.0
## Each piece takes this much more floor: a thin board still covers a cell centre.
const REACH_M: float = CELL_M * 0.5
## People who only stand (their floor is a `blocked` footprint) and the athlete's own way.
const SKIPPED_GROUPS: PackedStringArray = ["WarmupAthletes", "AbsoluteRegistrar", VenueLife.STAFF_NODE]
const WALK_OVER_META: StringName = &"walk_over"


static func bounds(way: VenueWalkway) -> Rect2:
	## The floor the bitmap covers: every floor and traced area of the walkway.
	var all: Array = way.floors + way.areas.values()
	var box: Rect2 = all[0]
	for rect: Rect2 in all:
		box = box.merge(rect)
	return box.grow(CELL_M)


static func point(box: Rect2, cell: Vector2i) -> Vector2:
	## The floor point at the middle of a cell.
	return box.position + (Vector2(cell) + Vector2(0.5, 0.5)) * CELL_M


static func standing(venue: Node3D, way: VenueWalkway, box: Rect2) -> Dictionary:
	## {cell: true} for every cell something stands on.
	var cells: Dictionary = {}
	var skipped: Array[Node] = []
	for group: String in SKIPPED_GROUPS:
		skipped.append(venue.find_child(group, true, false))
	for item: Node in venue.find_children("*", "GeometryInstance3D", true, false):
		var geometry: GeometryInstance3D = item as GeometryInstance3D
		if not geometry.is_visible_in_tree() or geometry.get_meta(WALK_OVER_META, false) or String(geometry.name).ends_with("Beam"):
			continue
		if skipped.any(func(group: Node) -> bool: return group != null and group.is_ancestor_of(geometry)):
			continue
		for piece: Array in pieces(geometry):
			_mark(cells, way, box, geometry.global_transform * (piece[0] as Transform3D), piece[1])
	return cells


static func pieces(geometry: GeometryInstance3D) -> Array[Array]:
	## [local transform, box] of each thing a node draws: one, or one an instance of a
	## MultiMesh (headless keeps no instances: IbjjfPavilion.multi copies them to a meta).
	var multi: MultiMeshInstance3D = geometry as MultiMeshInstance3D
	if multi == null:
		return [[Transform3D.IDENTITY, geometry.get_aabb()]] if geometry.get_aabb().size != Vector3.ZERO else []
	var out: Array[Array] = []
	if multi.multimesh == null or multi.multimesh.mesh == null:
		return out
	var shape: AABB = multi.multimesh.mesh.get_aabb()
	var placements: Array = multi.get_meta(IbjjfPavilion.PLACEMENTS_META, [])
	if placements.is_empty() and DisplayServer.get_name() != "headless":
		var count: int = multi.multimesh.visible_instance_count
		for index: int in (multi.multimesh.instance_count if count < 0 else count):
			placements.append(multi.multimesh.get_instance_transform(index))
	for placement: Transform3D in placements:
		out.append([placement, shape])
	return out


static func _mark(cells: Dictionary, way: VenueWalkway, box: Rect2, placed: Transform3D, shape: AABB) -> void:
	var world: AABB = placed * shape
	var flat: Rect2 = Rect2(Vector2(world.position.x, world.position.z), Vector2(world.size.x, world.size.z)).grow(REACH_M)
	if not flat.intersects(box, true):
		return
	# Upright things are tested in their own frame: a board at 45 degrees is not its square.
	var upright: bool = absf(placed.basis.y.normalized().y) > 0.98 and placed.basis.determinant() != 0.0
	var back: Transform3D = placed.affine_inverse() if upright else Transform3D.IDENTITY
	var reach: Vector3 = Vector3(REACH_M / maxf(placed.basis.x.length(), 0.001), 0.0, REACH_M / maxf(placed.basis.z.length(), 0.001))
	var from: Vector2i = Vector2i(((flat.position - box.position) / CELL_M).floor())
	var to: Vector2i = Vector2i(((flat.end - box.position) / CELL_M).floor())
	for y: int in range(from.y, to.y + 1):
		for x: int in range(from.x, to.x + 1):
			var at: Vector2 = point(box, Vector2i(x, y))
			var ground: float = way.floor_y(at)
			if world.end.y <= ground + LOW_M or world.position.y >= ground + HEAD_M:
				continue
			if upright:
				var local: Vector3 = back * Vector3(at.x, placed.origin.y, at.y)
				if local.x < shape.position.x - reach.x or local.x > shape.end.x + reach.x or local.z < shape.position.z - reach.z or local.z > shape.end.z + reach.z:
					continue
			cells[Vector2i(x, y)] = true


static func grown(cells: Dictionary) -> Dictionary:
	## The cells and their eight neighbours: room for the athlete's body.
	var out: Dictionary = {}
	for cell: Vector2i in cells:
		for dy: int in [-1, 0, 1]:
			for dx: int in [-1, 0, 1]:
				out[cell + Vector2i(dx, dy)] = true
	return out
