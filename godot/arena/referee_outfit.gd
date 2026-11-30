class_name RefereeOutfit
extends RefCounted
## Dresses the stand-in referee (the fighter mesh, docs/sfx_juiz.md) as a BJJ
## referee: black T-shirt, black trousers and black socks, skin on the head,
## neck, forearms and hands. The original referee model (chara/990-991 .prm)
## is not decoded yet, so the clothing is painted per vertex from the skin
## weights and pushed slightly along the normal so it reads as fabric.
## The colours are parameters: CornerTeam dresses the cornermen in their
## corner's T-shirt with the same black trousers.
## Example: RefereeOutfit.apply(referee.rig)
## Example: RefereeOutfit.apply(rig, BroadcastStyle.RED, Color(0.55, 0.38, 0.28))

enum Part { SKIN, SHIRT, TROUSERS, SOCKS }

const BLACK: Color = Color(0.035, 0.035, 0.04)
const SKIN: Color = Color(0.82, 0.64, 0.52)
## Fabric thickness (m) pushed along the normal per part.
const THICKNESS: Dictionary = {
	Part.SKIN: 0.0, Part.SHIRT: 0.012, Part.TROUSERS: 0.03, Part.SOCKS: 0.004
}
const SHADER_CODE: String = """
shader_type spatial;
render_mode cull_back;
uniform float roughness_cloth = 0.92;
uniform float roughness_skin = 0.65;
varying float cloth;
void vertex() {
	cloth = step(0.001, COLOR.a);
	VERTEX += NORMAL * COLOR.a * 0.1;
}
void fragment() {
	ALBEDO = COLOR.rgb;
	ROUGHNESS = mix(roughness_skin, roughness_cloth, cloth);
}
"""

const WAIST_SHADER_CODE: String = """
shader_type spatial;
uniform vec3 albedo = vec3(0.0025, 0.0025, 0.003);
void vertex() {
	VERTEX -= NORMAL * COLOR.a * 0.15;
}
void fragment() {
	ALBEDO = albedo;
	ROUGHNESS = 0.8;
}
"""
## Trouser offsets: slim straight trousers; the trunks' hem is tucked inside
## them (_tuck_trunks) instead of being covered by wide legs.
const TROUSER_THIGH_M: float = 0.03
const TROUSER_HIP_M: float = 0.03
const TROUSER_KNEE_M: float = 0.022
const TROUSER_CALF_M: float = 0.02
const FABRIC_SCALE_M: float = 0.1
const TUCK_SCALE_M: float = 0.15
const PROFILE_BINS: int = 10

## The referee's uniform (operator 30/11/2026: black polo and trousers like the
## original UFC referee): generic CAF head and arms ("referee_polo") plus the
## original's polo, trousers with belt, shoes and grey latex gloves
## (tools/export_referee_outfit.py; his head and face are not used).
const POLO_CHARACTER: String = "referee_polo"
const UNIFORM_GLB: String = "res://assets/referee/outfit/polo_outfit.glb"
const UNIFORM_COLOR: String = "res://assets/referee/outfit/polo_color.png"
const UNIFORM_NORMAL: String = "res://assets/referee/outfit/polo_normal.png"
const UNIFORM_GROW_M: float = 0.012
## Skin ring between the generic forearm and hand (the original's wrist mesh),
## in the generic body's skin tone (referee_polo.json "skin_tone").
const WRISTS_GLB: String = "res://assets/referee/outfit/polo_wrists.glb"
const POLO_REPORT: String = "res://assets/caf/characters/referee_polo.json"

static var _shader: Shader
static var _uniform_material: StandardMaterial3D
static var _wrist_material: StandardMaterial3D


