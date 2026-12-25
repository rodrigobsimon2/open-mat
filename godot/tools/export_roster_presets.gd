extends SceneTree
## godot --headless --path godot -s tools/export_roster_presets.gd -- <cache folder>
## Each head includes the preset's morphs and the same build as the bout.

func _initialize() -> void:
	var folder := OS.get_cmdline_user_args()[0]
	var part := load(HumanAssembler.PARTS_DIR % "body") as HumanPart
	var surface := part.slot_index(FaceMesh.SLOT)
	var sliders: Array[String] = []
	for row: String in CafShapeRows.rows("FACE"):
		sliders.append(CafShapeRows.slider_of(row))
	var presets: Array = []
	for index in CafProfile.FACE_COUNT:
		var look := HumanLooks.for_character("face_%02d" % index)
		presets.append(look.face)
		look.face = {}
		# The same build is added separately for each athlete.
		look.muscle = 0.5
		look.weight = 0.5
		var vertices: PackedVector3Array = part.mixed_arrays(surface, look.morph_weights())[Mesh.ARRAY_VERTEX]
		FileAccess.open(folder.path_join("preset_%02d.f32" % index), FileAccess.WRITE).store_buffer(vertices.to_byte_array())
	var athletes := {}
	for row: Dictionary in CareerRoster.all():
		var build: Vector2 = RivalBody.of(row.name, row.weight_kg).build
		var look := HumanAppearance.new()
		look.muscle = build.x
		look.weight = build.y
		var weights := look.morph_weights()
		for key: String in weights.keys():
			if not key.contains("_muscle_"):
				weights.erase(key)
		var vertices: PackedVector3Array = part.mixed_arrays(surface, weights)[Mesh.ARRAY_VERTEX]
		athletes[row.id] = row.name
		FileAccess.open(folder.path_join(row.id + ".f32"), FileAccess.WRITE).store_buffer(vertices.to_byte_array())
	var base: PackedVector3Array = part.mixed_arrays(surface, {})[Mesh.ARRAY_VERTEX]
	FileAccess.open(folder.path_join("base.f32"), FileAccess.WRITE).store_buffer(base.to_byte_array())
	var data := {"version": FaceMesh.version(), "sliders": sliders, "presets": presets, "names": athletes, "grooms": _grooms(folder)}
	FileAccess.open(folder.path_join("presets.json"), FileAccess.WRITE).store_string(JSON.stringify(data))
	quit()


func _grooms(folder: String) -> Dictionary:
	# Subsample the strand library in bind pose for front silhouette comparisons.
	var out := {}
	for kind: String in ["hair", "beard"]:
		var ids := Haircuts.ids() if kind == "hair" else HumanLooks.BEARDS
		for index in ids.size():
			if ids[index].is_empty():
				continue
			var id := kind + "_" + ids[index]
			var groom := HumanStrands.named(id)
			var data := groom.points.get_image().get_data()
			var sample := PackedVector3Array()
			var count := groom.strands * groom.per_strand
			for i in mini(4096, count):
				var at := floori(float(i) * count / mini(4096, count)) * HumanStrands.POINT_BYTES
				var share := Vector3(data.decode_u16(at), data.decode_u16(at + 2), data.decode_u16(at + 4)) / 65535.0
				sample.append(HumanStrands.BOUNDS.position + share * HumanStrands.BOUNDS.size)
			FileAccess.open(folder.path_join(id + ".f32"), FileAccess.WRITE).store_buffer(sample.to_byte_array())
			out[id] = index + 1
	return out
