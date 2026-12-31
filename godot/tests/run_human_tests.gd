extends SceneTree
## The base human (operator 09/12/2026): one MPFB mesh with morphs, rigged on
## the CAF skeleton by tools/blender/build_human_base.py. Checks the contract
## every human relies on (CAF bone names, at most four bones per vertex, the
## manifest's morphs), that skin and cloth hold in the original clips at the
## morph extremes, and how a HumanAppearance is put on a rig.

const RosterSheet: GDScript = preload("res://tools/roster_sheet.gd")
const MANIFEST: String = "res://assets/humans/base_body.json"
const PARTS: Array[String] = ["body", "eyes", "eyebrows", "eyelashes", "teeth", "rash_long", "rash_short", "shorts"]
## Floor and standing clips of the fighter (the same set as the generated body's test).
const CLIPS: Array[String] = ["HB000_02_B", "HM000_00_A", "LB000_00_A", "HG000_00_A", "AA000_00_A"]
## Morph extremes: thin and heavy, muscled and soft, and the woman.
const BODIES: Dictionary = {
	"neutral": {},
	"heavy_muscle": {"male_muscle_max_weight_max": 1.0},
	"heavy_soft": {"male_muscle_min_weight_max": 1.0},
	"thin": {"male_muscle_min_weight_min": 1.0},
	"lean_muscle": {"male_muscle_max_weight_min": 1.0},
	"woman": {"female_muscle_avg_weight_avg": 1.0},
}
## Edges past TEAR_X never; past STRETCH_X at most STRETCH_EDGES per clip
## (of ~80 000 triangle edges). The CAF's own rash guard and shorts reach
## 3.5x in the same clips.
const TEAR_X: float = 6.0
const STRETCH_X: float = 4.5
const STRETCH_EDGES: int = 6
const FIST_TEAR_X: float = 4.0
const FIST_STRETCH_X: float = 3.0

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	await process_frame
	_test_weights()
	_test_roster_collars()
	_test_strands(rig)
	_test_contract(rig.skeleton)
	for id: String in ["body", "rash_long", "shorts"]:
		await _test_skin(id, rig)
	_test_dress(rig)
	_test_medals(rig)
	_test_looks()
	_test_cloth_relief()
	_test_sheet_photo()
	rig.free()
	print("Godot human tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_roster_collars() -> void:
	var body: HumanPart = HumanAssembler.part("body")
	var checked: int = 0
	for row: Dictionary in CareerRoster.all():
		var options: Dictionary = RivalBody.of(row.name, row.weight_kg, row.get("look", {}))
		if not options.has("scan"):
			continue
		var look: HumanAppearance = HumanLooks.for_character(options.character, options)
		var weights: Dictionary = look.morph_weights()
		var base: PackedVector3Array = body.mixed_arrays(body.slot_index("head"), weights)[Mesh.ARRAY_VERTEX]
		var head: PackedVector3Array = HumanAssembler.head_points(look, weights)
		_expect(head != base, "%s keeps the photo's face" % row.id)
		for garment: String in ["rash_long", "rash_short"]:
			var cloth: PackedVector3Array = HumanAssembler.part(garment).mixed_arrays(0, weights)[Mesh.ARRAY_VERTEX]
			_expect(_collar_unchanged(base, head, cloth), "%s follows the body at the %s collar" % [row.id, garment])
			checked += 1
	_expect(checked > 0, "tested %d roster collars" % checked)


func _collar_unchanged(base: PackedVector3Array, head: PackedVector3Array, cloth: PackedVector3Array) -> bool:
	# Calibration: sample skin within 12 mm of the upper shirt, excluding the chin and mouth.
	var collar: PackedVector3Array = []
	var top: float = 0.0
	for point: Vector3 in cloth:
		if point.y > 1.42 and absf(point.x) < 0.18:
			collar.append(point)
			top = maxf(top, point.y)
	for i: int in base.size():
		if base[i].y > top + 0.012 or base[i] == head[i]:
			continue
		for point: Vector3 in collar:
			if point.distance_squared_to(base[i]) < 0.012 * 0.012:
				return false
	return not collar.is_empty()


func _test_weights() -> void:
	## MakeHuman's interpolation over the muscle x weight grid.
	_expect(HumanAppearance.node_weights(0.75) == PackedFloat32Array([0.0, 0.5, 0.5]), "0.75 lies between the average and the most")
	var look: HumanAppearance = HumanAppearance.new()
	look.muscle = 0.5
	look.weight = 0.5
	_expect(look.morph_weights() == {"male_race_caucasian": 1.0}, "the average man is the mesh itself: %s" % look.morph_weights())
	look.sex = "female"
	look.face = {"nose_width": -0.5}
	var weights: Dictionary = look.morph_weights()
	_expect(is_equal_approx(weights["female_muscle_avg_weight_avg"], 1.0), "the average woman is a shape")
	_expect(is_equal_approx(weights["face_nose_width_neg"], 0.5) and not weights.has("face_nose_width_pos"), "a slider weighs one side")


func _test_contract(skeleton: Skeleton3D) -> void:
	var manifest: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(MANIFEST))
	var shapes: Array = manifest["shapes"].map(func(s: Dictionary) -> String: return s["name"])
	for id: String in PARTS:
		var part: HumanPart = HumanAssembler.part(id)
		_expect(part != null, "the part %s was built" % id)
		if part == null:
			continue
		var unknown: Array = Array(part.morph_names()).filter(func(n: String) -> bool: return not n in shapes)
		_expect(unknown.is_empty(), "%s only has the manifest's morphs (%s)" % [id, unknown])
		var mesh: ArrayMesh = part.mixed({})
		var foreign: Array = _weighted_binds(mesh).keys().filter(func(b: int) -> bool: return skeleton.find_bone(String(part.skin.get_bind_name(b))) < 0)
		_expect(foreign.is_empty(), "%s is weighted only to bones of the fighter rig (%s)" % [id, foreign])
		_expect(_most_bones(mesh) <= 4, "%s moves each vertex with at most 4 bones" % id)
	var body: HumanPart = HumanAssembler.part("body")
	_expect(shapes.all(func(n: String) -> bool: return n in body.morph_names()), "the body has all %d morphs" % shapes.size())
	for slot: String in HumanAssembler.FIGHTER_SKIN + PackedStringArray(["collar", "torso", "upper", "sleeves", "wrists", "shorts"]):
		_expect(slot in body.slots, "the skin has the slot %s" % slot)