static func dress_uniform(rig: FighterRig) -> int:
	## Meshes attached (0 when the exported parts are missing).
	## Example: RefereeOutfit.dress_uniform(referee.rig)
	if not ResourceLoader.exists(UNIFORM_GLB) or not CafCharacter.exists(POLO_CHARACTER):
		return 0
	var body: int = CafCharacter.dress(rig, POLO_CHARACTER, {})
	if body == 0:
		return 0
	var extra: int = CafCharacter.attach_extra(rig, UNIFORM_GLB, uniform_material())
	extra += CafCharacter.attach_extra(rig, WRISTS_GLB, wrist_material())
	return body + extra


static func wrist_material() -> StandardMaterial3D:
	if _wrist_material == null:
		_wrist_material = StandardMaterial3D.new()
		var tone: Color = Color(0.776, 0.6, 0.475)
		var report: Variant = JSON.parse_string(FileAccess.get_file_as_string(POLO_REPORT)) if FileAccess.file_exists(POLO_REPORT) else null
		if report is Dictionary and (report as Dictionary).has("skin_tone"):
			var rgb: Array = report["skin_tone"]
			tone = Color(float(rgb[0]), float(rgb[1]), float(rgb[2]))
		_wrist_material.albedo_color = tone
		FighterRig.add_skin_response(_wrist_material, CafCharacter.CAF_SKIN_ROUGHNESS)
		# The original's ring is a little wider than the generic forearm.
		_wrist_material.grow = true
		_wrist_material.grow_amount = -0.006
	return _wrist_material


static func uniform_material() -> StandardMaterial3D:
	if _uniform_material == null:
		_uniform_material = StandardMaterial3D.new()
		_uniform_material.albedo_texture = load(UNIFORM_COLOR) as Texture2D
		_uniform_material.normal_enabled = true
		_uniform_material.normal_texture = load(UNIFORM_NORMAL) as Texture2D
		_uniform_material.normal_scale = 0.4
		_uniform_material.roughness = 0.85
		# The generic arms are a little thicker than the original's: the fabric
		# stands off the skin along the normals so the sleeves are not pierced.
		_uniform_material.grow = true
		_uniform_material.grow_amount = UNIFORM_GROW_M
	return _uniform_material


static func _fabric_at(bone: String, point: Vector3, skeleton: Skeleton3D) -> float:
	## Thigh fabric tapers along the bone (bind pose): roomy at the hip so the
	## trunks' hem stays inside, slim from mid-thigh to the knee.
	var name: String = bone.to_lower()
	if not "thigh" in name:
		return fabric_for_bone(bone)
	var side: String = "L" if " l " in (" " + name + " ").replace("bip l", " l ") else "R"
	if "bip r" in name or "r_fat" in name:
		side = "R"
	elif "bip l" in name or "l_fat" in name:
		side = "L"
	var hip: Vector3 = _rest_origin(skeleton, "Bip %s Thigh" % side)
	var knee: Vector3 = _rest_origin(skeleton, "Bip %s Calf" % side)
	var axis: Vector3 = knee - hip
	var t: float = clampf((point - hip).dot(axis) / maxf(axis.length_squared(), 0.0001), 0.0, 1.0)
	return _taper(t)


static func _rest_origin(skeleton: Skeleton3D, bone_name: String) -> Vector3:
	var bone: int = skeleton.find_bone(bone_name)
	return skeleton.get_bone_global_rest(bone).origin if bone >= 0 else Vector3.ZERO


static func fabric_for_bone(bone: String) -> float:
	## Cloth offset (m) by bone: loose trousers wide at the thigh so the trunks'
	## hem disappears inside them, tapering to the ankle; a fitted T-shirt.
	var name: String = bone.to_lower()
	if "thigh" in name or "pelvis" in name or name == "bip":
		return TROUSER_THIGH_M
	if "knee" in name:
		return TROUSER_KNEE_M
	if "calf" in name:
		return TROUSER_CALF_M
	if "foot" in name or "toe" in name:
		return float(THICKNESS[Part.SOCKS])
	return float(THICKNESS[part_for_bone(bone)])


