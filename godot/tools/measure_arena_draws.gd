extends SceneTree
## What an arena asks the renderer to draw, counted from the scene itself (operator
## 18/12/2026: "tivemos queda de fps, precisamos fincar em 60 fps"; ADCC Open and IBJJF on
## a Mac M4). No GPU here: the counts say where the work is, the milliseconds are the
## operator's to measure. A drawn item is one surface of a mesh instance or of a MultiMesh;
## a shadow item is one that casts.
## Usage: godot --headless --path godot -s tools/measure_arena_draws.gd -- [ruleset…]

const RULESETS: PackedStringArray = ["ibjjf_open", "adcc_open", "ufc_bjj_opens", "adcc_worlds", "ufc_bjj"]
const TOP: int = 12
const SETTLED_FRAMES: int = 12


class Item:
	var label: String
	var draws: int
	var triangles: int
	var casts: bool


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	for ruleset: String in args if not args.is_empty() else RULESETS:
		await _measure(ruleset)
	quit()


func _measure(ruleset: String) -> void:
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	arena.ruleset = ruleset
	arena.opponent_ai = false
	arena.play_pre_fight_intro = false
	root.add_child(arena)
	for _frame: int in range(8):
		await physics_frame
	var items: Array[Item] = items_of(arena)
	var lights: int = 0
	for light: Node in arena.find_children("*", "Light3D", true, false):
		lights += int((light as Light3D).shadow_enabled and (light as Light3D).visible)
	print("%s: %s, %d lights with shadow" % [ruleset, totals(items), lights])
	items.sort_custom(func(a: Item, b: Item) -> bool: return a.triangles > b.triangles)
	for item: Item in items.slice(0, TOP):
		print("    %8d tri %5d draws %s %s" % [item.triangles, item.draws, "shadow" if item.casts else "      ", item.label])
	if DisplayServer.get_name() != "headless":
		await _drawn(ruleset)
	arena.free()
	await process_frame


static func items_of(venue: Node) -> Array[Item]:
	## One entry per group of siblings with the same name stem, so 900 chairs are a line.
	## Example: items_of(arena)[0].triangles
	var groups: Dictionary[String, Item] = {}
	for node: Node in venue.find_children("*", "GeometryInstance3D", true, false):
		var geometry: GeometryInstance3D = node as GeometryInstance3D
		if not geometry.is_visible_in_tree():
			continue
		var key: String = "%s/%s" % [node.get_parent().name.rstrip("0123456789_"), node.name.rstrip("0123456789_")]
		var item: Item = groups.get(key, Item.new())
		item.label = key
		item.casts = item.casts or geometry.cast_shadow != GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
		_add(item, geometry)
		groups[key] = item
	return groups.values()


static func _add(item: Item, geometry: GeometryInstance3D) -> void:
	var mesh: Mesh = null
	var copies: int = 1
	if geometry is MultiMeshInstance3D and (geometry as MultiMeshInstance3D).multimesh != null:
		mesh = (geometry as MultiMeshInstance3D).multimesh.mesh
		copies = (geometry as MultiMeshInstance3D).multimesh.instance_count
	elif geometry is MeshInstance3D:
		mesh = (geometry as MeshInstance3D).mesh
	if mesh == null:
		item.draws += 1  # a label or a sprite
		return
	item.draws += mesh.get_surface_count()
	for surface: int in mesh.get_surface_count():
		item.triangles += copies * triangles_of(mesh, surface)


static func triangles_of(mesh: Mesh, surface: int) -> int:
	if mesh is ArrayMesh:
		var indices: int = (mesh as ArrayMesh).surface_get_array_index_len(surface)
		return (indices if indices > 0 else (mesh as ArrayMesh).surface_get_array_len(surface)) / 3
	return mesh.surface_get_arrays(surface)[Mesh.ARRAY_VERTEX].size() / 2  # primitive meshes


static func totals(items: Array[Item]) -> String:
	## Example: totals(items) -> "5200 draws (3100 with shadow), 9.4 M triangles (6.0 M with shadow)"
	var draws: int = 0
	var shadow_draws: int = 0
	var triangles: int = 0
	var shadow_triangles: int = 0
	for item: Item in items:
		draws += item.draws
		triangles += item.triangles
		shadow_draws += item.draws if item.casts else 0
		shadow_triangles += item.triangles if item.casts else 0
	return "%d draws (%d with shadow), %.1f M triangles (%.1f M with shadow)" % [draws, shadow_draws, triangles / 1e6, shadow_triangles / 1e6]


func _drawn(ruleset: String) -> void:
	## With a window (xvfb will do): what the renderer really drew from the fight camera,
	## after mesh LOD and culling, shadow passes included.
	## Usage: xvfb-run -a godot --path godot --rendering-driver opengl3 -s tools/measure_arena_draws.gd -- ibjjf_open
	for _frame: int in range(SETTLED_FRAMES):
		await process_frame
	var triangles: int = RenderingServer.get_rendering_info(RenderingServer.RENDERING_INFO_TOTAL_PRIMITIVES_IN_FRAME)
	var draws: int = RenderingServer.get_rendering_info(RenderingServer.RENDERING_INFO_TOTAL_DRAW_CALLS_IN_FRAME)
	var objects: int = RenderingServer.get_rendering_info(RenderingServer.RENDERING_INFO_TOTAL_OBJECTS_IN_FRAME)
	print("%s drawn in one frame: %.2f M triangles, %d draw calls, %d objects" % [ruleset, triangles / 1e6, draws, objects])
