class_name FighterRig
extends Node3D
## Loads fighter_001.glb, keeps the primary YCX bone spheres as bone-space data,
## and exposes AnimationPlayer playback for paired A/B grappling clips.

const FIGHTER_GLB_PATH: String = "res://assets/fighters/001/fighter_001.glb"
const COLLIDERS_JSON_PATH: String = "res://assets/fighters/001/colliders.json"
const EYE_DIFFUSE_PATH: String = "res://assets/fighters/001/eyes/eye_diffuse.dds"
const EYELASH_DIFFUSE_PATH: String = "res://assets/fighters/001/eyes/eyelash_diffuse.dds"
const TEXTURE_DIR: String = "res://assets/fighters/001/textures/"
const SKIN_DIFFUSE_PATH: String = TEXTURE_DIR + "skin_diffuse.png"
const SKIN_ROUGHNESS_PATH: String = TEXTURE_DIR + "skin_roughness.png"
const SKIN_NORMAL_PATH: String = TEXTURE_DIR + "skin_normal.png"
const TRUNKS_NORMAL_PATH: String = TEXTURE_DIR + "trunks_normal.png"
## The original normals carry strong pore/hair detail that the game's skin shader
## attenuates; values picked from a side-by-side render (28/11/2026).
const SKIN_NORMAL_SCALE: float = 0.25
const SKIN_SCATTER_STRENGTH: float = 0.25
const SKIN_RIM: float = 0.2
const SKIN_ROUGHNESS_SCALE: float = 0.8
const TRUNKS_NORMAL_SCALE: float = 0.1
## The exporter labelled 001_t.ymx "teeth", but its single yVFighterEasy mesh is
## the eyelash card: same height as the eyeballs (y -169..-167 cm), full 0..1 UVs.
## Drawn opaque white it formed crescents on both lids (render scan 24/11/2026).
const EYELASH_MESH_TAG: String = "teeth_yVFighterEasy"
var anim_player: AnimationPlayer = null
var skeleton: Skeleton3D = null
var _contact_offsets: PackedVector3Array = PackedVector3Array()
var _contact_radii: PackedFloat32Array = PackedFloat32Array()
var _contact_bone_ids: PackedInt32Array = PackedInt32Array()
var _suppress_finished: bool = false
const POSE_BLEND: Script = preload("res://arena/fighter_pose_blend.gd")
var pose_blend: FighterPoseBlend = POSE_BLEND.new()
var foot_lock: FootLock = null  # standing footwork only; see FootLock.active()
var walk_layer: DirectionalWalk = null  # original walk cycles over the standing idle
var twist_bones: TwistBones = null  # spreads limb roll over the unkeyed twist bones
var live_mirror: LiveMirror = null  # mirrors the sampled pose of "mirror/" aliases
var _mirror_checked: StringName = &""
var _mirror_live: bool = false
var hand_poses: HandPoses = null  # original finger poses named by clip event 52
var _advancing_pose: bool = false
var _completed_clip: String = ""
var animation_cycle: AnimationCycle = AnimationCycle.new()
var helper_bones: PackedInt32Array = PackedInt32Array()  # never keyed by any clip

## Who moves this person (plan of 09/12/2026: one rig per person and scene).
## GRAPPLE: the arena poses, grounds and simulates him on the mat.
## WALK: VenueStroll walks him through the venue; the arena leaves him alone.
enum Mode { GRAPPLE, WALK }
## The HumanLooks person the rig was set up as; empty for the staff, dressed from outside.
var person: String = ""
var bout_look: Dictionary = {}
var mode: Mode = Mode.GRAPPLE

signal clip_finished(clip_name: String)

## The rigged fighter scene, read once for every rig.
static var _packed: PackedScene = null
var _bout_skin: StandardMaterial3D
const SWEAT_ROUGHNESS: float = 0.50


func reset_sweat() -> void:
	var body := skeleton.get_node_or_null(HumanAssembler.BODY_NODE) as MeshInstance3D
	_bout_skin = body.material_override as StandardMaterial3D if body != null else null
	if _bout_skin != null:
		_bout_skin.roughness = HumanMaterials.SKIN_ROUGHNESS


