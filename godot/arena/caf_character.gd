class_name CafCharacter
extends RefCounted
## Dresses a FighterRig with a generic character built from the original CAF parts
## (tools/export_caf_characters.py, AGENTS.md): the roster mesh is
## dropped and the CAF meshes are re-bound to the rig's animated skeleton. Body bones
## share names and rest positions with the CAF skeleton, so every bind pose is taken
## from the rig's own rest (the vertex stays put at rest and follows its bone).
## Materials: skin tone, hair colour, clothing colours (rash guard / trunks / shirt /
## trousers) over the original part meshes; eye and eyelash keep the rig materials.
## `character` is a CAF record name ("face_03").
## Example: CafCharacter.dress(rig, "referee_ufc", {"shirt": Color.BLACK})

## 0.45 since 06/12/2026: the original skin shows a broad highlight on shoulders,
## back and thighs (analysis/graphics_gap/README.md, item 3).
const CAF_SKIN_ROUGHNESS: float = 0.6
const ROOT: String = "res://assets/caf/characters/"
const SKIN_TONE: Color = Color(0.76, 0.57, 0.45)
const HAIR_COLOR: Color = Color(0.11, 0.08, 0.06)
const HAIR_ROUGHNESS: float = 0.6
const HAIR_ANISOTROPY: float = 0.6
## Lycra: 0.55 left shapeless shiny blotches on the black rash guard
## (analysis/graphics_gap item 5).
const RASH_GUARD_ROUGHNESS: float = 0.7
## Hair: the record hair colour over the original strands (th0/<item>/had.dds); the
## "ha_t" cards are cut out by the texture alpha.
const HAIR_ALPHA_CUT: float = 0.35
const HIDDEN_PARTS: PackedStringArray = []
## The body's arms exported under the rash guard (tools/export_caf_characters.py).
const ARMS_PART: String = "ba"
## Bare legs and the fight shorts over them (CompressionShorts goes in between).
const LEGS_PART: String = "pa"
const TRUNKS_PART: String = "pa_s"
const FALLBACK_BONE: String = "Bip Head"
## Meshes added by attach_extra carry the model they came from.
const EXTRA_META: StringName = &"caf_extra_source"
## Covers a fighter in any pose (standing, scrambles, ground) in rig space.
const BODY_AABB: AABB = AABB(Vector3(-1.6, -0.4, -1.6), Vector3(3.2, 2.8, 3.2))
const OFFICIAL_LEG_ROUGHNESS: float = 0.85
## 0.3 since 06/12/2026 (item 3); at 0.75 the skin relief reads as veins.
const CLOTH_NORMAL_SCALE: float = 0.3
const SKIN_NORMAL_SCALE: float = 0.3


static func base_path(character: String) -> String:
	## "face_03" -> ROOT + "face_03"
	return ROOT + character


static func exists(character: String) -> bool:
	return ResourceLoader.exists(base_path(character) + ".glb")


static func dress(rig: FighterRig, character: String, colors: Dictionary = {}) -> int:
	## Returns the number of CAF meshes attached (0 when the character is missing).
	if rig == null or rig.skeleton == null or not exists(character):
		return 0
	var packed: PackedScene = load(base_path(character) + ".glb") as PackedScene
	var source: Node = packed.instantiate()
	colors = colors.duplicate()
	_add_record_colors(character, colors)
	# Another haircut (Create A Fighter HAIR STYLE): its meshes, strands and the
	# face's atlas composed with it (CafHairStyles) replace the face's own.
	var style: int = int(colors.get("hair_style", 0))
	if not CafHairStyles.available(character, style):
		style = 0
	if style > 0:
		colors["skin_texture"] = load(CafHairStyles.skin_path(character, style)) as Texture2D
		colors.erase("hair_texture")
		var strands: Texture2D = CafHairStyles.strands(style)
		if strands != null:
			colors["hair_texture"] = strands
	for old: MeshInstance3D in _meshes(rig.get_node("ModelRoot")):
		old.get_parent().remove_child(old)
		old.free()
	var attached: int = _attach(rig, source, colors, style > 0)
	source.free()
	if style > 0:
		var haircut: Node = CafHairStyles.scene(style).instantiate()
		attached += _attach(rig, haircut, colors, false)
		haircut.free()
	# Generated generic body in place of the CAF skin (GenericBaseBody).
	if colors.get("base_body", false):
		colors["skin_tone"] = record_skin_tone(character)
		if not colors.has("base_body_id"):
			colors["base_body_id"] = GenericBaseBody.body_for(colors["skin_tone"], character)
	if colors.get("base_body", false) and GenericBaseBody.wear(rig, colors, not _short_sleeves(colors)) != null:
		attached += 1
	return attached


