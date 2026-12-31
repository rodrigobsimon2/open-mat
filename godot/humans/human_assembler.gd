class_name HumanAssembler
extends RefCounted
## Puts a HumanAppearance on a FighterRig: every mesh the rig wore is
## dropped, and the base human's parts (HumanPart) are mixed with the
## person's morphs and bound to the rig's skeleton. Skin hidden by a garment
## is left out.
## Example: HumanAssembler.dress(rig, HumanLooks.for_character("face_03", colors))

const PARTS_DIR: String = "res://assets/humans/parts/human_%s.res"
const BODY_NODE: String = "HumanBody"
const LYCRA_NODE: String = "HumanLycra"
## Skin a fighter always shows (slots of tools/blender/human_garments.py).
const FIGHTER_SKIN: PackedStringArray = ["head", "hands", "legs", "feet"]
## The skin a rash guard covers, drawn on a fighter without one.
const BARE_CHEST: PackedStringArray = ["collar", "torso", "upper", "sleeves", "wrists"]
## Hair and beard, each on the head bone (HumanStrands).
const STRANDS_GROUP: StringName = &"human_strands"
const LOOK_META: StringName = &"human_appearance"
const PART_META: StringName = &"human_part"
## CAF bones the fighter rig does not have, unweighted in every part.
const MISSING_BONES: Array[String] = ["D_Mouth"]
const FALLBACK_BONE: String = "Bip Head"
## Covers a person in any pose (standing, scrambles, ground) in rig space.
const BODY_AABB: AABB = AABB(Vector3(-1.6, -0.4, -1.6), Vector3(3.2, 2.8, 3.2))
## Mixed meshes kept for rigs that wear the same body (walk, bout, podium).
const CACHE_LIMIT: int = 48

static var _mixed: Dictionary[String, ArrayMesh] = {}
static var _parts: Dictionary[String, HumanPart] = {}


static func dress(rig: FighterRig, look: HumanAppearance) -> int:
	## Returns the number of meshes worn (0 when the rig has no skeleton).
	if rig == null or rig.skeleton == null:
		return 0
	undress(rig)
	rig.set_meta(LOOK_META, look)
	var weights: Dictionary = look.morph_weights()
	var worn: Array[MeshInstance3D] = _wear_head(rig, look, weights)
	worn.append_array(_grow_hair(rig, look, weights))
	worn.append_array(_wear_outfit(rig, look, weights) if HumanOutfits.exists(look.outfit) else _wear_uniform(rig, look, weights))
	return worn.filter(func(mesh: MeshInstance3D) -> bool: return mesh != null).size()


static func _wear_head(rig: FighterRig, look: HumanAppearance, weights: Dictionary) -> Array[MeshInstance3D]:
	var painted: bool = not look.eye_file.is_empty()  # a photo's face: the brows are in its skin
	var worn: Array[MeshInstance3D] = [
		_wear(rig, "HumanEyes", "eyes", [], weights, HumanMaterials.eyes(look), residual_of("eyes", look)),
		null if painted else _wear(rig, "HumanEyebrows", "eyebrows", [], weights, HumanMaterials.eyebrows(look)),
		_wear(rig, "HumanEyelashes", "eyelashes", [], weights, HumanMaterials.eyelashes(), residual_of("eyelashes", look)),
		_wear(rig, "HumanTeeth", "teeth", [], weights, HumanMaterials.teeth()),
	]
	for mesh: MeshInstance3D in worn:
		if mesh != null:  # eyes, lashes and teeth shade nothing one can see (operator 18/12/2026: "fincar em 60 fps")
			mesh.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
	return worn


static func _grow_hair(rig: FighterRig, look: HumanAppearance, weights: Dictionary) -> Array[MeshInstance3D]:
	## Hair and beard as strands on this person's own head.
	var worn: Array[MeshInstance3D] = []
	for id: String in look.strands():
		var groom: HumanStrands = HumanStrands.named(id)
		if groom == null:
			push_error("HumanAssembler: %s is missing; run tools/build_strands.gd" % (HumanStrands.PATH % id))
			continue
		var holder: BoneAttachment3D = groom.grown(rig.skeleton, head_points(look, weights), look.strand_color(id))
		holder.name = "Human_" + id
		holder.add_to_group(STRANDS_GROUP)
		var hair: MeshInstance3D = holder.get_child(0) as MeshInstance3D
		if rig.person.is_empty():  # staff, coaches, press: a head of strands in every shadow pass for a shadow nobody sees
			hair.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
		worn.append(hair)
	return worn