func update_sweat(pool: StaminaPool) -> void:
	# Only accumulated exertion in this bout counts. A break can restore
	# stamina, but the skin stays damp until the next bout.
	if _bout_skin == null:
		return
	var effort: float = clampf(pool.lost_ceiling / (0.30 * pool.base_max), 0.0, 1.0)
	var target: float = lerpf(HumanMaterials.SKIN_ROUGHNESS, SWEAT_ROUGHNESS, effort)
	if target < _bout_skin.roughness:
		_bout_skin.roughness = move_toward(_bout_skin.roughness, target, 0.002)


func setup(tint: Color, character: String = "", appearance: Dictionary = {}) -> void:
	## Instantiate the rigged fighter GLB and attach YCX bone spheres. With a
	## `character`, that person of HumanLooks (base human, operator 09/12/2026)
	## replaces the roster mesh on the same animated skeleton; the tint colours
	## rash guard and trunks.
	person = character
	bout_look = appearance
	if _packed == null:
		_packed = load(FIGHTER_GLB_PATH) as PackedScene
	var packed: PackedScene = _packed
	if packed == null:
		push_warning("FighterRig: could not load %s" % FIGHTER_GLB_PATH)
		return
	var root: Node3D = packed.instantiate() as Node3D
	root.name = "ModelRoot"
	add_child(root)
	anim_player = _find_node_of_type(root, "AnimationPlayer") as AnimationPlayer
	skeleton = _find_node_of_type(root, "Skeleton3D") as Skeleton3D
	if anim_player != null:
		anim_player.callback_mode_process = AnimationMixer.ANIMATION_CALLBACK_MODE_PROCESS_MANUAL
		anim_player.animation_finished.connect(finish_clip)
	_apply_debug_tint(root, tint)
	if character != "" and skeleton != null:
		var colors: Dictionary = {"rashguard": tint, "trunks": tint.darkened(0.45)}
		colors.merge(appearance, true)
		HumanAssembler.dress(self, HumanLooks.for_character(character, colors))
	if skeleton != null:
		_attach_ycx_spheres(skeleton)
		helper_bones = _unkeyed_bones("AA000_00_A")
		twist_bones = TwistBones.new(skeleton)
		hand_poses = HandPoses.new(self)
		pose_blend.bones = keyed_bones()
		live_mirror = LiveMirror.new(skeleton, pose_blend.bones)


func finish_clip(anim_name: StringName) -> void:
	## The clip got to its end (AnimationCycle, which keeps the player from finishing by itself).
	if _suppress_finished:
		return
	if _advancing_pose:
		_completed_clip = String(anim_name)
		return
	clip_finished.emit(String(anim_name))


func snapshot_world_pose() -> Array[Transform3D]:
	## Capture the visible pose before changing canonical clip coordinates.
	## Twist bones and the mirror's sentinel are taken off first: the blend
	## works on the clips' own pose.
	if live_mirror != null:
		live_mirror.suspend()
	if twist_bones != null:
		twist_bones.restore()
	var poses: Array[Transform3D] = POSE_BLEND.snapshot(skeleton)
	if twist_bones != null:
		twist_bones.apply()
	if live_mirror != null:
		live_mirror.resume()
	return poses


func blend_from_world(poses: Array[Transform3D], seconds: float) -> void:
	## Restore the old world pose at blend start; e.g. after north-south rebasing.
	pose_blend.start(poses, seconds)
	pose_blend.apply(skeleton, 0.0)


