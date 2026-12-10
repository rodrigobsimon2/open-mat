extends SceneTree
## Writes assets/humans/body_girth.json: how far each body morph moves the
## skin away from each of the ragdoll's 27 bones, in metres (HumanColliders).
## Every vertex counts for the capsule its neutral place is nearest to.
## Usage: godot --headless --path godot -s tools/build_body_girth.gd

const KINDS: PackedStringArray = ["male_muscle", "female_muscle", "male_race", "female_race", "male_age", "female_age"]


func _initialize() -> void:
	_run()


func _run() -> void:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	await process_frame
	rig.skeleton.reset_bone_poses()
	var capsules: Array = RagdollShapes.world_capsules(rig)
	var part: HumanPart = HumanAssembler.part("body")
	var neutral: PackedVector3Array = _points(part, {})
	var owner: PackedInt32Array = _owners(neutral, capsules)
	var table: Dictionary = {}
	for morph: String in part.morph_names():
		if Array(KINDS).any(func(kind: String) -> bool: return morph.begins_with(kind)):
			table[morph] = _growth(neutral, _points(part, {morph: 1.0}), owner, capsules)
	var file: FileAccess = FileAccess.open(HumanColliders.GIRTH_PATH, FileAccess.WRITE)
	file.store_string(JSON.stringify(table, "\t", true) + "\n")
	print("wrote %s (%d morphs)" % [HumanColliders.GIRTH_PATH, table.size()])
	quit()


static func _points(part: HumanPart, weights: Dictionary) -> PackedVector3Array:
	var points: PackedVector3Array = []
	for surface: int in part.slots.size():
		points.append_array(part.mixed_arrays(surface, weights)[Mesh.ARRAY_VERTEX])
	return points


static func _owners(points: PackedVector3Array, capsules: Array) -> PackedInt32Array:
	## Nearest capsule of each point.
	var owners: PackedInt32Array = []
	for point: Vector3 in points:
		var nearest: int = 0
		var best: float = INF
		for index: int in capsules.size():
			var distance: float = _distance(point, capsules[index]) - float(capsules[index][3])
			if distance < best:
				best = distance
				nearest = index
		owners.append(nearest)
	return owners


static func _growth(before: PackedVector3Array, after: PackedVector3Array, owners: PackedInt32Array, capsules: Array) -> Dictionary:
	## Mean change of distance to its own capsule's axis, per bone.
	var sums: Dictionary = {}
	for index: int in before.size():
		var capsule: Array = capsules[owners[index]]
		var bone: String = RagdollShapes.PART_BONES[capsule[0]]
		var row: Vector2 = sums.get(bone, Vector2.ZERO)
		sums[bone] = row + Vector2(_distance(after[index], capsule) - _distance(before[index], capsule), 1.0)
	var growth: Dictionary = {}
	for bone: String in sums:
		growth[bone] = snappedf(sums[bone].x / sums[bone].y, 0.00001)
	return growth


static func _distance(point: Vector3, capsule: Array) -> float:
	return point.distance_to(Geometry3D.get_closest_point_to_segment(point, capsule[1], capsule[2]))
