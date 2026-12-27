extends SceneTree
## Writes the average fighter for the Rust clip tools (tools/ant_bank): the CAF skeleton at
## rest, the simulated capsules with their skin margin and the skin itself, to fit clips of other
## skeletons on it and to take one body out of the other.
## Example: godot --headless --path godot -s tools/export_caf_body.gd -- $PWD/analysis/cache/caf_body.json


func _initialize() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() != 1:
		push_error("expected <output.json>, got %s" % args)
		quit(1)
		return
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLUE, "face_01", {})
	var file: FileAccess = FileAccess.open(args[0], FileAccess.WRITE)
	file.store_string(JSON.stringify({"bones": _bones(rig.skeleton), "capsules": _capsules(rig), "skin": _skin(rig)}))
	file.close()
	quit()


static func _bones(skeleton: Skeleton3D) -> Array[Dictionary]:
	var bones: Array[Dictionary] = []
	for bone: int in skeleton.get_bone_count():
		var rest: Transform3D = skeleton.get_bone_rest(bone)
		var turn: Quaternion = rest.basis.orthonormalized().get_rotation_quaternion()
		bones.append({
			"name": skeleton.get_bone_name(bone), "parent": skeleton.get_bone_parent(bone),
			"rotation": [turn.x, turn.y, turn.z, turn.w], "translation": _numbers(rest.origin),
		})
	return bones


## [part, bone, from, to, radius with the margin], in the frame of the bone.
static func _capsules(rig: FighterRig) -> Array[Array]:
	var rows: Array[Array] = []
	for capsule: Array in RagdollShapes.local_capsules():
		var part: int = capsule[0]
		var bone: int = rig.skeleton.find_bone(RagdollShapes.PART_BONES[part])
		rows.append([part, bone, _numbers(capsule[1]), _numbers(capsule[2]), float(capsule[3]) + HumanColliders.margin_m(rig, part)])
	return rows


## Vertices, triangles and, for every vertex, its bones and weights. The points are at the rest
## of the skin; `binds` takes them to the frame of each bone.
static func _skin(rig: FighterRig) -> Dictionary:
	var skin: Skin = (rig.skeleton.get_node(HumanAssembler.BODY_NODE) as MeshInstance3D).skin
	var whole: ArrayMesh = HumanAssembler.part("body").mixed(HumanAssembler.look_of(rig).morph_weights())
	var out: Dictionary = {"points": [], "triangles": [], "influences": [], "binds": []}
	for bind: int in skin.get_bind_count():
		var pose: Transform3D = skin.get_bind_pose(bind)
		var bone: int = rig.skeleton.find_bone(skin.get_bind_name(bind))
		out["binds"].append([bone, _numbers(pose.basis.x) + _numbers(pose.basis.y) + _numbers(pose.basis.z) + _numbers(pose.origin)])
	for surface: int in whole.get_surface_count():
		_add_surface(out, whole.surface_get_arrays(surface))
	return out


static func _add_surface(out: Dictionary, arrays: Array) -> void:
	var first: int = (out["points"] as Array).size()
	var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var joints: PackedInt32Array = arrays[Mesh.ARRAY_BONES]
	var weights: PackedFloat32Array = arrays[Mesh.ARRAY_WEIGHTS]
	var per: int = joints.size() / points.size()
	for vertex: int in points.size():
		out["points"].append(_numbers(points[vertex]))
		var influences: Array = []
		for slot: int in range(vertex * per, (vertex + 1) * per):
			if weights[slot] > 0.0:
				influences.append([joints[slot], snappedf(weights[slot], 0.0001)])
		out["influences"].append(influences)
	for index: int in arrays[Mesh.ARRAY_INDEX] as PackedInt32Array:
		out["triangles"].append(first + index)


static func _numbers(vector: Vector3) -> Array[float]:
	return [vector.x, vector.y, vector.z]