func advance_pose(delta: float) -> void:
	## Sample animation, blend the visible pose, then deliver any completion.
	_advancing_pose = true
	if twist_bones != null:
		twist_bones.restore()
	var mirrored: bool = plays_live_mirror()
	if mirrored:
		live_mirror.mark()
	# Only the ~143 never-keyed helper bones (fat, twist, fingers, face) return to
	# rest each frame, so an interrupted blend/mirror cannot leave them displaced.
	# Keyed bones keep their pose: a finished one-shot is not re-applied by the
	# player, and resetting them showed rest-pose frames (operator, 24/11/2026).
	for bone: int in helper_bones:
		skeleton.reset_bone_pose(bone)
	animation_cycle.advance(self, delta)
	if mirrored and live_mirror.was_sampled():
		live_mirror.apply()
	pose_blend.apply(skeleton, delta)
	if walk_layer != null:
		walk_layer.apply(delta)
	if foot_lock != null:
		# The walk cycles place the feet themselves; the planted-foot IK is for
		# standing still (a zero step makes it start clean afterwards).
		foot_lock.apply(0.0 if walk_layer != null and walk_layer.moving() else delta)
	if twist_bones != null:
		twist_bones.apply()
	if hand_poses != null:
		hand_poses.apply(delta)
	_advancing_pose = false
	if _completed_clip != "":
		var finished: String = _completed_clip
		_completed_clip = ""
		clip_finished.emit(finished)


func keyed_bones() -> PackedInt32Array:
	## Bones some clip animates, parents before children (complement of helper_bones).
	var helpers: Dictionary = {}
	for bone: int in helper_bones:
		helpers[bone] = true
	var keyed: PackedInt32Array = PackedInt32Array()
	for bone: int in range(skeleton.get_bone_count()):
		if not helpers.has(bone):
			keyed.append(bone)
	return keyed


func _unkeyed_bones(reference_clip: String) -> PackedInt32Array:
	## Bones without a track in the reference clip (all clips key the same 24 bones).
	var keyed: Dictionary = {}
	var animation: Animation = anim_player.get_animation(reference_clip) if has_clip(reference_clip) else null
	if animation != null:
		for track: int in range(animation.get_track_count()):
			var path: NodePath = animation.track_get_path(track)
			if path.get_subname_count():
				keyed[String(path.get_subname(0))] = true
	var bones: PackedInt32Array = PackedInt32Array()
	for bone: int in range(skeleton.get_bone_count()):
		if not keyed.has(skeleton.get_bone_name(bone)):
			bones.append(bone)
	return bones


func list_clip_names() -> PackedStringArray:
	if anim_player == null:
		return PackedStringArray()
	return anim_player.get_animation_list()


func has_clip(clip_name: String) -> bool:
	return anim_player != null and anim_player.has_animation(clip_name)


func play_clip(clip_name: String, looped: bool = true, blend_sec: float = 0.22) -> bool:
	if not has_clip(clip_name):
		return false
	var over: bool = not animation_cycle.running(anim_player)
	animation_cycle.configure(anim_player, clip_name, looped)
	if anim_player.current_animation == clip_name and not over:
		return true
	anim_player.play(clip_name, blend_sec)
	return true


func plays_live_mirror() -> bool:
	## True while the assigned clip is a "mirror/<clip>" alias of the canonical
	## clip (MirrorBaker.alias): the sampled pose is then mirrored each frame.
	if live_mirror == null or anim_player == null:
		return false
	var clip: StringName = anim_player.assigned_animation
	if clip != _mirror_checked:
		_mirror_checked = clip
		_mirror_live = MirrorBaker.is_alias(self, String(clip))
	return _mirror_live


func current_clip() -> String:
	return String(anim_player.assigned_animation) if anim_player != null else ""


func current_position() -> float:
	if anim_player == null or anim_player.assigned_animation == &"":
		return 0.0
	return anim_player.current_animation_position


func pose_clip_at(clip_name: String, looped: bool, time_sec: float) -> void:
	## Snap the skeleton to clip_name at time_sec without blending (used to measure).
	if not has_clip(clip_name):
		return
	pose_blend.duration = 0.0
	skeleton.reset_bone_poses()
	_suppress_finished = true
	animation_cycle.configure(anim_player, clip_name, looped)
	anim_player.play(clip_name, 0.0)
	var last: float = anim_player.get_animation(clip_name).length - AnimationCycle.REST_SECONDS
	anim_player.seek(minf(time_sec, last), true)
	_suppress_finished = false
	if plays_live_mirror():
		live_mirror.apply()