static func part_for_bone(bone: String) -> Part:
	## Short sleeves end above the elbow; the trousers cover thighs and calves.
	var name: String = bone.to_lower()
	if "foot" in name or "toe" in name:
		return Part.SOCKS
	if "thigh" in name or "calf" in name or "knee" in name or "pelvis" in name:
		return Part.TROUSERS
	if name == "bip":
		return Part.TROUSERS
	if "upperarm" in name or "uparm" in name or "fat_arm" in name or "clavicle" in name:
		return Part.SHIRT
	if "spine" in name or "chest" in name or "c_c_fat" in name:
		return Part.SHIRT
	return Part.SKIN


static func apply(rig: FighterRig, shirt: Color = BLACK, skin: Color = SKIN) -> void:
	if rig == null or rig.skeleton == null:
		return
	var meshes: Array[Node] = rig.find_children("*", "MeshInstance3D", true, false)
	var profile: Dictionary = _thigh_profile(meshes, rig.skeleton)
	for node: Node in meshes:
		var mesh_instance: MeshInstance3D = node as MeshInstance3D
		var mesh_name: String = mesh_instance.mesh.resource_name if mesh_instance.mesh else ""
		if "shorts_" in mesh_name:
			# The waist exists only in the trunks mesh: kept black and pulled
			# inside the trousers so its flared hem never shows (read as shorts).
			_tuck_trunks(mesh_instance, rig.skeleton, profile)
		elif "body_yVFighterSkin" in mesh_name:
			_dress(mesh_instance, rig.skeleton, shirt, skin)
		elif "yVFighterSkin" in mesh_name and skin != SKIN:
			var face: StandardMaterial3D = StandardMaterial3D.new()  # eyelid skin
			face.albedo_color = skin
			face.roughness = 0.65
			mesh_instance.material_override = face


static func _dress(
	mesh_instance: MeshInstance3D, skeleton: Skeleton3D, shirt: Color, skin_tone: Color
) -> void:
	var source: ArrayMesh = mesh_instance.mesh as ArrayMesh
	if source == null:
		return
	var dressed: ArrayMesh = ArrayMesh.new()
	dressed.resource_name = source.resource_name
	for surface: int in range(source.get_surface_count()):
		var arrays: Array = source.surface_get_arrays(surface)
		arrays[Mesh.ARRAY_COLOR] = _colors(arrays, mesh_instance.skin, skeleton, shirt, skin_tone)
		dressed.add_surface_from_arrays(
			source.surface_get_primitive_type(surface),
			arrays,
			[],
			{},
			Mesh.ARRAY_FLAG_USE_8_BONE_WEIGHTS if _eight_weights(source, surface) else 0
		)
	mesh_instance.mesh = dressed
	var material: ShaderMaterial = ShaderMaterial.new()
	if _shader == null:
		_shader = Shader.new()
		_shader.code = SHADER_CODE
	material.shader = _shader
	mesh_instance.material_override = material


static func _leg_axis(skeleton: Skeleton3D, side: String) -> Array[Vector3]:
	return [
		_rest_origin(skeleton, "Bip %s Thigh" % side), _rest_origin(skeleton, "Bip %s Calf" % side)
	]


static func _radial(point: Vector3, axis: Array[Vector3]) -> Vector2:
	## (t along hip->knee, radial distance) in the bind pose.
	var line: Vector3 = axis[1] - axis[0]
	var t: float = (point - axis[0]).dot(line) / maxf(line.length_squared(), 0.0001)
	var radial: float = (point - (axis[0] + line * t)).length()
	return Vector2(t, radial)