func _test_dress(rig: FighterRig) -> void:
	var look: HumanAppearance = HumanLooks.for_character("face_00", {})
	_expect(HumanAssembler.dress(rig, look) >= 8, "a person wears body, face and clothes")
	var meshes: Array[Node] = rig.get_node("ModelRoot").find_children("*", "MeshInstance3D", true, false)
	_expect(meshes.all(func(m: Node) -> bool: return m.has_meta(HumanAssembler.PART_META) or m.get_parent().is_in_group(HumanAssembler.STRANDS_GROUP)), "nothing of the old model is left on the rig")
	var body: MeshInstance3D = rig.skeleton.get_node(HumanAssembler.BODY_NODE) as MeshInstance3D
	_expect((body.mesh as ArrayMesh).surface_find_by_name("sleeves") >= 0, "short sleeves show the forearms")
	var long_look: HumanAppearance = HumanLooks.for_character("face_00", {"rashguard_kit": "kingz_brasil"})
	HumanAssembler.dress(rig, long_look)
	body = rig.skeleton.get_node(HumanAssembler.BODY_NODE) as MeshInstance3D
	_expect((body.mesh as ArrayMesh).surface_find_by_name("sleeves") < 0, "long sleeves hide them")
	# The ADCC allows fighting without the rash guard (operator 19/12/2026).
	HumanAssembler.dress(rig, HumanLooks.for_character("face_00", {HumanClothes.SHIRTLESS: true}))
	body = rig.skeleton.get_node(HumanAssembler.BODY_NODE) as MeshInstance3D
	_expect(rig.skeleton.get_node_or_null("HumanRashGuard") == null and rig.skeleton.get_node_or_null("HumanShorts") != null, "shirtless wears the shorts and no rash guard")
	_expect(HumanAssembler.BARE_CHEST.size() == 5 and Array(HumanAssembler.BARE_CHEST).all(func(slot: String) -> bool: return (body.mesh as ArrayMesh).surface_find_by_name(slot) >= 0), "and the skin of the whole trunk and arms is drawn")
	# The IBJJF allows leggings under the shorts, black or white (operator 20/12/2026).
	HumanAssembler.dress(rig, HumanLooks.for_character("face_00", {HumanClothes.LEGGINGS: "white"}))
	body = rig.skeleton.get_node(HumanAssembler.BODY_NODE) as MeshInstance3D
	var tights: MeshInstance3D = rig.skeleton.get_node(HumanAssembler.LYCRA_NODE) as MeshInstance3D
	_expect((body.mesh as ArrayMesh).surface_find_by_name("legs") < 0 and (tights.mesh as ArrayMesh).surface_find_by_name("legs") >= 0 and (body.mesh as ArrayMesh).surface_find_by_name("feet") >= 0, "leggings cover the legs down to the bare feet")
	_expect(tights.material_override == CompressionShorts.lycra("white") and rig.skeleton.get_node_or_null("HumanShorts") != null, "in white, under the shorts")
	HumanAssembler.dress(rig, long_look)
	body = rig.skeleton.get_node(HumanAssembler.BODY_NODE) as MeshInstance3D
	var before: Mesh = body.mesh
	_expect(HumanAssembler.reshape(rig, 1.0, 1.0) and body.mesh != before, "a heavier build changes the body worn")
	_expect(not HumanAssembler.reshape(rig, 1.0, 1.0), "the same build does nothing")
	_expect(HumanAssembler.look_of(rig) == long_look, "the rig knows who it wears")


