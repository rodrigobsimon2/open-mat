class_name CafCharacter
extends RefCounted
## Dresses a FighterRig with a generic character built from the original CAF parts
## (tools/export_caf_characters.py, docs/modelos_genericos.md): the roster mesh is
## dropped and the CAF meshes are re-bound to the rig's animated skeleton. Body bones
## share names and rest positions with the CAF skeleton, so every bind pose is taken
## from the rig's own rest (the vertex stays put at rest and follows its bone).
## Materials: skin tone, hair colour, clothing colours (rash guard / trunks / shirt /
## trousers) over the original part meshes; eye and eyelash keep the rig materials.
## Example: CafCharacter.dress(rig, "referee_ufc", {"shirt": Color.BLACK})

const CAF_SKIN_ROUGHNESS: float = 0.6
const ROOT: String = "res://assets/caf/characters/"
const SKIN_TONE: Color = Color(0.76, 0.57, 0.45)
const HAIR_COLOR: Color = Color(0.11, 0.08, 0.06)
## Hair: the record hair colour over the original strands (th0/<item>/had.dds); the
## "ha_t" cards are cut out by the texture alpha.
const HAIR_ALPHA_CUT: float = 0.35
const HIDDEN_PARTS: PackedStringArray = []
const FALLBACK_BONE: String = "Bip Head"
## Covers a fighter in any pose (standing, scrambles, ground) in rig space.
const BODY_AABB: AABB = AABB(Vector3(-1.6, -0.4, -1.6), Vector3(3.2, 2.8, 3.2))
const OFFICIAL_LEG_ROUGHNESS: float = 0.85
const CLOTH_NORMAL_SCALE: float = 0.15
const SKIN_NORMAL_SCALE: float = 0.35


static func exists(character: String) -> bool:
	return ResourceLoader.exists(ROOT + character + ".glb")


static func dress(rig: FighterRig, character: String, colors: Dictionary = {}) -> int:
	## Returns the number of CAF meshes attached (0 when the character is missing).
	if rig == null or rig.skeleton == null or not exists(character):
		return 0
	var packed: PackedScene = load(ROOT + character + ".glb") as PackedScene
	var source: Node = packed.instantiate()
	colors = colors.duplicate()
	_add_record_colors(character, colors)
	for old: MeshInstance3D in _meshes(rig.get_node("ModelRoot")):
		old.get_parent().remove_child(old)
		old.free()
	var attached: int = 0
	for mesh: MeshInstance3D in _meshes(source):
		var part: String = part_of(mesh.mesh.resource_name)
		if part in HIDDEN_PARTS:
			continue
		mesh.owner = null
		mesh.get_parent().remove_child(mesh)
		rig.skeleton.add_child(mesh)
		# Fixed visibility box: the CAF skin has more binds than the mesh's bone
		# AABBs, so the per-frame skinned AABB raised "bs > sbs" every frame.
		mesh.custom_aabb = BODY_AABB
		mesh.transform = Transform3D.IDENTITY
		mesh.skeleton = NodePath("..")
		mesh.skin = _rebound_skin(mesh.skin, rig.skeleton)
		mesh.material_override = material_for(rig, mesh.mesh.resource_name, part, colors)
		attached += 1
	source.free()
	return attached


static func _add_record_colors(character: String, colors: Dictionary) -> void:
	## Composed skin atlas and the record's hair colour (tools/caf_skin.py).
	var report: Variant = JSON.parse_string(FileAccess.get_file_as_string(ROOT + character + ".json"))
	if not report is Dictionary:
		return
	if report.has("skin") and not colors.has("skin_texture"):
		colors["skin_texture"] = load(ROOT + String(report["skin"])) as Texture2D
	if report.has("cloth"):
		colors["cloth"] = report["cloth"]
	if report.has("skin_normal"):
		colors["skin_normal"] = load(ROOT + String(report["skin_normal"])) as Texture2D
	if report.has("hair"):
		colors["hair_texture"] = load(ROOT + String(report["hair"])) as Texture2D
	if report.has("hair_color") and not colors.has("hair"):
		var rgb: Array = report["hair_color"]
		colors["hair"] = Color(rgb[0], rgb[1], rgb[2])


static func part_of(mesh_name: String) -> String:
	## "fighter_..._mesh_12_ha_t_yVFighterSkin" -> "ha_t"
	var tail: String = mesh_name.get_slice("_mesh_", 1)
	var after_index: String = tail.substr(tail.find("_") + 1)
	return after_index.substr(0, after_index.rfind("_y")) if after_index.rfind("_y") > 0 else after_index