static func _thigh_profile(meshes: Array[Node], skeleton: Skeleton3D) -> Dictionary:
	## Widest body thigh radius per side and bin along the bone (the body mesh has no
	## upper thigh under the trunks: empty bins take the nearest measured one).
	var profile: Dictionary = {}
	for side: String in ["L", "R"]:
		var axis: Array[Vector3] = _leg_axis(skeleton, side)
		var sums: PackedFloat32Array = PackedFloat32Array()
		var counts: PackedInt32Array = PackedInt32Array()
		sums.resize(PROFILE_BINS)
		counts.resize(PROFILE_BINS)
		for node: Node in meshes:
			var mesh_instance: MeshInstance3D = node as MeshInstance3D
			if (
				mesh_instance.mesh == null
				or not "body_yVFighterSkin" in mesh_instance.mesh.resource_name
			):
				continue
			var arrays: Array = mesh_instance.mesh.surface_get_arrays(0)
			var vertices: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
			var bones: PackedInt32Array = arrays[Mesh.ARRAY_BONES]
			var per_vertex: int = bones.size() / maxi(vertices.size(), 1)
			for vertex: int in range(vertices.size()):
				var bone_name: String = _bone_name(
					bones[vertex * per_vertex], mesh_instance.skin, skeleton
				)
				if (
					bone_name != "Bip %s Thigh" % side
					and not bone_name.begins_with("%s_fat_thigh" % side.to_lower())
				):
					continue
				var radial: Vector2 = _radial(vertices[vertex], axis)
				if radial.x < 0.0 or radial.x >= 1.0:
					continue
				var bin: int = int(radial.x * PROFILE_BINS)
				sums[bin] = maxf(sums[bin], radial.y)  # widest point: never under the skin
				counts[bin] += 1
		var radii: PackedFloat32Array = PackedFloat32Array()
		radii.resize(PROFILE_BINS)
		var last: float = 0.08
		for bin: int in range(PROFILE_BINS - 1, -1, -1):  # knee upward: fill gaps
			if counts[bin] > 0:
				last = sums[bin]
			radii[bin] = last
		profile[side] = radii
	return profile


static func _tuck_trunks(
	mesh_instance: MeshInstance3D,
	skeleton: Skeleton3D,
	profile: Dictionary,
	ease: Vector2 = Vector2(TROUSER_HIP_M, TROUSER_KNEE_M),
	color: Color = BLACK,
	max_tuck: float = 0.15
) -> void:
	## The trunks' leg tubes become the upper trousers: each thigh-bound vertex
	## is pulled in to the body thigh radius + the trouser fabric, so the wide
	## board-shorts hem never shows; the waist (pelvis-bound) keeps its shape.
	var source: ArrayMesh = mesh_instance.mesh as ArrayMesh
	if source == null:
		return
	var tucked: ArrayMesh = ArrayMesh.new()
	tucked.resource_name = source.resource_name
	var axes: Dictionary = {"L": _leg_axis(skeleton, "L"), "R": _leg_axis(skeleton, "R")}
	for surface: int in range(source.get_surface_count()):
		var arrays: Array = source.surface_get_arrays(surface)
		var vertices: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
		var bones: PackedInt32Array = arrays[Mesh.ARRAY_BONES]
		var weights: PackedFloat32Array = arrays[Mesh.ARRAY_WEIGHTS]
		var per_vertex: int = bones.size() / maxi(vertices.size(), 1)
		var colors: PackedColorArray = PackedColorArray()
		colors.resize(vertices.size())
		for vertex: int in range(vertices.size()):
			var thigh: float = 0.0
			var side: String = ""
			for slot: int in range(per_vertex):
				var bone_name: String = _bone_name(
					bones[vertex * per_vertex + slot], mesh_instance.skin, skeleton
				)
				if "Thigh" in bone_name or "fat_thigh" in bone_name:
					thigh += weights[vertex * per_vertex + slot]
					if side == "":
						side = "L" if (" L " in bone_name or bone_name.begins_with("l_")) else "R"
			var shrink: float = 0.0
			if side != "" and thigh > 0.0:
				var radial: Vector2 = _radial(vertices[vertex], axes[side])
				var bin: int = clampi(int(radial.x * PROFILE_BINS), 0, PROFILE_BINS - 1)
				var wanted: float = (
					(profile[side] as PackedFloat32Array)[bin]
					+ lerpf(ease.x, ease.y, smoothstep(0.25, 0.85, radial.x))
				)
				shrink = clampf((radial.y - wanted) * clampf(thigh * 1.5, 0.0, 1.0), 0.0, max_tuck)
			colors[vertex] = Color(0.0, 0.0, 0.0, shrink / TUCK_SCALE_M)
		arrays[Mesh.ARRAY_COLOR] = colors
		tucked.add_surface_from_arrays(
			source.surface_get_primitive_type(surface),
			arrays,
			[],
			{},
			Mesh.ARRAY_FLAG_USE_8_BONE_WEIGHTS if _eight_weights(source, surface) else 0
		)
	mesh_instance.mesh = tucked
	var shader: Shader = Shader.new()
	shader.code = WAIST_SHADER_CODE
	var material: ShaderMaterial = ShaderMaterial.new()
	material.shader = shader
	var linear: Color = color.srgb_to_linear()
	material.set_shader_parameter("albedo", Vector3(linear.r, linear.g, linear.b))
	mesh_instance.material_override = material