func _test_cloth_relief() -> void:
	# Operator 10/12/2026: the plain uniform read as one smooth mass.
	var cloths: Array[StandardMaterial3D] = [
		HumanClothes.rash_guard({}),
		HumanClothes.shorts({}),
		HumanClothes.rash_guard({"rashguard_kit": "kingz_brasil"}),
		HumanClothes.shorts({"trunks_kit": "kingz"}),
	]
	for cloth: StandardMaterial3D in cloths:
		_expect(cloth.normal_enabled and cloth.normal_texture != null, "cloth has its seams and folds")
		_expect(cloth.ao_enabled and cloth.ao_texture != null, "folds are shaded")
	_expect(cloths[0].normal_texture != cloths[1].normal_texture, "shirt and shorts have their own relief")
	var kit: Texture2D = cloths[2].albedo_texture
	_expect(kit.get_size() == cloths[2].normal_texture.get_size(), "kit and relief share the texture size (%s)" % kit.get_size())


func _test_looks() -> void:
	for character: String in HumanLooks.TABLE:
		var look: HumanAppearance = HumanLooks.for_character(character)
		_expect(ResourceLoader.exists(HumanMaterials.DIR + "skin_%s.png" % look.skin), "%s has his skin (%s)" % [character, look.skin])
		_expect(look.hair in Haircuts.ids(), "%s has a listed haircut (%s)" % [character, look.hair])
		var body: PackedStringArray = HumanAssembler.part("body").morph_names()
		var unknown: Array = look.morph_weights().keys().filter(func(m: String) -> bool: return not m in body)
		_expect(unknown.is_empty(), "%s only uses morphs that exist (%s)" % [character, unknown])
	_expect(HumanLooks.hair_for(0, "buzz") == "buzz" and HumanLooks.hair_for(1, "buzz") == "", "style 0 is the face's own, style 1 shaved")
	_expect(HumanLooks.build_for(90.0).x > HumanLooks.build_for(20.0).x, "a bulkier fighter has more muscle")