static func head_points(look: HumanAppearance, weights: Dictionary) -> PackedVector3Array:
	## Every vertex of the head this person wears, in the bind pose.
	var head: ArrayMesh = mixed_mesh("body", [FaceMesh.SLOT], weights, look.residual_file)
	return head.surface_get_arrays(0)[Mesh.ARRAY_VERTEX]


static func _shave(rig: FighterRig) -> void:
	for node: Node in rig.skeleton.get_children():
		if node.is_in_group(STRANDS_GROUP):
			rig.skeleton.remove_child(node)
			node.free()


static func _wear_uniform(rig: FighterRig, look: HumanAppearance, weights: Dictionary) -> Array[MeshInstance3D]:
	## Rash guard, shorts and the lycra under them.
	var short_sleeves: bool = HumanClothes.short_sleeves(look.clothes)
	# Leggings are the lycra under the shorts carried down to the ankle, in place of the skin.
	var tights: String = HumanClothes.leggings(look.clothes)
	var bare: PackedStringArray = FIGHTER_SKIN if tights == "" else PackedStringArray(["head", "hands", "feet"])
	var under: PackedStringArray = PackedStringArray(["shorts"]) if tights == "" else PackedStringArray(["shorts", "legs"])
	var lycra: Material = CompressionShorts.lycra(tights)
	var shown: PackedStringArray = bare + PackedStringArray(["sleeves", "wrists"]) if short_sleeves else bare
	if HumanClothes.shirtless(look.clothes):
		return [
			_wear(rig, BODY_NODE, "body", bare + BARE_CHEST, weights, HumanMaterials.skin(look), look.residual_file),
			_wear(rig, LYCRA_NODE, "body", under, weights, lycra),
			_wear(rig, "HumanShorts", "shorts", [], weights, HumanClothes.shorts(look.clothes)),
		]
	return [
		_wear(rig, BODY_NODE, "body", shown, weights, HumanMaterials.skin(look), look.residual_file),
		_wear(rig, LYCRA_NODE, "body", under, weights, lycra),
		_wear(rig, "HumanRashGuard", "rash_short" if short_sleeves else "rash_long", [], weights, HumanClothes.rash_guard(look.clothes)),
		_wear(rig, "HumanShorts", "shorts", [], weights, HumanClothes.shorts(look.clothes)),
	]


static func _wear_outfit(rig: FighterRig, look: HumanAppearance, weights: Dictionary) -> Array[MeshInstance3D]:
	var parts: PackedStringArray = HumanOutfits.parts(look.outfit)
	return [
		_wear(rig, BODY_NODE, "body", HumanOutfits.shown(look.outfit), weights, HumanMaterials.skin(look), look.residual_file),
		_wear(rig, "HumanOutfit", parts[0], [], weights, HumanOutfits.cloth(look.outfit)),
		_wear(rig, "HumanShoes", parts[1], [], weights, HumanOutfits.shoes(look.outfit)),
	]


static func undress(rig: FighterRig) -> void:
	_shave(rig)
	for node: Node in rig.get_node("ModelRoot").find_children("*", "MeshInstance3D", true, false):
		node.get_parent().remove_child(node)
		node.free()


static func look_of(rig: FighterRig) -> HumanAppearance:
	## The appearance the rig wears, null for a rig dressed another way.
	return rig.get_meta(LOOK_META) as HumanAppearance if rig != null and rig.has_meta(LOOK_META) else null


