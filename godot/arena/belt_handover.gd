class_name BeltHandover
extends Node3D
## The belt ceremony of a title bout (operator, 13/12/2026: "recrie a cerimônia
## do original no UFC BJJ"). In the original the belt is a scene actor
## (`OBJ(1020)`, `DAT/pms/pb/3650…3674`): a presenter (`cast(12)`) carries it in
## his right hand (`Bip R Hand`, scenes 3670/3671/3673/3674) and gives it to the
## winner, who ends up wearing it (analysis/motion_assets/belt_ceremony_probe).
## The scene animation itself is not decoded, so the timing here is inferred:
## the presenter walks in with the belt in his hand, waits a beat in front of the
## champion and puts it on his shoulder.
## Example: BeltHandover.begin(arena, winner_rig, loser_rig)

const PRESENTER: String = "belt_presenter"
const BELT_ASSET: String = "belts/ufc-bjj-champion"
## Fitted size of the belt model (m), hanging from where it is held.
const BELT_SIZE: Vector3 = Vector3(0.3, 0.8, 0.22)
const START_DISTANCE_M: float = 4.0
const STOP_DISTANCE_M: float = 1.0
const HANDOVER_PAUSE_SEC: float = 1.6
const SHOULDER_BONE: String = "Bip R Clavicle"
const HAND_BONE: String = "Bip R Hand"

enum Stage { WALK, PRESENT, WORN }

var stage: Stage = Stage.WALK
var presenter: FighterRig
var winner: FighterRig
var belt: Node3D
var _heading: Vector2 = Vector2.ZERO
var _spot: Vector3 = Vector3.ZERO
var _timer: float = 0.0
var _walk_speed: float = MixamoMotion.WALK_SPEED_M_S


static func begin(arena: Node3D, champion: FighterRig, other: FighterRig) -> BeltHandover:
	var handover: BeltHandover = BeltHandover.new()
	handover.name = "BeltHandover"
	arena.add_child(handover)
	handover._start(champion, other)
	return handover


static func title_bout(ruleset: String) -> bool:
	return ruleset == "ufc_bjj_title"


func _start(champion: FighterRig, other: FighterRig) -> void:
	winner = champion
	var at: Vector3 = champion.get_pelvis_world_position()
	var away: Vector3 = at - other.get_pelvis_world_position()
	away.y = 0.0
	var side: Vector3 = away.normalized().cross(Vector3.UP)
	_heading = Vector2(-side.x, -side.z).normalized()
	_spot = Vector3(at.x + side.x * STOP_DISTANCE_M, 0.0, at.z + side.z * STOP_DISTANCE_M)
	presenter = FighterRig.new()
	presenter.name = "BeltPresenter"
	add_child(presenter, true)
	presenter.setup(Color.BLACK)
	presenter.mode = FighterRig.Mode.WALK
	HumanAssembler.dress(presenter, HumanStaff.named(PRESENTER))
	MixamoMotion.install(presenter)
	_walk_speed = MixamoMotion.speed("MX_WALK")
	presenter.play_clip("MX_WALK", true, 0.0)
	var start: Vector3 = _spot + Vector3(side.x, 0.0, side.z) * (START_DISTANCE_M - STOP_DISTANCE_M)
	presenter.global_position = Vector3(start.x, champion.global_position.y, start.z)
	_face(presenter, _spot - start)
	belt = TripoVenueModel.place(self, BELT_ASSET, Transform3D(), BELT_SIZE)


func _physics_process(delta: float) -> void:
	presenter.advance_pose(delta)
	match stage:
		Stage.WALK:
			_walk(delta)
		Stage.PRESENT:
			_present(delta)
	_place_belt()


func _walk(delta: float) -> void:
	var to_spot: Vector3 = _spot - presenter.global_position
	to_spot.y = 0.0
	if to_spot.length() <= _walk_speed * delta:
		presenter.global_position += to_spot
		_face(presenter, Vector3(winner.global_position.x - _spot.x, 0.0, winner.global_position.z - _spot.z))
		presenter.crossfade_to("MX_IDLE", true, 0.3)
		stage = Stage.PRESENT
		return
	presenter.global_position += to_spot.normalized() * _walk_speed * delta


func _present(delta: float) -> void:
	_timer += delta
	if _timer >= HANDOVER_PAUSE_SEC:
		stage = Stage.WORN


func _place_belt() -> void:
	## Follows the carrier's bone upright, hanging below it.
	var carrier: FighterRig = presenter if stage != Stage.WORN else winner
	var bone: String = HAND_BONE if stage != Stage.WORN else SHOULDER_BONE
	var anchor: Vector3 = carrier.get_bone_world_position(bone)
	var forward: Vector3 = carrier.global_transform.basis.z
	belt.global_position = anchor + Vector3(0.0, -BELT_SIZE.y, 0.0) + (forward * 0.1 if stage == Stage.WORN else Vector3.ZERO)
	belt.global_rotation = Vector3(0.0, carrier.global_rotation.y, 0.0)


static func _face(rig: FighterRig, direction: Vector3) -> void:
	rig.global_rotation = Vector3(0.0, atan2(direction.x, direction.z), 0.0)


func worn() -> bool:
	return stage == Stage.WORN
