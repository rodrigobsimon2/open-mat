class_name CeremonyFinale
extends Node3D
## The last part of the post-bout scene, and its light:
## - a soft front light rides with whichever ceremony camera is on, as a
##   broadcast camera light does (capture 29/11/2026: in the announcement the
##   faces were lit only from above and behind, almost black);
## - once the referee lowers the winner's arm the winner celebrates with the
##   arms-up clips and the other fighter walks off (0x82e41f80: JB15x for the
##   winner, JB100 for the other), after a finish as after a decision. Before,
##   after a finish both stood still for as long as the screen stayed up;
## - a one-shot clip that ends settles into the original wait (JB050), played
##   once and held: looped, it lowered and raised the guard over and over
##   (operator 29/11/2026: "os lutadores não ficam parados em idle").
## Example:
##   var finale: CeremonyFinale = CeremonyFinale.create(ceremony)
##   finale.light_from(announce_camera)
##   finale.cheer(winner, loser, rng)

const LIGHT_ENERGY: float = 1.6
const LIGHT_ANGLE_DEG: float = 38.0
const LIGHT_RANGE_M: float = 14.0
const LIGHT_COLOR: Color = Color("#fff1e0")
## Arms-up celebrations that stay in place (travel under 0.6 m): JB151 walked
## 1.1 m sideways and out of the announcement shot (capture 29/11/2026).
const CHEER_CLIPS: PackedStringArray = ["JB150_00_A", "JB051_00_A"]
const SETTLE_BLEND_SEC: float = 0.5

var light: SpotLight3D
var _camera: Camera3D
var _settling: Array[FighterRig] = []


static func create(parent: Node) -> CeremonyFinale:
	var finale: CeremonyFinale = CeremonyFinale.new()
	finale.name = "CeremonyFinale"
	parent.add_child(finale)
	return finale


func _ready() -> void:
	light = SpotLight3D.new()
	light.name = "CameraLight"
	light.light_color = LIGHT_COLOR
	light.light_energy = LIGHT_ENERGY
	light.spot_angle = LIGHT_ANGLE_DEG
	light.spot_range = LIGHT_RANGE_M
	light.spot_angle_attenuation = 1.2
	light.shadow_enabled = false  # one more shadowed light does not fit the GPU budget
	light.light_specular = 0.6
	light.visible = false
	add_child(light)


func light_from(camera: Camera3D) -> void:
	## Light the scene from `camera` until light_off().
	_camera = camera
	light.visible = camera != null


func light_off() -> void:
	_camera = null
	light.visible = false
	_settling.clear()


func cheer(winner: FighterRig, loser: FighterRig, rng: RandomNumberGenerator) -> String:
	## The winner celebrates; the other walks off. Returns the winner's clip.
	var clip: String = CHEER_CLIPS[rng.randi_range(0, CHEER_CLIPS.size() - 1)]
	BoutCeremony._react(winner, clip, false)
	BoutCeremony._react(loser, PostBoutClips.DECISION_LOSER_CLIP, false)
	_settling = [winner, loser]
	return clip


static func make_replay_banner(parent: Node) -> CanvasLayer:
	## Replay indicator on the same light face as the live clock.
	var layer: CanvasLayer = CanvasLayer.new()
	layer.name = "ReplayBanner"
	layer.layer = 5
	layer.visible = false
	parent.add_child(layer)
	var panel: ColorRect = ColorRect.new()
	panel.color = BroadcastStyle.CLOCK_PAPER
	panel.mouse_filter = Control.MOUSE_FILTER_IGNORE
	panel.anchor_left = 1.0
	panel.anchor_right = 1.0
	panel.offset_left = -230.0
	panel.offset_right = -40.0
	panel.offset_top = 40.0
	panel.offset_bottom = 88.0
	layer.add_child(panel)
	BroadcastStyle.mark(panel, BroadcastStyle.Mark.RESTART, Vector2(15, 12), BroadcastStyle.CLOCK_INK)
	var label: Label = BroadcastStyle.label("REPLAY", 24, BroadcastStyle.CLOCK_INK, true)
	label.position = Vector2(44, 0)
	label.size = Vector2(131, 48)
	panel.add_child(label)
	return layer


static func wait_clip(winner: bool) -> String:
	## The wait a fighter settles into once his clip is over (JB050_00 / _01).
	return PostBoutClips.WAIT_CLIPS[0 if winner else 1]


func _physics_process(_delta: float) -> void:
	if _camera != null and is_instance_valid(_camera):
		light.global_transform = _camera.global_transform
	for index: int in range(_settling.size() - 1, -1, -1):
		_settle_when_done(_settling[index], index == 0)


func _settle_when_done(rig: FighterRig, winner: bool) -> void:
	if not is_instance_valid(rig) or rig.anim_player == null:
		_settling.erase(rig)
		return
	var clip: String = rig.current_clip()
	if not rig.has_clip(clip):
		return
	if rig.current_position() < rig.anim_player.get_animation(clip).length - 0.05:
		return
	_settling.erase(rig)
	settle(rig, wait_clip(winner))


static func settle(rig: FighterRig, wait: String) -> void:
	## Switch to `wait` (played once, then held) where the body is: the clips carry their travel in
	## the Bip track, so the rig is moved and turned under the Bip first (else
	## the body slid back up to 0.6 m to the rig origin while blending).
	var visible_pose: Array[Transform3D] = rig.snapshot_world_pose()
	var before: Transform3D = _bip_world(rig)
	rig.crossfade_to(wait, false, 0.0)
	rig.anim_player.seek(0.0, true)
	rig.advance_pose(0.0)
	var after: Transform3D = _bip_world(rig)
	var use_x: bool = Vector2(before.basis.z.x, before.basis.z.z).length() < 0.3
	var turn: float = wrapf(_heading(before.basis, use_x) - _heading(after.basis, use_x), -PI, PI)
	var moved: Transform3D = rig.global_transform
	moved.origin -= after.origin
	moved = Transform3D(Basis(Vector3.UP, turn), Vector3.ZERO) * moved
	moved.origin += Vector3(before.origin.x, after.origin.y, before.origin.z)
	rig.global_transform = moved
	rig.blend_from_world(visible_pose, SETTLE_BLEND_SEC)


static func _bip_world(rig: FighterRig) -> Transform3D:
	var bone: int = rig.skeleton.find_bone("Bip")
	return rig.skeleton.global_transform * rig.skeleton.get_bone_global_pose(maxi(bone, 0))


static func _heading(basis: Basis, use_x: bool) -> float:
	## Yaw of one of the Bip axes on the floor (the same axis on both sides).
	var axis: Vector3 = basis.x if use_x else basis.z
	return atan2(axis.x, axis.z)