static func reshape(rig: FighterRig, muscle: float, weight: float) -> bool:
	## Changes only the body's build, on the meshes already worn. False when
	## the rig wears no human or already has that build.
	var look: HumanAppearance = look_of(rig)
	if look == null or (is_equal_approx(look.muscle, muscle) and is_equal_approx(look.weight, weight)):
		return false
	look.muscle = muscle
	look.weight = weight
	var weights: Dictionary = look.morph_weights()
	for node: Node in rig.skeleton.get_children():
		if node.has_meta(PART_META):
			var source: Array = node.get_meta(PART_META)
			(node as MeshInstance3D).mesh = mixed_mesh(source[0], source[1], weights, residual_of(source[0], look))
	# The hair follows the head's new shape.
	_shave(rig)
	_grow_hair(rig, look, weights)
	return true


static func residual_of(id: String, look: HumanAppearance) -> String:
	## A photo's face also places the eyeballs and the upper lashes; a scan, only the head.
	var around: bool = not look.eye_file.is_empty() and id in ["eyes", "eyelashes"]
	return look.residual_file if id == "body" or around else ""


static func part(id: String) -> HumanPart:
	## The base human's part, null when it was not built. Example: part("body")
	## Kept loaded: the parts are read from disk once.
	var path: String = PARTS_DIR % id
	if not _parts.has(id) and ResourceLoader.exists(path):
		_parts[id] = load(path) as HumanPart
	return _parts.get(id)


static func mixed_mesh(id: String, slots: PackedStringArray, weights: Dictionary, residual: String = "") -> ArrayMesh:
	## `residual` is the path of a face's correction (FaceResidual).
	var key: String = "%s|%s|%s|%s" % [id, slots, weights, residual]
	if _mixed.has(key):
		return _mixed[key]
	if _mixed.size() >= CACHE_LIMIT:
		_mixed.clear()
	var source: HumanPart = part(id)
	var bytes: PackedByteArray = []
	if not residual.is_empty():
		bytes = RosterFace.fitted(residual, source) if id == "body" else FileAccess.get_file_as_bytes(residual)
	var mesh: ArrayMesh = source.mixed(weights, slots, bytes)
	mesh.resource_name = "human_" + id
	_mixed[key] = mesh
	return mesh


static func _wear(
	rig: FighterRig, node_name: String, id: String, slots: PackedStringArray, weights: Dictionary, material: Material,
	residual: String = ""
) -> MeshInstance3D:
	var source: HumanPart = part(id)
	if source == null:
		push_error("HumanAssembler: %s is missing; run tools/build_human_parts.gd" % (PARTS_DIR % id))
		return null
	var instance: MeshInstance3D = MeshInstance3D.new()
	instance.name = node_name
	instance.mesh = mixed_mesh(id, slots, weights, residual)
	instance.skin = bound_skin(source.skin, rig.skeleton)
	instance.custom_aabb = BODY_AABB
	instance.material_override = material
	instance.set_meta(PART_META, [id, slots])
	rig.skeleton.add_child(instance)
	instance.skeleton = NodePath("..")
	return instance


static func carry_bounds(rig: FighterRig, to: Vector3) -> void:
	## Moves the box the camera culls the body by: a scene after the bout walks him metres away from
	## his node, and he vanished in the middle of the picture (29/12/2026, scene 307200).
	## Example: carry_bounds(rig, Vector3.ZERO)  # back around his node
	for child: Node in rig.skeleton.get_children():
		var part_of: MeshInstance3D = child as MeshInstance3D
		if part_of != null and part_of.custom_aabb.size == BODY_AABB.size:
			part_of.custom_aabb = AABB(BODY_AABB.position + to, BODY_AABB.size)


static func bound_skin(source: Skin, skeleton: Skeleton3D) -> Skin:
	## The part's binds on this skeleton's own rest; the CAF bones the rig
	## lacks move nothing and ride with the head.
	var skin: Skin = Skin.new()
	for bind: int in source.get_bind_count():
		var bone: int = skeleton.find_bone(String(source.get_bind_name(bind)))
		if bone < 0:
			if not String(source.get_bind_name(bind)) in MISSING_BONES:
				push_error("HumanAssembler: bind %d is bone '%s', which the rig lacks" % [bind, source.get_bind_name(bind)])
			bone = skeleton.find_bone(FALLBACK_BONE)
		skin.add_bind(bone, skeleton.get_bone_global_rest(bone).affine_inverse())
		skin.set_bind_name(bind, skeleton.get_bone_name(bone))
	return skin