func restart_blended(clip_name: String, looped: bool, blend_sec: float) -> void:
	## Play clip_name from frame 0 even if it just finished, blending in world space
	## from the visible pose; e.g. chaining the same footwork step twice.
	if not has_clip(clip_name):
		return
	var visible: Array[Transform3D] = snapshot_world_pose()
	animation_cycle.configure(anim_player, clip_name, looped)
	anim_player.play(clip_name, 0.0)
	anim_player.seek(0.0, true)
	blend_from_world(visible, blend_sec)


func crossfade_to(clip_name: String, looped: bool, blend_sec: float, backwards: bool = false) -> void:
	## Start clip_name blending from whatever pose is currently applied.
	if not has_clip(clip_name):
		return
	animation_cycle.configure(anim_player, clip_name, looped)
	anim_player.play(clip_name, blend_sec, -1.0 if backwards else 1.0, backwards)


func get_bip_world_position() -> Vector3:
	return get_bone_world_position("Bip")


func get_pelvis_world_position() -> Vector3:
	return get_bone_world_position("Bip Pelvis")


func get_head_world_position() -> Vector3:
	return get_bone_world_position("Bip Head")


func get_bone_world_position(bone_name: String) -> Vector3:
	if skeleton == null:
		return global_position
	var idx: int = skeleton.find_bone(bone_name)
	if idx == -1:
		return global_position
	return skeleton.to_global(skeleton.get_bone_global_pose(idx).origin)


func get_min_contact_world_y() -> float:
	if skeleton == null or _contact_bone_ids.is_empty():
		return global_position.y
	var min_y: float = INF
	for index: int in range(_contact_bone_ids.size()):
		var bone_pose: Transform3D = skeleton.get_bone_global_pose(_contact_bone_ids[index])
		var center: Vector3 = skeleton.to_global(bone_pose * _contact_offsets[index])
		min_y = minf(min_y, center.y - _contact_radii[index])
	return min_y


func get_contact_world_spheres() -> Array[Vector4]:
	## Current YCX contact volumes, shared by floor and cage constraints.
	var spheres: Array[Vector4] = []
	for index: int in range(_contact_bone_ids.size()):
		var pose: Transform3D = skeleton.get_bone_global_pose(_contact_bone_ids[index])
		var center: Vector3 = skeleton.to_global(pose * _contact_offsets[index])
		spheres.append(Vector4(center.x, center.y, center.z, _contact_radii[index]))
	return spheres


func _attach_ycx_spheres(skel: Skeleton3D) -> void:
	if not FileAccess.file_exists(COLLIDERS_JSON_PATH):
		return
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(COLLIDERS_JSON_PATH))
	if not (parsed is Dictionary):
		return
	# Contact spheres are evaluated from the bone poses (get_contact_world_spheres);
	# no BoneAttachment3D/Area3D nodes: they pushed every pose change into the
	# physics server for 16 sensors per rig that nothing queried (27/11/2026).
	for item: Dictionary in parsed.get("primary_16", []):
		var bname: String = str(item.get("bone_name", ""))
		if bname == "" or skel.find_bone(bname) == -1:
			continue
		var pos: Array = item["position_m"]
		_contact_bone_ids.append(skel.find_bone(bname))
		_contact_offsets.append(Vector3(float(pos[0]), float(pos[1]), float(pos[2])))
		_contact_radii.append(maxf(float(item["size_m"][0]), 0.02))


func _apply_debug_tint(node: Node, shorts_color: Color) -> void:
	if node is MeshInstance3D:
		var mesh: MeshInstance3D = node as MeshInstance3D
		var mesh_name: String = mesh.mesh.resource_name if mesh.mesh != null else ""
		mesh.material_override = _material_for(mesh_name, shorts_color)
	for child: Node in node.get_children():
		_apply_debug_tint(child, shorts_color)