static func _attach(rig: FighterRig, source: Node, colors: Dictionary, skip_hair: bool) -> int:
	## Move the meshes of `source` onto the rig's skeleton with their materials.
	var attached: int = 0
	var worn: Dictionary[String, MeshInstance3D] = {}
	for mesh: MeshInstance3D in _meshes(source):
		var part: String = part_of(mesh.mesh.resource_name)
		if part in HIDDEN_PARTS or (skip_hair and part.begins_with("ha")):
			continue
		# Expose the body's arms wherever the rash guard has a short sleeve.
		if part == ARMS_PART and not _short_sleeves(colors):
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
		worn[part] = mesh
		attached += 1
	# Fighters only: officials wear trousers.
	if not colors.has("trousers"):
		CompressionShorts.wear(worn.get(LEGS_PART), worn.get(TRUNKS_PART))
	return attached


static func _add_record_colors(character: String, colors: Dictionary) -> void:
	## Composed skin atlas and the record's hair colour (tools/caf_skin.py).
	## Files named in the report sit next to it.
	var report_path: String = base_path(character) + ".json"
	if not FileAccess.file_exists(report_path):
		return
	var report: Variant = JSON.parse_string(FileAccess.get_file_as_string(report_path))
	if not report is Dictionary:
		return
	var dir: String = report_path.get_base_dir() + "/"
	if report.has("skin") and not colors.has("skin_texture"):
		colors["skin_texture"] = load(dir + String(report["skin"])) as Texture2D
	if report.has("cloth"):
		colors["cloth"] = report["cloth"]
	if report.has("skin_normal"):
		colors["skin_normal"] = load(dir + String(report["skin_normal"])) as Texture2D
	if report.has("hair"):
		colors["hair_texture"] = load(dir + String(report["hair"])) as Texture2D
	if report.has("hair_color") and not colors.has("hair"):
		var rgb: Array = report["hair_color"]
		colors["hair"] = Color(rgb[0], rgb[1], rgb[2])


static func record_skin_tone(character: String) -> Color:
	## The record's skin tone (tools/caf_skin.py report), the colour its face
	## atlas is painted in; SKIN_TONE when the report has none.
	var report_path: String = base_path(character) + ".json"
	if not FileAccess.file_exists(report_path):
		return SKIN_TONE
	var report: Variant = JSON.parse_string(FileAccess.get_file_as_string(report_path))
	if not report is Dictionary or not (report as Dictionary).has("skin_tone"):
		return SKIN_TONE
	var rgb: Array = report["skin_tone"]
	return Color(float(rgb[0]), float(rgb[1]), float(rgb[2]))


static func part_of(mesh_name: String) -> String:
	## "fighter_..._mesh_12_ha_t_yVFighterSkin" -> "ha_t"
	var tail: String = mesh_name.get_slice("_mesh_", 1)
	var after_index: String = tail.substr(tail.find("_") + 1)
	return after_index.substr(0, after_index.rfind("_y")) if after_index.rfind("_y") > 0 else after_index


static func attach_extra(rig: FighterRig, glb_path: String, material: Material, keep_binds: bool = true) -> int:
	## Adds the skinned meshes of another model (e.g. the referee's uniform,
	## tools/export_referee_outfit.py) on top of what the rig wears, with one
	## material. `keep_binds`: the model's own inverse binds are kept and only
	## the bone indices are remapped by name, so clothing modelled on the
	## original's rest pose still sits on this rig's bones.
	if rig == null or rig.skeleton == null or not ResourceLoader.exists(glb_path):
		return 0
	var source: Node = (load(glb_path) as PackedScene).instantiate()
	var attached: int = 0
	for mesh: MeshInstance3D in _meshes(source):
		mesh.owner = null
		mesh.get_parent().remove_child(mesh)
		rig.skeleton.add_child(mesh)
		mesh.custom_aabb = BODY_AABB
		mesh.transform = Transform3D.IDENTITY
		mesh.skeleton = NodePath("..")
		mesh.skin = _renamed_skin(mesh.skin, rig.skeleton) if keep_binds else _rebound_skin(mesh.skin, rig.skeleton)
		mesh.material_override = material
		mesh.set_meta(EXTRA_META, glb_path)
		attached += 1
	source.free()
	return attached