static func _rebound_skin(skin: Skin, skeleton: Skeleton3D) -> Skin:
	var rebound: Skin = skin.duplicate() as Skin
	for bind: int in range(rebound.get_bind_count()):
		var bind_name: String = String(rebound.get_bind_name(bind))
		var bone: int = skeleton.find_bone(bind_name)
		# Hair-strand bones (kami_*) belong to the roster rig's own haircut and are not
		# driven for CAF hair: strands bound to them stretched down to the hips.
		if bone < 0 or bind_name.begins_with("kami_"):
			# CAF-only helper (D_Mouth, parent of the jaw bones) rides with the head.
			bone = skeleton.find_bone(FALLBACK_BONE)
			rebound.set_bind_name(bind, FALLBACK_BONE)
		rebound.set_bind_bone(bind, bone)
		rebound.set_bind_pose(bind, skeleton.get_bone_global_rest(bone).affine_inverse())
	return rebound


static func material_for(rig: FighterRig, mesh_name: String, part: String, colors: Dictionary) -> Material:
	if "yVFighterEye" in mesh_name:
		return rig._make_eye_material()
	if part == "bo_t":
		return rig._make_eyelash_material()
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.roughness = 0.7
	var kind: String = part.get_slice("_", 0)
	# Clothing parts carry the skin they leave visible (shader yVFighterSkin), e.g.
	# the trunks' thighs and the rash guard's hands: paint those as skin.
	# The scalp cap ("ha" with the skin shader) maps the skin atlas, where the composed
	# hair (stubble, hairline) already sits: only the cards ("ha_t") use the strands.
	if kind == "ha" and part != "ha_t" and "yVFighterSkin" in mesh_name and colors.get("skin_texture") is Texture2D:
		kind = "skin"
	elif kind not in ["ha", "be", "mu"] and ("yVFighterSkin" in mesh_name or "yVFighterEasy" in mesh_name):
		# Officials: the legs left bare by the trunks become trousers, the feet socks.
		if colors.has("trousers") and kind in ["pa", "lk", "rk"]:
			material.albedo_color = colors["trousers"]
			material.roughness = OFFICIAL_LEG_ROUGHNESS
			return material
		if colors.has("socks") and kind in ["lf", "rf"]:
			material.albedo_color = colors["socks"]
			material.roughness = 0.8
			return material
		kind = "skin"
	_apply_cloth_textures(material, part, colors)
	match kind:
		"ha", "be", "mu":
			material.albedo_color = colors.get("hair", HAIR_COLOR)
			material.roughness = 0.85
			if kind == "ha" and colors.get("hair_texture") is Texture2D:
				material.albedo_texture = colors["hair_texture"]
				if part == "ha_t":
					material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA_SCISSOR
					material.alpha_scissor_threshold = HAIR_ALPHA_CUT
					material.cull_mode = BaseMaterial3D.CULL_DISABLED
		"rg", "rn":
			material.albedo_color = colors.get("rashguard", Color(0.12, 0.12, 0.13))
			material.roughness = 0.55
		"pa":
			material.albedo_color = colors.get("trunks", Color(0.1, 0.1, 0.11))
			# Officials: same fabric as the painted legs so the spats edge does not show.
			material.roughness = OFFICIAL_LEG_ROUGHNESS if colors.has("trousers") else 0.75
		"sh":
			# sh_u and sh_b (ms2) are the shirt's upper and lower halves, not trousers.
			material.albedo_color = colors.get("shirt", Color(0.04, 0.04, 0.045))
			material.roughness = 0.9
		_:
			# Skin: composed atlas (face, tone) unless a flat tone was asked; "skin_tint"
			# multiplies it (Create A Fighter skin shade). Albedo is always set, so a
			# missing atlas never leaves the mesh white.
			if colors.get("skin_texture") is Texture2D and not colors.has("skin"):
				material.albedo_texture = colors["skin_texture"]
				material.albedo_color = colors.get("skin_tint", Color.WHITE)
			else:
				material.albedo_color = colors.get("skin", SKIN_TONE)
			if colors.get("skin_normal") is Texture2D:
				# Muscle definition (tf0).
				material.normal_enabled = true
				material.normal_texture = colors["skin_normal"]
				material.normal_scale = SKIN_NORMAL_SCALE
			FighterRig.add_skin_response(material, CAF_SKIN_ROUGHNESS)
	return material


static func _apply_cloth_textures(material: StandardMaterial3D, part: String, colors: Dictionary) -> void:
	## Original clothing detail (gray, tinted by albedo_color) and fabric normals.
	var cloth: Dictionary = colors.get("cloth", {})
	var key: String = "rg" if part.begins_with("rg") else part
	if not cloth.has(key):
		return
	var files: Dictionary = cloth[key]
	if files.has("d"):
		material.albedo_texture = load(ROOT + String(files["d"])) as Texture2D
	if files.has("n"):
		material.normal_enabled = true
		material.normal_texture = load(ROOT + String(files["n"])) as Texture2D
		material.normal_scale = CLOTH_NORMAL_SCALE


static func _meshes(root: Node) -> Array[MeshInstance3D]:
	var found: Array[MeshInstance3D] = []
	for child: Node in root.get_children():
		if child is MeshInstance3D:
			found.append(child)
		found.append_array(_meshes(child))
	return found