func _material_for(mesh_name: String, shorts_color: Color) -> StandardMaterial3D:
	if "yVFighterEye" in mesh_name:
		return _make_eye_material()
	if EYELASH_MESH_TAG in mesh_name:
		return _make_eyelash_material()
	return _make_fighter_material(mesh_name, shorts_color)


func _make_eyelash_material() -> StandardMaterial3D:
	## Original 001_eyelash.dds: dark strands in alpha, transparent elsewhere.
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_texture = HumanMaterials.kept(EYELASH_DIFFUSE_PATH)
	material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	material.cull_mode = BaseMaterial3D.CULL_DISABLED
	material.specular_mode = BaseMaterial3D.SPECULAR_DISABLED
	material.roughness = 1.0
	return material


func _make_fighter_material(mesh_name: String, shorts_color: Color) -> StandardMaterial3D:
	## Original 001 textures (tools/export_fighter_textures.py): skin diffuse atlas,
	## roughness baked from its specular alpha, DXT5nm normals rebuilt to OpenGL.
	## Trunks keep the corner colour over the original fabric normal map (the
	## printed 001 trunks carry a real fighter's branding).
	var material: StandardMaterial3D = StandardMaterial3D.new()
	if "shorts_" in mesh_name:
		material.albedo_color = shorts_color
		material.roughness = 0.8
		_set_normal_map(material, TRUNKS_NORMAL_PATH, TRUNKS_NORMAL_SCALE)
	elif "yVMouthpiece" in mesh_name:
		material.albedo_color = Color(0.92, 0.90, 0.88)
		material.roughness = 0.35
	elif ResourceLoader.exists(SKIN_DIFFUSE_PATH):
		material.albedo_texture = HumanMaterials.kept(SKIN_DIFFUSE_PATH)
		material.roughness = 1.0
		material.roughness_texture = HumanMaterials.kept(SKIN_ROUGHNESS_PATH)
		material.roughness_texture_channel = BaseMaterial3D.TEXTURE_CHANNEL_RED
		_set_normal_map(material, SKIN_NORMAL_PATH, SKIN_NORMAL_SCALE)
		add_skin_response(material, SKIN_ROUGHNESS_SCALE)
	else:
		material.albedo_color = Color(0.82, 0.64, 0.52)
		material.roughness = 0.65
	return material


static func add_skin_response(material: StandardMaterial3D, roughness: float) -> void:
	## Stand-in for the original yVFighterSkin sheen (T_Sweat,
	## g_cookTorranceParam) and its subsurface scattering (g_f4SSS1..6).
	## Prototype strengths: the original constants are not decoded
	## (AGENTS.md). Example: add_skin_response(material, 0.6)
	# Scattering was off for the Iris Xe (43 fps, 29/11/2026); the target is
	# now the M4 (06/12/2026), so the skin gets it back.
	FullQualityLook.apply_skin(material, SKIN_SCATTER_STRENGTH)
	material.rim_enabled = true
	material.rim = SKIN_RIM
	material.rim_tint = 0.6
	material.roughness = roughness


static func _set_normal_map(material: StandardMaterial3D, path: String, strength: float) -> void:
	if not ResourceLoader.exists(path):
		return
	material.normal_enabled = true
	material.normal_texture = HumanMaterials.kept(path)
	material.normal_scale = strength


func _make_eye_material() -> StandardMaterial3D:
	## Original MCT2 diffuse decoded by tools/export_fighter_eye_assets.py.
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_texture = HumanMaterials.kept(EYE_DIFFUSE_PATH)
	# Generic PBR highlights are white even over a black diffuse pupil. At the
	# gameplay camera scale they can obscure the recovered iris; use diffuse only.
	material.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	material.specular_mode = BaseMaterial3D.SPECULAR_DISABLED
	material.roughness = 0.65
	return material


func _find_node_of_type(root: Node, type_name: String) -> Node:
	if root.get_class() == type_name:
		return root
	for child: Node in root.get_children():
		var found: Node = _find_node_of_type(child, type_name)
		if found != null:
			return found
	return null