func _weighted_binds(mesh: Mesh) -> Dictionary:
	## Binds that move at least one vertex (the file lists every CAF bone,
	## D_Mouth included, which the fighter rig does not have).
	var arrays: Array = mesh.surface_get_arrays(0)
	var bones: PackedInt32Array = arrays[Mesh.ARRAY_BONES]
	var weights: PackedFloat32Array = arrays[Mesh.ARRAY_WEIGHTS]
	var used: Dictionary = {}
	for slot: int in weights.size():
		if weights[slot] > 0.0:
			used[bones[slot]] = true
	return used


func _most_bones(mesh: Mesh) -> int:
	var arrays: Array = mesh.surface_get_arrays(0)
	var weights: PackedFloat32Array = arrays[Mesh.ARRAY_WEIGHTS]
	var per: int = weights.size() / (arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array).size()
	var most: int = 0
	for start: int in range(0, weights.size(), per):
		var used: int = 0
		for slot: int in range(start, start + per):
			used += int(weights[slot] > 0.0)
		most = maxi(most, used)
	return most


func _test_skin(id: String, rig: FighterRig) -> void:
	var part: HumanPart = HumanAssembler.part(id)
	var skin: Skin = HumanAssembler.bound_skin(part.skin, rig.skeleton)
	for body: String in BODIES:
		var label: String = "%s of the %s body" % [id, body]
		var mesh: ArrayMesh = part.mixed(BODIES[body])
		rig.skeleton.reset_bone_poses()
		_expect(SkinStretch.torn_edges(mesh, skin, rig.skeleton, 1.1) == 0, "%s rests undeformed on the CAF skeleton" % label)
		for clip: String in CLIPS:
			rig.pose_clip_at(clip, true, 0.5)
			var torn: int = SkinStretch.torn_edges(mesh, skin, rig.skeleton, TEAR_X)
			var stretched: int = SkinStretch.torn_edges(mesh, skin, rig.skeleton, STRETCH_X)
			_expect(torn == 0 and stretched <= STRETCH_EDGES, "%s holds in %s (%d over %.1fx, %d over %.1fx)" % [label, clip, torn, TEAR_X, stretched, STRETCH_X])
		rig.skeleton.reset_bone_poses()
		if id != "body":
			continue
		for side: String in ["L", "R"]:
			var fist: Dictionary = HandPoses.pose(side, 2)
			for bone: String in fist:
				rig.skeleton.set_bone_pose_rotation(rig.skeleton.find_bone(bone), fist[bone])
		var fist_torn: int = SkinStretch.torn_edges(mesh, skin, rig.skeleton, FIST_TEAR_X)
		var fist_stretched: int = SkinStretch.torn_edges(mesh, skin, rig.skeleton, FIST_STRETCH_X)
		_expect(fist_torn == 0 and fist_stretched <= STRETCH_EDGES, "the original fist closes the %s hand (%d over %.1fx, %d over %.1fx)" % [label, fist_torn, FIST_TEAR_X, fist_stretched, FIST_STRETCH_X])
		await process_frame
	rig.skeleton.reset_bone_poses()


func _test_strands(rig: FighterRig) -> void:
	## Operator 15/12/2026: "busque nas bibliotecas melhores cabelos e pelos faciais".
	var vertices: int = (HumanAssembler.part("body").surfaces[HumanAssembler.part("body").slot_index("head")][Mesh.ARRAY_VERTEX] as PackedVector3Array).size()
	var ids: PackedStringArray = []
	for style: String in Haircuts.ids():
		if not style.is_empty():
			ids.append("hair_" + style)
	for style: String in HumanLooks.BEARDS:
		if not style.is_empty():
			ids.append("beard_" + style)
	for id: String in ids:
		var groom: HumanStrands = HumanStrands.named(id)
		_expect(groom != null and groom.strands > 500 and groom.per_strand >= 2, "%s is a groom of strands" % id)
		if groom == null:
			continue
		var high: int = 0
		var far: float = 0.0
		for point: Vector4 in groom.curve():
			high = maxi(high, int(point.w))
			far = maxf(far, absf(point.x))
		_expect(high < vertices and far < 0.3, "%s is tied to the head (vertex %d of %d, %.2f m to the side)" % [id, high, vertices, far])
		_expect(groom.coat != null and groom.coat.get_width() > 8, "%s darkens the skin under it" % id)
	_expect(_thrown("hair_sideright01") < -0.015 and _thrown("hair_sideleft01") > 0.015, "combed right and combed left go to their sides (%.3f, %.3f m)" % [_thrown("hair_sideright01"), _thrown("hair_sideleft01")])
	_test_worn_strands(rig)