static func _renamed_skin(skin: Skin, skeleton: Skeleton3D) -> Skin:
	## Same bind poses, bone indices looked up by name on `skeleton`.
	var renamed: Skin = skin.duplicate() as Skin
	for bind: int in range(renamed.get_bind_count()):
		var bone: int = skeleton.find_bone(String(renamed.get_bind_name(bind)))
		if bone < 0:
			bone = skeleton.find_bone(FALLBACK_BONE)
			renamed.set_bind_name(bind, FALLBACK_BONE)
		renamed.set_bind_bone(bind, bone)
	return renamed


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
			# Strand sheen along the hair (analysis/graphics_gap item 6; M4, 06/12/2026).
			material.roughness = HAIR_ROUGHNESS
			material.anisotropy_enabled = true
			material.anisotropy = HAIR_ANISOTROPY
			if kind == "ha" and colors.get("hair_texture") is Texture2D:
				material.albedo_texture = colors["hair_texture"]
				if part == "ha_t":
					material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA_SCISSOR
					material.alpha_scissor_threshold = HAIR_ALPHA_CUT
					material.cull_mode = BaseMaterial3D.CULL_DISABLED
		"rg", "rn":
			material.roughness = RASH_GUARD_ROUGHNESS
			var kit: Texture2D = CafRashKits.texture(String(colors.get("rashguard_kit", ""))) if kind == "rg" else null
			if kit != null:
				_wear_kit(material, kit)
			else:
				_wear_standard(material, colors, kind == "rg", "rashguard")
			if kind == "rg" and _short_sleeves(colors):
				material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA_SCISSOR
				material.alpha_scissor_threshold = 0.5
				material.cull_mode = BaseMaterial3D.CULL_DISABLED
		"pa":
			var trunks_kit: Texture2D = CafTrunksKits.texture(String(colors.get("trunks_kit", ""))) if part == "pa_s" else null
			if trunks_kit != null:
				_wear_kit(material, trunks_kit)
			else:
				_wear_standard(material, colors, part == "pa_s", "trunks")
			# Officials: same fabric as the painted legs so the spats edge does not show.
			material.roughness = OFFICIAL_LEG_ROUGHNESS if colors.has("trousers") else 0.75
			if part == TRUNKS_PART and not colors.has("trousers"):
				# The trunks are a single-sided shell: their inside was see-through.
				material.next_pass = CompressionShorts.lining()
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


static func _short_sleeves(colors: Dictionary) -> bool:
	var id: String = String(colors.get("rashguard_kit", ""))
	return not CafRashKits.exists(id) or CafRashKits.short_sleeves(id)


static func _wear_standard(material: StandardMaterial3D, colors: Dictionary, uses_standard_uv: bool, garment: String) -> void:
	var fabric: Color = colors.get(garment, CafStandardUniform.DARK)
	var logo: Texture2D = colors.get("team_logo") as Texture2D
	var rash: bool = garment == "rashguard"
	if uses_standard_uv and bool(colors.get("standard_uniform", false)):
		_wear_kit(material, CafStandardUniform.garment_texture(logo, fabric, rash))
	else:
		if uses_standard_uv and rash:
			_wear_kit(material, CafStandardUniform.SLEEVE_MASK)
		material.albedo_color = fabric


static func _wear_kit(material: StandardMaterial3D, kit: Texture2D) -> void:
	## Rash guard or trunks kit (CafRashKits, CafTrunksKits): the kit's own colours as albedo, and the
	## original grey diffuse (seams, shading), which tints the plain colour,
	## multiplied over it as the detail layer on the same UVs.
	var seams: Texture2D = material.albedo_texture
	material.albedo_texture = kit
	material.albedo_color = Color.WHITE
	if seams != null:
		material.detail_enabled = true
		material.detail_albedo = seams
		material.detail_blend_mode = BaseMaterial3D.BLEND_MODE_MUL
		material.detail_uv_layer = BaseMaterial3D.DETAIL_UV_1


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
