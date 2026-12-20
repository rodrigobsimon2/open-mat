class_name BeltHandover
extends Node3D
## The belt scene of a title bout, from the original (operator, 13/12/2026: "recrie a
## cerimônia do original no UFC BJJ"; 20/12/2026: "vamos recriar a cerimonia de
## entrega de cinturão do UFC no UFC bjj", and, on the first version, which played the
## scene with the belt held up in one hand: "vai sim pra cintura ou vai pro ombro",
## "ele tá parecendo um troféu"). It plays `DAT/pms/pb/3651_00.ypc.yz`, decoded by
## tools/export_belt_scene.py: the presenter (cast 12) brings the belt in both hands
## behind the champion (cast 1), lifts it, and reaches round his waist to close it
## while the champion opens his arms and looks down; then he applauds.
## The belt (`OBJ(1020)`) follows the original's track while the presenter carries it.
## His hands let go of it at about frame 170 to reach round the champion (the track
## leaves it at his hips and from frame 219 jumps about), and from there the belt is closed
## around the champion's waist in a shape of the original's worn belt (caf/belt.pac).
## Ours, not read: the original frames the scene from the chest up and leaves the two
## 1.2 m apart, so the waist is never on screen; here the presenter stands closer and
## the belt travels to the waist in WRAP_SEC while his hands go round.
## Example: BeltHandover.begin(arena, winner_rig, arena_referee)

const LIBRARY_PATH: String = "res://assets/belt_ceremony/belt_ceremony.res"
const SCENE: String = "3651"
const PRESENTER: String = "belt_presenter"
## The frame the belt leaves the presenter's hands, seen on the clip (calibration).
const HANDOFF_FRAME: float = 170.0
const WRAP_SEC: float = 0.6
## The bout waits this long before the prompt; the scene itself lasts 26 s.
const SHOWN_SEC: float = 12.0
## How much closer than the original the presenter and the belt he carries stand, in
## the scene's space: he is 1.2 m behind the champion on Z and his hands reach 0.55 m.
const PRESENTER_STEP: Vector3 = Vector3(0.0, 0.0, 0.6)
const WORN_SHAPE: String = "body00"
const WAIST_BONE: String = "Bip Pelvis"
## The plate from the pelvis: up and to the front (caf/belt.pac has 5.9 and 13.9 cm
## from a bone not identified; 5.9 cm up from ours left it on the shorts).
const WAIST_RISE_M: float = 0.13
const WAIST_FRONT_M: float = 0.139
const HIP_BONES: PackedStringArray = ["Bip L Thigh", "Bip R Thigh"]

var presenter: FighterRig
var winner: FighterRig
var belt: BeltStrap
var length_sec: float = 0.0
var _clock: float = 0.0
## Where the scene's space is for the presenter and the belt in his hands.
var _carried: Transform3D = Transform3D.IDENTITY
var _path: Array = []
var _turns: Array = []
var _held_shape: Dictionary = {}
var _worn_shape: Dictionary = {}


static func begin(arena: Node3D, champion: FighterRig, official: Referee) -> BeltHandover:
	var handover: BeltHandover = BeltHandover.new()
	handover.name = "BeltHandover"
	handover.process_physics_priority = 100  # after the rigs, so the belt sits on this frame's hips
	arena.add_child(handover)
	handover._start(champion, official)
	return handover


static func title_bout(ruleset: String) -> bool:
	return ruleset == "ufc_bjj_title"


static func clip(role: String) -> String:
	## Example: clip("WINNER") -> "PB3651_WINNER"
	return "PB%s_%s" % [SCENE, role]


func _start(champion: FighterRig, official: Referee) -> void:
	winner = champion
	_add_presenter()
	ExtraMotion.install(winner, LIBRARY_PATH)
	var scene: Transform3D = scene_place(winner, clip("WINNER"))
	_carried = scene * Transform3D(Basis.IDENTITY, PRESENTER_STEP)
	winner.global_transform = Transform3D(scene.basis, Vector3(scene.origin.x, winner.global_position.y, scene.origin.z))
	presenter.global_transform = Transform3D(_carried.basis, Vector3(_carried.origin.x, winner.global_position.y, _carried.origin.z))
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