func _thrown(id: String) -> float:
	## How far to his left the longest strands of a cut end from where they grow, metres.
	var groom: HumanStrands = HumanStrands.named(id)
	var part: HumanPart = HumanAssembler.part("body")
	var head: PackedVector3Array = part.surfaces[part.slot_index("head")][Mesh.ARRAY_VERTEX]
	var curve: PackedVector4Array = groom.curve()
	var across: PackedFloat32Array = []
	for strand: int in groom.strands:
		var root: Vector4 = curve[strand * groom.per_strand]
		var tip: Vector4 = curve[(strand + 1) * groom.per_strand - 1]
		across.append(tip.x - root.x)
	across.sort()
	var tenth: int = across.size() / 10
	return across[tenth] if absf(across[tenth]) > absf(across[-tenth]) else across[-tenth]


func _test_medals(rig: FighterRig) -> void:
	## Operator 15/12/2026: "ajuste melhor as medalhas nos bustos dos atletas". On a light, an
	## average and a heavy body the disc lies against the shirt, never inside it, and the ribbon
	## goes round the neck.
	for build: Vector2 in [Vector2(0.45, 0.1), Vector2(0.7, 0.5), Vector2(1.0, 0.95)]:
		HumanAssembler.dress(rig, HumanLooks.for_character("face_00", {"build": build}))
		for nth: int in 2:
			var medal: PodiumMedal = PodiumMedal.hang(rig, 1 + nth, nth)
			var ribbon: PackedVector3Array = medal.mesh.surface_get_arrays(0)[Mesh.ARRAY_VERTEX]
			var disc: PackedVector3Array = medal.mesh.surface_get_arrays(1)[Mesh.ARRAY_VERTEX]
			var gap: Vector2 = _disc_gap(disc, HumanLooks.for_character("face_00", {"build": build}).morph_weights())
			_expect(gap.x > -0.001 and gap.x < 0.006 and gap.y < 0.02, "build %s: medal %d lies on the shirt (%.1f mm at the closest, %.1f mm at the middle)" % [build, nth, gap.x * 1000.0, gap.y * 1000.0])
			var behind: float = INF
			for point: Vector3 in ribbon:
				behind = minf(behind, point.z)
			_expect(behind < -0.02, "build %s: ribbon %d goes round the back of the neck (%.3f)" % [build, nth, behind])
		_expect(PodiumMedal.worn(rig) == 2 and PodiumMedal.hang(rig, 0) == null, "a fighter may wear two; no placement, no medal")
		for medal: Node in rig.skeleton.find_children("PodiumMedal*", "", false, false):
			medal.free()


func _disc_gap(disc: PackedVector3Array, morphs: Dictionary) -> Vector2:
	## From the rash guard to the back of the disc (m): the least over the disc, and at its middle.
	var box: AABB = AABB(disc[0], Vector3.ZERO)
	for point: Vector3 in disc:
		box = box.expand(point)
	var middle: Vector2 = Vector2(box.get_center().x, box.get_center().y)
	var shirt: HumanPart = HumanAssembler.part("rash_short")
	var least: float = INF
	var at_middle: Vector2 = Vector2(INF, 0.0)
	for slot: int in shirt.surfaces.size():
		for cloth: Vector3 in shirt.mixed_arrays(slot, morphs)[Mesh.ARRAY_VERTEX] as PackedVector3Array:
			var off: float = Vector2(cloth.x, cloth.y).distance_to(middle)
			if cloth.z < 0.0 or off > 0.04:
				continue
			var back: float = INF
			for point: Vector3 in disc:
				if Vector2(point.x - cloth.x, point.y - cloth.y).length() < 0.008:
					back = minf(back, point.z - cloth.z)
			least = minf(least, back)
			at_middle = Vector2(off, back) if off < at_middle.x and back < INF else at_middle
	return Vector2(least, at_middle.y)


