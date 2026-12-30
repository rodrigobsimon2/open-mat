class_name CutsceneStage
extends Node3D
## Plays the original's cutscenes on the people of the bout: each one's clip carries him where the
## scene has him, and the scene's own camera films it, cuts included.
## Ours, not read: the shot grows with the height of who it is about, so his head stays where the
## original frames it, and the referee's hand is seated on the wrist it holds there (WristGrip), which
## a taller or a shorter fighter has somewhere else. The arm raise can also be filmed from afar, with who
## lost still in the line (film_from_afar, FarRaiseView).
## Example:
##   var stage := CutsceneStage.create(ceremony)
##   stage.play(CutsceneShot.of(360000), {1: winner_rig, 2: referee_rig}, 1)

const LOSER: int = 0
const WINNER: int = 1
const REFEREE: int = 2
## The last frames are not played: a clip that ended lets go of the fingers.
const TAIL_SEC: float = 0.05
## The original's floor is flat out to where its cameras stand; the ramps of the bowl rise there.
const OVER_RAMP_M: float = 0.35

var camera: Camera3D
var shot: CutsceneShot
var people: Dictionary = {}
var _clock: float = 0.0
var _length: float = 0.0
var _scale: float = 1.0
## The spot the shot grows from: where the one it is about stands.
var _spot: Vector3 = Vector3.ZERO
## Each hold of the shot: [WristGrip, how much of a hold it is at each frame].
var _grips: Array[Array] = []
## When the original takes the referee off the stage.
var _referee_leaves: float = INF
var _from_afar: bool = false
## The middle of the winner and the referee, which the far view follows.
var _middle: Vector3 = Vector3.ZERO
## Where the referee was let go.
var _referee_at: Vector3 = Vector3.ZERO


static func create(parent: Node) -> CutsceneStage:
	var stage: CutsceneStage = CutsceneStage.new()
	stage.name = "CutsceneStage"
	stage.process_physics_priority = 100  # after the rigs were posed
	parent.add_child(stage)
	stage.set_physics_process(false)
	return stage


func _ready() -> void:
	camera = Camera3D.new()
	camera.name = "CutsceneCamera"
	add_child(camera)
	BroadcastFocus.soften_behind(camera)


func play(next: CutsceneShot, rigs: Dictionary, about: int, longest_sec: float = INF) -> void:
	## Everyone to his place in the first frame, and the picture on the shot's camera. `about` is
	## the cast the shot is about; `longest_sec` cuts a shot that goes on for too long.
	shot = next
	people = rigs
	_clock = 0.0
	_length = minf(shot.seconds() - TAIL_SEC, longest_sec)
	_scale = height_of(rigs[about])
	_spot = _start_of(shot, about)
	_from_afar = false
	for cast: int in rigs:
		_put(rigs[cast], shot, cast, _start_of(shot, cast))
	_grips = _holds()
	_referee_leaves = RefereeRest.leaves_at(shot, REFEREE) if rigs.has(REFEREE) else INF
	_keep_in_sight()
	_film()
	_grab()
	camera.current = true
	set_physics_process(true)


func film_from_afar(loser: FighterRig, line: CutsceneShot) -> void:
	## Right after play(), for an arm raise: the picture steps back, and the one who lost waits on the
	## referee's other side, as he does in `line`, a scene of the announcement.
	var beside: Vector3 = _start_of(line, LOSER) - _start_of(line, REFEREE)
	_put(loser, line, LOSER, _start_of(shot, REFEREE) + beside)
	people = people.merged({LOSER: loser})
	_from_afar = true
	_middle = FarRaiseView.followed(Vector3.ZERO, _hips_of(WINNER), _hips_of(REFEREE), INF)
	_keep_in_sight()
	_film()


func stop() -> void:
	set_physics_process(false)
	for cast: int in people:
		HumanAssembler.carry_bounds(people[cast], Vector3.ZERO)
	people = {}
	_grips = []
	shot = null


func done_with_referee() -> bool:
	## His part of the shot ended and the shot goes on: let_go_of_referee, and RefereeRest.
	return people.has(REFEREE) and _clock >= _referee_leaves


func let_go_of_referee() -> void:
	_referee_at = _hips_of(REFEREE)
	people.erase(REFEREE)
	_grips = []


func over() -> bool:
	return shot == null or _clock >= _length