func _add_belt() -> void:
	var held: Dictionary = scene_entry().get("belt", {})
	_path = rows_before(held.get("position", []), HANDOFF_FRAME)
	_turns = rows_before(held.get("rotation", []), HANDOFF_FRAME)
	for track: Dictionary in held.get("bones", []):
		var row: Array = track["rotation"][0]
		_held_shape[track["bone"]] = Quaternion(row[1], row[2], row[3], row[4]).normalized()
	_worn_shape = BeltStrap.turns_of(worn_shapes().get(WORN_SHAPE, {}))
	if _path.is_empty() or _worn_shape.is_empty():
		push_error("BeltHandover: scene %s has no belt path or '%s' is not a worn shape; run tools/export_belt_scene.py %s" % [SCENE, WORN_SHAPE, SCENE])
		return
	belt = BeltStrap.create(self)
	_place_belt()


static func manifest() -> Dictionary:
	var path: String = LIBRARY_PATH.get_basename() + ".json"
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(path))
	return parsed if parsed is Dictionary else {}


static func scene_entry() -> Dictionary:
	## The camera and the belt of the scene, from the exporter's JSON.
	for entry: Dictionary in manifest().get("scenes", []):
		if entry.get("scene", "") == SCENE:
			return entry
	push_error("BeltHandover: no scene %s in the belt ceremony; run tools/export_belt_scene.py %s" % [SCENE, SCENE])
	return {}


static func worn_shapes() -> Dictionary:
	## The shapes of the belt around a waist (caf/belt.pac), by name.
	return manifest().get("worn", {})


static func rows_before(rows: Array, last_frame: float) -> Array:
	## The keys up to a frame, without the ones the original throws under the floor.
	## Example: rows_before([[0, 1, 1, 0], [81, 1, -0.9, 0], [300, 1, 1, 0]], 219.0) -> [[0, 1, 1, 0]]
	var kept: Array = []
	for row: Array in rows:
		if float(row[0]) <= last_frame and (row.size() != 4 or float(row[2]) > 0.0):
			kept.append(row)
	return kept


static func row_at(rows: Array, frame: float) -> Array:
	## The two keys around a frame and how far it is between them: [before, after, share].
	var before: Array = rows[0]
	for row: Array in rows:
		if float(row[0]) > frame:
			var span: float = float(row[0]) - float(before[0])
			return [before, row, 0.0 if span <= 0.0 else (frame - float(before[0])) / span]
		before = row
	return [before, before, 0.0]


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
	## Hips on the floor, turned with the line between the two thighs: +Z is his left
	## and +X his back.
	var left: Vector3 = rig.get_bone_world_position(HIP_BONES[0])
	var right: Vector3 = rig.get_bone_world_position(HIP_BONES[1])
	var middle: Vector3 = (left + right) * 0.5
	return Transform3D(Basis(Vector3.UP, atan2(left.x - right.x, left.z - right.z)), Vector3(middle.x, 0.0, middle.z))


func _physics_process(delta: float) -> void:
	_clock += delta
	presenter.advance_pose(delta)
	_place_belt()


func _place_belt() -> void:
	if belt == null:
		return
	var frame: float = _clock * 60.0
	var share: float = smoothstep(0.0, 1.0, (frame - HANDOFF_FRAME) / (WRAP_SEC * 60.0))
	belt.global_transform = in_hands(frame).interpolate_with(on_waist(), share)
	belt.bend(BeltStrap.between(_held_shape, _worn_shape, share))


func in_hands(frame: float) -> Transform3D:
	## The plate where the original's belt track has it while the presenter carries it.
	var place: Array = row_at(_path, frame)
	var turn: Array = row_at(_turns, frame)
	var at: Vector3 = Vector3(place[0][1], place[0][2], place[0][3]).lerp(Vector3(place[1][1], place[1][2], place[1][3]), place[2])
	var facing: Quaternion = _turn(turn[0]).slerp(_turn(turn[1]), turn[2])
	return _carried * Transform3D(Basis(facing), at)


static func _turn(row: Array) -> Quaternion:
	return Quaternion(row[1], row[2], row[3], row[4]).normalized()


func on_waist() -> Transform3D:
	## The plate in front of the champion's waist: out of it to his front, the strap
	## from his left to his right.
	var hips: Basis = _stance(winner).basis
	var front: Vector3 = -hips.x
	var waist: Vector3 = winner.get_bone_world_position(WAIST_BONE) + Vector3.UP * WAIST_RISE_M
	return Transform3D(Basis(front, -hips.z, Vector3.DOWN), waist + front * WAIST_FRONT_M)


func worn() -> bool:
	## The belt is closed around the champion's waist.
	return _clock * 60.0 >= HANDOFF_FRAME + WRAP_SEC * 60.0


func over() -> bool:
	## The part of the scene the bout waits for has played; the rest goes on behind
	## the prompt and its last frame is held.
	return _clock >= minf(length_sec, SHOWN_SEC)
