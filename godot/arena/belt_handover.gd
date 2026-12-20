class_name BeltHandover
extends Node3D
## The belt scene of a title bout, as the original plays it (operator, 13/12/2026:
## "recrie a cerimônia do original no UFC BJJ"; 20/12/2026: "vamos recriar a cerimonia
## de entrega de cinturão do UFC no UFC bjj"). It is one of the original's own winner
## scenes, `DAT/pms/pb/3670_00.ypc.yz`, decoded by tools/export_belt_scene.py: the
## referee (cast 2) lifts the champion's arm (cast 1) while the presenter (cast 12)
## walks up behind him with the belt in his right hand (`OBJ(1020)` under his
## `Bip R Hand`) and holds it up over the champion's shoulder. The scene ends there,
## and so does this one: in none of the 21 belt scenes does the belt change hands or
## shape (analysis/motion_assets/belt_ceremony_probe).
## The belt drawn is the UFC BJJ one from Tripo, a closed loop, put where the
## original's open strap has its plate.
## Example: BeltHandover.begin(arena, winner_rig, arena_referee)

const LIBRARY_PATH: String = "res://assets/belt_ceremony/belt_ceremony.res"
const SCENE: String = "3670"
const PRESENTER: String = "belt_presenter"
const BELT_ASSET: String = "belts/ufc-bjj-champion"
## The Tripo loop in the frame of the original belt's root: its plate faces +X there,
## the strap runs along Y and the plate's top points to -Z (measured on the posed
## `020.ymx`); 0.8 brings the plate to the original's 28 cm.
const BELT_SCALE: float = 0.8
const BELT_PLATE_M: Vector3 = Vector3(0.19, 0.173, 0.0)
const HIP_BONES: PackedStringArray = ["Bip L Thigh", "Bip R Thigh"]

var presenter: FighterRig
var winner: FighterRig
var belt: Node3D
var length_sec: float = 0.0
var _clock: float = 0.0
var _hand: int = -1
var _held: Transform3D = Transform3D.IDENTITY


static func begin(arena: Node3D, champion: FighterRig, official: Referee) -> BeltHandover:
	var handover: BeltHandover = BeltHandover.new()
	handover.name = "BeltHandover"
	arena.add_child(handover)
	handover._start(champion, official)
	return handover


static func title_bout(ruleset: String) -> bool:
	return ruleset == "ufc_bjj_title"


static func clip(role: String) -> String:
	## Example: clip("WINNER") -> "PB3670_WINNER"
	return "PB%s_%s" % [SCENE, role]


func _start(champion: FighterRig, official: Referee) -> void:
	winner = champion
	_add_presenter()
	ExtraMotion.install(winner, LIBRARY_PATH)
	var scene: Transform3D = scene_place(winner, clip("WINNER"))
	for rig: FighterRig in [winner, presenter]:
		rig.global_transform = Transform3D(scene.basis, Vector3(scene.origin.x, rig.global_position.y, scene.origin.z))
	winner.play_clip(clip("WINNER"), false, 0.0)
	presenter.play_clip(clip("PRESENTER"), false, 0.0)
	if official != null:
		ExtraMotion.install(official.rig, LIBRARY_PATH)
		official.play_scene(clip("REFEREE"), scene)
	length_sec = winner.anim_player.get_animation(clip("WINNER")).length
	_add_belt()


func _add_presenter() -> void:
	presenter = FighterRig.new()
	presenter.name = "BeltPresenter"
	add_child(presenter, true)
	presenter.setup(Color.BLACK)
	presenter.mode = FighterRig.Mode.WALK
	HumanAssembler.dress(presenter, HumanStaff.named(PRESENTER))
	ExtraMotion.install(presenter, LIBRARY_PATH)
	presenter.global_position.y = winner.global_position.y


func _add_belt() -> void:
	var entry: Dictionary = scene_entry()
	var held: Dictionary = entry.get("belt", {})
	_hand = presenter.skeleton.find_bone(str(held.get("bone", "")))
	if _hand < 0 or held.get("holder", "") != "PRESENTER":
		push_error("BeltHandover: scene %s has the belt on '%s'; expected a bone of the presenter" % [SCENE, held.get("bone", "")])
		return
	var at: Array = held["position"][0]
	var turn: Array = held["rotation"][0]
	_held = Transform3D(Basis(Quaternion(turn[1], turn[2], turn[3], turn[4]).normalized()), Vector3(at[1], at[2], at[3])) * loop_fit()
	belt = TripoVenueModel.scene_of(BELT_ASSET).instantiate() as Node3D
	add_child(belt)
	_place_belt()


static func scene_entry() -> Dictionary:
	## The camera and the belt of the scene, from the exporter's JSON.
	var path: String = LIBRARY_PATH.get_basename() + ".json"
	var manifest: Variant = JSON.parse_string(FileAccess.get_file_as_string(path))
	if manifest is Dictionary:
		for entry: Dictionary in (manifest as Dictionary).get("scenes", []):
			if entry.get("scene", "") == SCENE:
				return entry
	push_error("BeltHandover: %s has no scene %s; run tools/export_belt_scene.py %s" % [path, SCENE, SCENE])
	return {}


static func loop_fit() -> Transform3D:
	## The Tripo loop (plate to +X, up +Y, strap along Z) in the original root's frame.
	var basis: Basis = Basis(Vector3(1.0, 0.0, 0.0), Vector3(0.0, 0.0, -1.0), Vector3(0.0, 1.0, 0.0)) * BELT_SCALE
	return Transform3D(basis, -(basis * BELT_PLATE_M))


static func scene_place(rig: FighterRig, opening: String) -> Transform3D:
	## Where the scene's origin goes so its first frame has the rig's hips where they
	## are now, turned as they are now. The rig is left in that first frame.
	var here: Transform3D = _stance(rig)
	var kept: Transform3D = rig.global_transform
	rig.global_transform = Transform3D.IDENTITY
	rig.pose_clip_at(opening, false, 0.0)
	var there: Transform3D = _stance(rig)
	rig.global_transform = kept
	return here * there.affine_inverse()


static func _stance(rig: FighterRig) -> Transform3D:
	## Hips on the floor, turned with the line between the two thighs.
	var left: Vector3 = rig.get_bone_world_position(HIP_BONES[0])
	var right: Vector3 = rig.get_bone_world_position(HIP_BONES[1])
	var middle: Vector3 = (left + right) * 0.5
	return Transform3D(Basis(Vector3.UP, atan2(left.x - right.x, left.z - right.z)), Vector3(middle.x, 0.0, middle.z))


func _physics_process(delta: float) -> void:
	_clock += delta
	presenter.advance_pose(delta)
	_place_belt()


func _place_belt() -> void:
	if belt != null:
		belt.global_transform = presenter.skeleton.global_transform * presenter.skeleton.get_bone_global_pose(_hand) * _held


func over() -> bool:
	## The scene played to its last frame, which is held.
	return _clock >= length_sec