func _test_worn_strands(rig: FighterRig) -> void:
	var look: HumanAppearance = HumanLooks.for_character("face_00", {"hair_style": 2, "beard": HumanLooks.BEARDS.find("full") + 1})
	HumanAssembler.dress(rig, look)
	var grown: Array = rig.skeleton.get_children().filter(func(n: Node) -> bool: return n.is_in_group(HumanAssembler.STRANDS_GROUP))
	_expect(grown.size() == 2 and grown.all(func(n: BoneAttachment3D) -> bool: return n.bone_name == HumanStrands.BONE), "hair and beard ride on the head bone (%d)" % grown.size())
	var hair_casts: bool = (grown[0].get_child(0) as MeshInstance3D).cast_shadow != GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
	_expect(hair_casts == (not rig.person.is_empty()), "only a fighter's hair is drawn in the shadow passes")
	_expect((rig.skeleton.get_node("HumanTeeth") as MeshInstance3D).cast_shadow == GeometryInstance3D.SHADOW_CASTING_SETTING_OFF, "teeth, eyes and lashes cast no shadow")
	var skin: StandardMaterial3D = HumanMaterials.skin(look)
	_expect(skin.detail_enabled and skin.detail_mask == HumanStrands.coat_of(look.strands()), "the skin is darkened under both")
	HumanAssembler.reshape(rig, 1.0, 1.0)
	grown = rig.skeleton.get_children().filter(func(n: Node) -> bool: return n.is_in_group(HumanAssembler.STRANDS_GROUP) and not n.is_queued_for_deletion())
	_expect(grown.size() == 2, "a heavier face keeps one haircut and one beard (%d)" % grown.size())
	var bald: HumanAppearance = HumanLooks.for_character("face_00", {"hair_style": 1, "beard": 0})
	_expect(bald.strands().is_empty() and not HumanMaterials.skin(bald).detail_enabled, "bald and shaved grows nothing")


func _test_sheet_photo() -> void:
	## The comparison sheet puts the neutral portrait before the crop of an old photo.
	var cache: String = OS.get_user_data_dir().path_join("sheet_photo_test")
	for folder: String in ["photos/neutras", "crops"]:
		DirAccess.make_dir_recursive_absolute(cache.path_join(folder))
	var portrait: Image = Image.create_empty(400, 400, false, Image.FORMAT_RGB8)
	portrait.fill(Color.RED)
	portrait.save_png(cache.path_join("photos/neutras/heavy_01.png"))
	var crop: Image = Image.create_empty(168, 224, false, Image.FORMAT_RGB8)
	crop.fill(Color.BLUE)
	for id: String in ["heavy_01", "heavy_02"]:
		crop.save_png(cache.path_join("crops/%s.png" % id))
	var neutral: Image = RosterSheet.photo_of(cache, "heavy_01")
	_expect(neutral.get_size() == Vector2i(168, 224), "the portrait is cut to the cell: %s" % neutral.get_size())
	_expect(neutral.get_pixel(84, 112).is_equal_approx(Color.RED), "the neutral portrait goes first")
	_expect(RosterSheet.photo_of(cache, "heavy_02").get_pixel(84, 112).is_equal_approx(Color.BLUE), "without one the old crop stands")
	_expect(RosterSheet.photo_of(cache, "heavy_03") == null, "an athlete without a photo has none")
	for file: String in ["photos/neutras/heavy_01.png", "crops/heavy_01.png", "crops/heavy_02.png", "photos/neutras", "photos", "crops", ""]:
		DirAccess.remove_absolute(cache.path_join(file).trim_suffix("/"))