static func height_of(rig: FighterRig) -> float:
	## Against the original's body, 1.0. Example: a fighter of 1.90 m -> 1.05
	var model: Node3D = rig.get_node_or_null("ModelRoot") as Node3D
	return model.scale.y if model != null else 1.0


static func _start_of(from: CutsceneShot, cast: int) -> Vector3:
	## Where someone stands when a shot opens, on the floor.
	var clip: Animation = from.clips.get_animation(from.clip(cast))
	var track: int = clip.find_track(NodePath("Skeleton3D:Bip"), Animation.TYPE_POSITION_3D)
	var hips: Vector3 = clip.track_get_key_value(track, 0)
	return Vector3(hips.x, 0.0, hips.z)


func _put(rig: FighterRig, from: CutsceneShot, cast: int, spot: Vector3) -> void:
	## Into the first frame of a clip, with his feet on `spot`.
	var library: AnimationLibrary = rig.anim_player.get_animation_library("")
	var clip: String = from.clip(cast)
	if not library.has_animation(clip):
		library.add_animation(clip, from.clips.get_animation(clip))
	# A tall rig walks the scene in bigger steps: it starts on the spot all the same.
	var start: Vector3 = spot - _start_of(from, cast) * height_of(rig)
	rig.global_transform = Transform3D(
		Basis.IDENTITY, Vector3(start.x, rig.global_position.y, start.z)
	)
	rig.anim_player.stop()
	rig.play_clip(clip, false, 0.0)
	rig.blend_from_world([], 0.0)
	rig.advance_pose(0.0)


func _physics_process(delta: float) -> void:
	_clock += delta
	if _from_afar:
		_middle = FarRaiseView.followed(_middle, _hips_of(WINNER), _hips_of(REFEREE), delta)
	_keep_in_sight()
	_film()
	_grab()


func _keep_in_sight() -> void:
	for cast: int in people:
		var skeleton: Skeleton3D = people[cast].skeleton
		var hips: Vector3 = skeleton.get_bone_global_pose(skeleton.find_bone("Bip")).origin
		HumanAssembler.carry_bounds(people[cast], Vector3(hips.x, 0.0, hips.z))


func _hips_of(cast: int) -> Vector3:
	if cast == REFEREE and not people.has(REFEREE):
		return _referee_at
	return (people[cast] as FighterRig).get_bip_world_position()


func _frame() -> Array:
	## The camera of this moment in the arena: position, target and lens.
	if _from_afar:
		return FarRaiseView.at(_clock, _middle, _scale)
	var frame: Array = shot.camera_at(_clock)
	return [grown(frame[0], _spot, _scale), grown(frame[1], _spot, _scale), frame[2]]


func _film() -> void:
	var frame: Array = _frame()
	var at: Vector3 = frame[0]
	if OctagonBoundary.camera_over_ramps:
		at.y = maxf(at.y, BowlGeometry.floor_height(Vector2(at.x, at.z)) + OVER_RAMP_M)
	camera.global_position = at
	camera.look_at(frame[1])
	camera.fov = frame[2]
	BroadcastFocus.focus_at(camera, frame[0].distance_to(frame[1]))


static func grown(point: Vector3, spot: Vector3, scale: float) -> Vector3:
	## A point of the shot for a body `scale` times as tall, around his spot on the floor.
	## Example: grown(Vector3(2, 1.5, 0), Vector3(1, 0, 0), 1.1) -> Vector3(2.1, 1.65, 0)
	return spot + (point - spot) * scale


func _grab() -> void:
	for grip: Array in _grips:
		(grip[0] as WristGrip).hold(firmness(grip[1], _clock))


func _holds() -> Array[Array]:
	var found: Array[Array] = []
	for grip: Dictionary in shot.grips:
		if people.has(REFEREE) and people.has(grip["cast"]):
			var hand: WristGrip = WristGrip.new(
				people[REFEREE], grip["hand"], people[grip["cast"]], grip["side"]
			)
			found.append([hand, grip["holds"]])
	return found


static func firmness(holds: PackedFloat32Array, sec: float) -> float:
	## How much of a hold it is at a moment. Example: firmness([1.0, 0.0], 0.5 / CutsceneShot.FPS) -> 0.5
	var place: float = clampf(sec * CutsceneShot.FPS, 0.0, holds.size() - 1.0)
	var before: int = floori(place)
	return lerpf(holds[before], holds[mini(before + 1, holds.size() - 1)], place - before)
