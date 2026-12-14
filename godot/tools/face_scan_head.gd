extends SceneTree
## Writes the head of the base human as an OBJ for tools/blender/face_scan_fit.py: the
## "head" slot of the body part, mixed as the average man, with its UVs. Vertex n of the
## OBJ is vertex n of that surface, so the fit's offsets go straight back (build_face_scan.gd).
## Usage: godot --headless --path godot -s tools/face_scan_head.gd -- <out.obj>

const SLOT: String = "head"


static func eye_centres() -> Array[Vector3]:
	## Middle of each eyeball of the average man (x below 0, then above).
	var part: HumanPart = load(HumanAssembler.PARTS_DIR % "eyes") as HumanPart
	var sums: Array[Vector3] = [Vector3.ZERO, Vector3.ZERO]
	var counts: PackedInt32Array = [0, 0]
	for surface: int in part.slots.size():
		for point: Vector3 in part.mixed_arrays(surface, HumanAppearance.new().morph_weights())[Mesh.ARRAY_VERTEX] as PackedVector3Array:
			sums[int(point.x > 0.0)] += point
			counts[int(point.x > 0.0)] += 1
	return [sums[0] / maxi(counts[0], 1), sums[1] / maxi(counts[1], 1)]


func _initialize() -> void:
	var out: String = OS.get_cmdline_user_args()[0]
	var part: HumanPart = load(HumanAssembler.PARTS_DIR % "body") as HumanPart
	var arrays: Array = part.mixed_arrays(part.slot_index(SLOT), HumanAppearance.new().morph_weights())
	var file: FileAccess = FileAccess.open(out, FileAccess.WRITE)
	for centre: Vector3 in eye_centres():
		file.store_line("# eye %.6f %.6f %.6f" % [centre.x, centre.y, centre.z])
	for point: Vector3 in arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array:
		file.store_line("v %.6f %.6f %.6f" % [point.x, point.y, point.z])
	for uv: Vector2 in arrays[Mesh.ARRAY_TEX_UV] as PackedVector2Array:
		file.store_line("vt %.6f %.6f" % [uv.x, 1.0 - uv.y])
	var index: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	for corner: int in range(0, index.size(), 3):
		# Godot winds clockwise: flipped for the OBJ.
		file.store_line("f %d/%d %d/%d %d/%d" % [index[corner] + 1, index[corner] + 1, index[corner + 2] + 1, index[corner + 2] + 1, index[corner + 1] + 1, index[corner + 1] + 1])
	print("%s: %d vertices, %d triangles" % [out, (arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array).size(), index.size() / 3])
	quit()