static func _taper(t: float) -> float:
	## Trouser fabric offset along the thigh (t: 0 hip, 1 knee).
	return lerpf(TROUSER_HIP_M, TROUSER_KNEE_M, smoothstep(0.25, 0.85, t))


static func _eight_weights(mesh: ArrayMesh, surface: int) -> bool:
	return (mesh.surface_get_format(surface) & Mesh.ARRAY_FLAG_USE_8_BONE_WEIGHTS) != 0


static func _colors(
	arrays: Array, skin: Skin, skeleton: Skeleton3D, shirt: Color, skin_tone: Color
) -> PackedColorArray:
	var vertices: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var bones: PackedInt32Array = arrays[Mesh.ARRAY_BONES]
	var weights: PackedFloat32Array = arrays[Mesh.ARRAY_WEIGHTS]
	var colors: PackedColorArray = PackedColorArray()
	colors.resize(vertices.size())
	var per_vertex: int = bones.size() / maxi(vertices.size(), 1)
	for vertex: int in range(vertices.size()):
		var votes: Dictionary = {}
		var fabric: float = 0.0
		var total: float = 0.0
		for slot: int in range(per_vertex):
			var weight: float = weights[vertex * per_vertex + slot]
			if weight <= 0.0:
				continue
			var bone_name: String = _bone_name(bones[vertex * per_vertex + slot], skin, skeleton)
			var part: Part = part_for_bone(bone_name)
			votes[part] = float(votes.get(part, 0.0)) + weight
			fabric += weight * _fabric_at(bone_name, vertices[vertex], skeleton)
			total += weight
		var best: Part = Part.SKIN
		var best_weight: float = -1.0
		for part: Part in votes:
			if float(votes[part]) > best_weight:
				best = part
				best_weight = float(votes[part])
		# Weighted by bone so the trousers taper smoothly from hip to ankle.
		var thickness: float = 0.0
		if best != Part.SKIN and total > 0.0:
			thickness = (fabric / total) / FABRIC_SCALE_M  # shader scales alpha by 10 cm
		var tone: Color = (
			skin_tone if best == Part.SKIN else (shirt if best == Part.SHIRT else BLACK)
		)
		tone = tone.srgb_to_linear()  # raw COLOR -> ALBEDO
		colors[vertex] = Color(tone.r, tone.g, tone.b, thickness)
	return colors


static func _bone_name(index: int, skin: Skin, skeleton: Skeleton3D) -> String:
	## Mesh bone indices go through the Skin binds when the GLB carries one.
	if skin != null and index < skin.get_bind_count():
		var bind_name: StringName = skin.get_bind_name(index)
		if bind_name != &"":
			return String(bind_name)
		return skeleton.get_bone_name(skin.get_bind_bone(index))
	return skeleton.get_bone_name(index) if index < skeleton.get_bone_count() else ""
