extends SceneTree
## Prints, per arena hold, how much of each fighter's drawn body is inside the
## other's (operator 08/12/2026: "corrija os atravessamentos"): the whole
## body of each (the base human's, a closed mesh, with his morphs) as the arena shows
## it after the ragdoll step; vertices inside the other body, how deep (95th
## percentile) and the pairs of regions that cross most. The capsule overlap of
## measure_ragdoll_tracking.gd does not see this: the skin lies up to 6 cm
## outside the original capsules.
## BUILD=0.95,0.85 in the environment gives both fighters that muscle and weight.
## SKIN_MARGIN_M=0 in the environment simulates the file's capsule sizes.
## Run: godot --headless --fixed-fps 60 --path godot -s tools/measure_skin_crossing.gd -- [STATE ...]

const BLEND_FRAMES: int = 24
const SETTLE_FRAMES: int = 45
const BODY_LAYER: int = 1 << 15
const RAY_M: float = 3.0
const AXES: Array[Vector3] = [
	Vector3.UP, Vector3.DOWN, Vector3.LEFT, Vector3.RIGHT, Vector3.FORWARD, Vector3.BACK
]
const PROBES: Array[Vector3] = [Vector3(0.31, 0.83, 0.46), Vector3(-0.72, 0.21, 0.66), Vector3(0.4, -0.5, -0.77)]
const REGIONS: Dictionary = {
	"Pelvis": "pelve", "Spine": "tronco", "Neck": "pescoco", "Head": "cabeca", "Thigh": "coxa",
	"Calf": "canela", "Foot": "pe", "Toe": "pe", "Clavicle": "ombro", "UpperArm": "braco",
	"UpArm": "braco", "Forearm": "antebraco", "ForeTwist": "antebraco", "Hand": "mao",
	"Finger": "mao",
}

var bodies: Dictionary[FighterRig, ArrayMesh] = {}
## Vertices outside the other body but within NEAR_M of its skin are the touching ones:
## with the crossing they say whether a fit kept the contact or only opened it (every
## NEAR_STRIDE-th vertex is tested, the count scaled).
const NEAR_M: float = 0.015
const NEAR_STRIDE: int = 4
var _near_shape: SphereShape3D = SphereShape3D.new()


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	arena.opponent_ai = false
	arena.practice = true
	arena.play_pre_fight_intro = false
	root.add_child(arena)
	await physics_frame
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		if OS.has_environment("BUILD"):
			var build: PackedStringArray = OS.get_environment("BUILD").split(",")
			HumanAssembler.reshape(rig, float(build[0]), float(build[1]))
		bodies[rig] = HumanAssembler.part("body").mixed(HumanAssembler.look_of(rig).morph_weights())
	var states: Array = Array(OS.get_cmdline_user_args())
	if states.is_empty():
		states = GrapplingArena.STATE_TRANSITIONS.keys()
	var total: float = 0.0
	_near_shape.radius = NEAR_M
	print("state\tinside\tp95_cm\tpairs with most vertices inside (vertices / deepest cm)\tnear")
	for state: String in states:
		if state == "NEUTRAL":
			continue
		total += await _measure(arena, state)
	print("TOTAL vertices inside, summed over the holds: %d" % int(total))
	for rig: FighterRig in bodies:
		print("margins cm ", range(RagdollShapes.PART_COUNT).map(func(part: int) -> float: return snappedf(HumanColliders.margin_m(rig, part) * 100.0, 0.1)))
	arena.free()
	quit()


func _measure(arena: GrapplingArena, state: String) -> float:
	if OS.has_environment("SIDE"):  # SIDE=-1: the mirrored hold, as half the bout plays it
		arena.turtle_side.side = int(OS.get_environment("SIDE"))
	arena._enter_idle_state(state)
	for _frame: int in range(BLEND_FRAMES):
		await physics_frame
	arena.transition_serial += 1
	for _frame: int in range(SETTLE_FRAMES):
		await physics_frame
	var rigs: Array[FighterRig] = [arena.fighter_a, arena.fighter_b]
	var posed: Array = [body_points(rigs[0]), body_points(rigs[1])]
	var found: Dictionary = {}
	var depths: Array[float] = []
	var near: int = 0
	for side: int in 2:
		var wall: StaticBody3D = solid(rigs[1 - side], posed[1 - side])
		root.add_child(wall)
		await physics_frame
		await physics_frame
		var space: PhysicsDirectSpaceState3D = root.get_world_3d().direct_space_state
		var names: PackedStringArray = regions_of(rigs[side])
		for vertex: int in range((posed[side] as PackedVector3Array).size()):
			var depth: float = depth_inside(space, posed[side][vertex])
			if depth <= 0.0:
				if vertex % NEAR_STRIDE == 0 and touches(space, posed[side][vertex]):
					near += NEAR_STRIDE
				continue
			depths.append(depth)
			var key: String = "%s.%s em %s.%s" % ["AB"[side], names[vertex], "AB"[1 - side], nearest_region(rigs[1 - side], posed[side][vertex])]
			var row: Vector2 = found.get(key, Vector2.ZERO)
			found[key] = Vector2(row.x + 1.0, maxf(row.y, depth))
		wall.free()
	var keys: Array = found.keys()
	keys.sort_custom(func(a: String, b: String) -> bool: return found[a].x > found[b].x)
	depths.sort()
	var deep: float = depths[depths.size() * 95 / 100] if not depths.is_empty() else 0.0
	var worst: PackedStringArray = []
	for key: String in keys.slice(0, 5):
		worst.append("%s %d/%.1f" % [key, int(found[key].x), found[key].y * 100.0])
	print("%s\t%d\t%.1f\t%s\t%d" % [state, depths.size(), deep * 100.0, "; ".join(worst), near])
	return float(depths.size())


