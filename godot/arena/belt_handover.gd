class_name BeltHandover
extends Node3D
## The belt of a title bout, in the original's title scenes (operator 20/12/2026: "vamos recriar a
## cerimonia de entrega de cinturão do UFC", "vai sim pra cintura"): who brings it (cast 12) comes up
## behind the champion with the belt in both hands and closes it round his waist, and the champion goes
## about the mat with it. The people and the camera are CutsceneStage's, as in any scene.
## Ours, not read: the original films the hand-over from the chest up and its belt goes astray from
## there on. Here it is between the two hands until they get to the waist (PostBoutScenes.BELTS), and
## on the waist for good after that, in a shape of the original's worn belt.
## Example: BeltHandover.begin(ceremony, winner_rig, 125).presenter

const SHAPES_PATH: String = "res://assets/belt_ceremony/belt_shapes.json"
const PRESENTER: String = "belt_presenter"
const WRAP_SEC: float = 0.6
const WAIST_BONE: String = "Bip Pelvis"
## The plate from the pelvis: up and to the front (caf/belt.pac has 5.9 and 13.9 cm
## from a bone not identified; 5.9 cm up from ours left it on the shorts).
const WAIST_RISE_M: float = 0.13
const WAIST_FRONT_M: float = 0.139
const HIP_BONES: PackedStringArray = ["Bip L Thigh", "Bip R Thigh"]
## The plate hangs this far under the palms that hold the strap (scene 365100, frame 50).
const HELD_DROP_M: float = 0.05

var presenter: FighterRig
var winner: FighterRig
var belt: BeltStrap
var _clock: float = 0.0
## When the hands get to the waist.
var _wraps_at: float = 0.0
var _held_shape: Dictionary = {}
var _worn_shape: Dictionary = {}


static func begin(parent: Node, champion: FighterRig, frame: int) -> BeltHandover:
	## `frame` is when the hands get to the waist in the scene that starts now.
	var handover: BeltHandover = BeltHandover.new()
	handover.name = "BeltHandover"
	handover.process_physics_priority = 101  # after CutsceneStage, so the belt sits on this frame's hips
	handover.winner = champion
	handover._wraps_at = frame / CutsceneShot.FPS
	parent.add_child(handover)
	handover._add_presenter()
	handover._add_belt()
	return handover


static func title_bout(ruleset: String) -> bool:
	return ruleset == "ufc_bjj_title"


func _add_presenter() -> void:
	presenter = FighterRig.new()
	presenter.name = "BeltPresenter"
	add_child(presenter, true)
	presenter.setup(Color.BLACK)
	presenter.mode = FighterRig.Mode.WALK
	HumanAssembler.dress(presenter, HumanStaff.named(PRESENTER))


func _add_belt() -> void:
	var read: Dictionary = shapes()
	_held_shape = BeltStrap.turns_of(read.get("held", {}))
	_worn_shape = BeltStrap.turns_of(read.get("worn", {}))
	if _held_shape.is_empty() or _worn_shape.is_empty():
		push_error("BeltHandover: %s has no held or worn shape; run tools/pms_scene belt" % SHAPES_PATH)
		return
	belt = BeltStrap.create(self)


static func shapes() -> Dictionary:
	## The belt across two hands ("held") and round a waist ("worn"), bone by bone.
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(SHAPES_PATH))
	return parsed if parsed is Dictionary else {}


func _physics_process(delta: float) -> void:
	_clock += delta
	if presenter != null:
		presenter.advance_pose(delta)
	_place_belt()


func _place_belt() -> void:
	if belt == null:
		return
	var share: float = smoothstep(0.0, 1.0, (_clock - _wraps_at) / WRAP_SEC)
	var held: Transform3D = in_hands() if share < 1.0 else Transform3D.IDENTITY
	belt.global_transform = held.interpolate_with(on_waist(), share)
	belt.bend(BeltStrap.between(_held_shape, _worn_shape, share))


func in_hands() -> Transform3D:
	## The plate between the presenter's palms: out of it to his front, the strap from hand to hand.
	var left: Vector3 = _palm("L")
	var right: Vector3 = _palm("R")
	var across: Vector3 = (right - left).normalized()
	var front: Vector3 = across.cross(Vector3.DOWN).normalized()
	var middle: Vector3 = (left + right) * 0.5 + Vector3.DOWN * HELD_DROP_M
	return Transform3D(Basis(front, across, front.cross(across)), middle)


func _palm(side: String) -> Vector3:
	var hand: int = presenter.skeleton.find_bone("Bip %s Hand" % side)
	var at: Transform3D = presenter.skeleton.global_transform * presenter.skeleton.get_bone_global_pose(hand)
	return at * Vector3(WristGrip.PALM_X_M, 0.0, 0.0)


func on_waist() -> Transform3D:
	## The plate in front of the champion's waist: out of it to his front, the strap
	## from his left to his right.
	var hips: Basis = _stance(winner)
	var front: Vector3 = -hips.x
	var waist: Vector3 = winner.get_bone_world_position(WAIST_BONE) + Vector3.UP * WAIST_RISE_M
	return Transform3D(Basis(front, -hips.z, Vector3.DOWN), waist + front * WAIST_FRONT_M)


static func _stance(rig: FighterRig) -> Basis:
	## Turned with the line between the two thighs: +Z is his left and +X his back.
	var left: Vector3 = rig.get_bone_world_position(HIP_BONES[0])
	var right: Vector3 = rig.get_bone_world_position(HIP_BONES[1])
	return Basis(Vector3.UP, atan2(left.x - right.x, left.z - right.z))


func worn() -> bool:
	## The belt is closed around the champion's waist.
	return _clock >= _wraps_at + WRAP_SEC


func finish() -> void:
	## The scene is over or was skipped: the belt stays on the champion and who brought it leaves.
	_clock = maxf(_clock, _wraps_at + WRAP_SEC)
	if presenter != null:
		presenter.queue_free()
		presenter = null
	_place_belt()