func touches(space: PhysicsDirectSpaceState3D, point: Vector3) -> bool:
	## True when the other body's skin lies within NEAR_M of a vertex that is outside it.
	var query: PhysicsShapeQueryParameters3D = PhysicsShapeQueryParameters3D.new()
	query.shape = _near_shape
	query.transform = Transform3D(Basis(), point)
	query.collision_mask = BODY_LAYER
	return not space.intersect_shape(query, 1).is_empty()


func body_points(rig: FighterRig) -> PackedVector3Array:
	## Every vertex of the whole body as the rig is posed, world space.
	var skin: Skin = (rig.skeleton.get_node(HumanAssembler.BODY_NODE) as MeshInstance3D).skin
	var points: PackedVector3Array = PackedVector3Array()
	var whole: ArrayMesh = bodies[rig]
	for surface: int in range(whole.get_surface_count()):
		for point: Vector3 in SkinStretch.skinned(whole.surface_get_arrays(surface), skin, rig.skeleton):
			points.append(rig.skeleton.global_transform * point)
	return points


func regions_of(rig: FighterRig) -> PackedStringArray:
	## Region name of every vertex of body_points(), by its strongest bone.
	var skin: Skin = (rig.skeleton.get_node(HumanAssembler.BODY_NODE) as MeshInstance3D).skin
	var names: PackedStringArray = PackedStringArray()
	var whole: ArrayMesh = bodies[rig]
	for surface: int in range(whole.get_surface_count()):
		var arrays: Array = whole.surface_get_arrays(surface)
		var joints: PackedInt32Array = arrays[Mesh.ARRAY_BONES]
		var weights: PackedFloat32Array = arrays[Mesh.ARRAY_WEIGHTS]
		var per: int = joints.size() / (arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array).size()
		for vertex: int in range(joints.size() / per):
			var joint: int = MatContact._dominant_joint(joints, weights, vertex * per, per)
			names.append(region(skin.get_bind_name(joint)))
	return names


func solid(rig: FighterRig, points: PackedVector3Array) -> StaticBody3D:
	## The posed body as a static triangle mesh the rays can hit from both sides.
	var faces: PackedVector3Array = PackedVector3Array()
	var first: int = 0
	var whole: ArrayMesh = bodies[rig]
	for surface: int in range(whole.get_surface_count()):
		var arrays: Array = whole.surface_get_arrays(surface)
		for index: int in arrays[Mesh.ARRAY_INDEX] as PackedInt32Array:
			faces.append(points[first + index])
		first += (arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array).size()
	var shape: ConcavePolygonShape3D = ConcavePolygonShape3D.new()
	shape.backface_collision = true
	shape.set_faces(faces)
	var holder: CollisionShape3D = CollisionShape3D.new()
	holder.shape = shape
	var body: StaticBody3D = StaticBody3D.new()
	body.collision_layer = BODY_LAYER
	body.collision_mask = 0
	body.add_child(holder)
	return body


func depth_inside(space: PhysicsDirectSpaceState3D, point: Vector3) -> float:
	## 0 outside the solid; inside, the distance to its surface along the nearest
	## axis. Inside means an odd number of surfaces on at least two of three
	## rays (one ray alone grazes an edge now and then).
	var odd: int = 0
	for direction: Vector3 in PROBES:
		odd += crossings(space, point, direction.normalized()) % 2
	if odd < 2:
		return 0.0
	var nearest: float = INF
	for axis: Vector3 in AXES:
		var hit: Dictionary = space.intersect_ray(ray(point, axis))
		if not hit.is_empty():
			nearest = minf(nearest, point.distance_to(hit["position"]))
	return nearest if nearest < INF else 0.0


func crossings(space: PhysicsDirectSpaceState3D, point: Vector3, direction: Vector3) -> int:
	## Number of surfaces a ray from `point` goes through (odd: the point is inside).
	var count: int = 0
	var from: Vector3 = point
	while count < 24:
		var hit: Dictionary = space.intersect_ray(ray(from, direction))
		if hit.is_empty():
			break
		count += 1
		from = (hit["position"] as Vector3) + direction * 0.0005
	return count


func ray(from: Vector3, direction: Vector3) -> PhysicsRayQueryParameters3D:
	var query: PhysicsRayQueryParameters3D = PhysicsRayQueryParameters3D.create(from, from + direction * RAY_M, BODY_LAYER)
	query.hit_back_faces = true
	query.hit_from_inside = false
	return query


func nearest_region(rig: FighterRig, point: Vector3) -> String:
	## Region of the ragdoll part of `rig` whose capsule surface is nearest to `point`.
	var best: float = INF
	var part: int = 0
	for capsule: Array in RagdollShapes.world_capsules(rig):
		var gap: float = Geometry3D.get_closest_point_to_segment(point, capsule[1], capsule[2]).distance_to(point) - float(capsule[3])
		if gap < best:
			best = gap
			part = capsule[0]
	return region(RagdollShapes.PART_BONES[part])


static func region(bone: String) -> String:
	for key: String in REGIONS:
		if key in bone:
			return REGIONS[key]
	return "outro"
