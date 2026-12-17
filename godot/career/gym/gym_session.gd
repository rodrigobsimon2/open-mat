class_name GymSession
extends Node3D
## A strength session played instead of simulated (operator 16/12/2026: "uma dinâmica
## parecida com a 2K", "isso não deve ser uma trava e sim um treat"). The athlete walks the
## GymRoom with LS; ✕ at the place of any exercise starts it, until the session has its
## three (operator 17/12/2026: "deixe eu escolher no gym qual exercicio"): the
## clip's way in, GymReps.REPS repetitions with the exercise's own command (the plank is a
## hold balanced with LS, GymBalance), and the way out. The mean of the three grades makes
## the block worth up to CareerTraining.PLAYED_BONUS more when the week runs. The three
## done, he stays loose in the room and leaves by the door (reworked 17/12/2026: "muda
## abruptamente para o menu"); ○ while walking ends the session with what was done; an
## exercise left undone grades 0.
## Example: GymSession.start(session, 1, hub)

const DOOR_PROMPT: String = "✕  LEAVE THE GYM"
## What the pad does in each kind of exercise (GymReps), under the bar.
const COMMAND_PROMPTS: Dictionary = {
	GymReps.STICK: "RS  DOWN, THEN UP",
	GymReps.TRIGGERS: "L2  DOWN   R2  UP",
	GymReps.BOTH: "L2 R2  TOGETHER ON THE MARK",
	GymReps.BEAT: "✕  AT THE TOP OF EVERY SWING",
}
const HOLD_PROMPT: String = "LS  KEEP THE BODY IN THE MIDDLE"
const STATION_REACH_M: float = 1.2
const BLEND_SEC: float = 0.35
## The ways in and out never take longer than this (the squat's is 10 s in the file).
const ENTRY_MAX_SEC: float = 5.0
const HELD_SIZE: Dictionary = {"barbell": "gym-barbell", "kettlebell": "gym-kettlebell"}
## How far under the hands the kettlebell's handle hangs.
const KETTLEBELL_DROP_M: float = -0.02
## The prop sits in the palm, this share of the way from the wrist to the knuckles, and
## the hands close on it with the original's fist (HandPoses.FIST_POSE; operator
## 17/12/2026: "tá atravessando a barra na mão tem que fechar a mão na barra e no
## ketlebell").
const PALM_SHARE: float = 0.95

var session: CareerSession
var slot: int = 0
## The exercises he chose here, in the order he began them.
var exercises: PackedStringArray = []
## Exercise -> grade 0..1, as each one ends.
var grades: Dictionary = {}
var room: GymRoom
var rig: FighterRig
## "walk", "enter", "reps", "leave" or "done".
var phase: String = "walk"
var current: String = ""
var reps: GymReps = null
var balance: GymBalance = null
var hud: GymHud
var _stroll: VenueStroll
var _held: Node3D = null


static func start(career: CareerSession, block: int, from: Node) -> GymSession:
	var gym: GymSession = GymSession.new()
	gym.name = "GymSession"
	gym.session = career
	gym.slot = block
	var tree: SceneTree = from.get_tree()
	tree.root.add_child(gym)
	tree.current_scene = gym
	from.queue_free()
	return gym


func _ready() -> void:
	room = GymRoom.new()
	add_child(room)
	rig = _athlete()
	_stroll = VenueStroll.create(self, rig, room.way, GymRoom.START, Vector2(0, -1), GymRoom.DOOR, DOOR_PROMPT)
	_stroll.arrived.connect(_confirmed)
	_stroll.skipped.connect(finish)
	hud = GymHud.new()
	add_child(hud)
	hud.show_done(grades.size())


func _athlete() -> FighterRig:
	var athlete: FighterRig = FighterRig.new()
	athlete.name = "Athlete"
	add_child(athlete)
	athlete.setup(Color.BLACK, session.profile.character(), session.profile.appearance())
	session.profile.apply_to(athlete)
	return athlete


func near_exercise() -> String:
	## The exercise not done yet whose place he stands at ("" = none, or the session has
	## its three).
	if grades.size() >= CareerTraining.SESSION_EXERCISES:
		return ""
	for id: String in CareerTraining.EXERCISES:
		if not grades.has(id) and _stroll.ground_point().distance_to(GymRoom.station(id)) <= STATION_REACH_M:
			return id
	return ""


func _point_the_way() -> void:
	## The prompt of where he stands: an exercise to do, else the door.
	var id: String = near_exercise()
	if id.is_empty():
		_stroll.retarget(GymRoom.DOOR, DOOR_PROMPT)
	else:
		_stroll.retarget(GymRoom.station(id), "✕  " + LocalText.label(str(CareerTraining.EXERCISES[id][0])), STATION_REACH_M)


func _confirmed() -> void:
	## ✕: at an exercise it begins; at the door the session ends.
	var id: String = near_exercise()
	if id.is_empty():
		finish()
	else:
		begin(id)


func begin(id: String) -> void:
	current = id
	if not id in exercises:
		exercises.append(id)
	phase = "enter"
	_stroll.hold = true
	_stroll.stand_on(GymRoom.station(id))
	rig.global_rotation = Vector3.ZERO  # he faces the room
	_stroll.camera_yaw = PI * 0.82  # the camera comes round to his front
	_hold(str(CareerTraining.EXERCISES[id][4]))
	_play_once(_clip() + "_START")
	_stroll.retarget(GymRoom.station(id), "", 99.0)


func _clip() -> String:
	return str(CareerTraining.EXERCISES[current][2])


func _play_once(clip: String) -> void:
	rig.play_clip(clip, false, BLEND_SEC)
	rig.anim_player.speed_scale = maxf(1.0, rig.anim_player.get_animation(clip).length / ENTRY_MAX_SEC)


func _start_reps() -> void:
	phase = "reps"
	var command: String = str(CareerTraining.EXERCISES[current][5])
	rig.play_clip(_clip(), true, BLEND_SEC)
	# The clip of a repetition stands still until the pad moves it (GymReps).
	rig.anim_player.speed_scale = 1.0 if command.is_empty() else 0.0
	var peak: float = float(CareerTraining.EXERCISES[current][3])
	reps = GymReps.new(command, rig.anim_player.get_animation(_clip()).length, peak) if not command.is_empty() else null
	balance = GymBalance.new(hash(current) + session.state.stamp()) if command.is_empty() else null
	_stroll.retarget(GymRoom.station(current), COMMAND_PROMPTS[command] if reps != null else HOLD_PROMPT, 99.0)


static func pad() -> Dictionary:
	## What GymReps reads of the pad this tick.
	return {
		"stick": PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y).y,
		"l2": PadModifiers.l2_held(),
		"r2": PadModifiers.r2_held(),
		"cross": Input.is_action_pressed(&"ui_accept"),
	}


func work(delta: float, input: Dictionary) -> void:
	## One tick of the exercise under way with this pad.
	if balance != null:
		balance.step(delta, PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y).x)
		hud.show_balance(balance)
	else:
		reps.step(delta, input)
		rig.anim_player.seek(reps.clip_position(), true)
		hud.show_reps(reps)
	if (balance != null and balance.finished()) or (reps != null and reps.finished()):
		end_exercise()


func end_exercise() -> void:
	## The repetitions are over: the grade is kept and he puts the weight down.
	grades[current] = balance.grade() if balance != null else reps.grade()
	phase = "leave"
	_play_once(_clip() + "_END")
	_stroll.retarget(GymRoom.station(current), "", 99.0)
	hud.show_done(grades.size())


func _back_on_his_feet() -> void:
	_hold("")
	rig.anim_player.speed_scale = 1.0
	rig.play_clip(VenueStroll.IDLE_CLIP, true, BLEND_SEC)
	_stroll.hold = false
	_stroll.camera_yaw = rig.global_rotation.y + PI
	current = ""
	phase = "walk"  # the three done, the prompt shows him the door: nothing cuts away


func _clip_over() -> bool:
	var clip: Animation = rig.anim_player.get_animation(rig.current_clip())
	return not rig.anim_player.is_playing() or rig.current_position() >= clip.length - 0.05


func _physics_process(delta: float) -> void:
	match phase:
		"walk":
			_point_the_way()
		"enter":
			if _clip_over():
				_start_reps()
		"reps":
			work(delta, pad())
		"leave":
			if _clip_over():
				_back_on_his_feet()


func _process(_delta: float) -> void:
	## After the clip posed him this tick: the prop goes to the palms.
	if _held == null:
		return
	grip(_held, rig, KETTLEBELL_DROP_M if _held.name == "kettlebell" else 0.0)


func _hold(what: String) -> void:
	## Puts the barbell or the kettlebell in his hands ("" takes it away).
	if _held != null:
		_held.queue_free()
		_held = null
	rig.hand_poses.held_pose = HandPoses.NO_POSE if what.is_empty() else HandPoses.FIST_POSE
	if what.is_empty():
		return
	_held = Node3D.new()
	_held.name = what
	add_child(_held)
	var asset: String = HELD_SIZE[what]
	var size: Vector3 = VenueProps.size(asset)
	# The barbell is held by its middle, the kettlebell by the handle on its top.
	VenueProps.put(_held, asset, Vector3(0.0, -size.y * (0.5 if what == "barbell" else 1.0), 0.0))


static func palm(athlete: FighterRig, side: String) -> Vector3:
	## The middle of a palm: between the wrist and the knuckle of the middle finger.
	var wrist: Vector3 = athlete.get_bone_world_position("Bip %s Hand" % side)
	return wrist.lerp(athlete.get_bone_world_position("Bip %s Finger2" % side), PALM_SHARE)


static func grip(prop: Node3D, athlete: FighterRig, drop_m: float) -> void:
	## Puts a prop between the two palms, its X along them and its top toward the arms;
	## `drop_m` hangs it under the hands (VenueStaff.CARRIED follows one hand only).
	var left: Vector3 = palm(athlete, "L")
	var right: Vector3 = palm(athlete, "R")
	var elbows: Vector3 = (athlete.get_bone_world_position("Bip L Forearm") + athlete.get_bone_world_position("Bip R Forearm")) * 0.5
	var middle: Vector3 = (left + right) * 0.5
	var across: Vector3 = (left - right).normalized()
	var up: Vector3 = (elbows - middle).normalized()
	var front: Vector3 = across.cross(up).normalized()
	if front.is_zero_approx():
		return  # hands on the elbows' line: keep the last grip
	prop.global_transform = Transform3D(Basis(across, front.cross(across), front), middle - up * drop_m)


func grade() -> float:
	## Mean of the session's three exercises; one not done counts 0.
	var total: float = 0.0
	for id: String in grades:
		total += float(grades[id])
	return total / CareerTraining.SESSION_EXERCISES


func finish() -> void:
	## The session ends: the block keeps its worth and he is back in the camp.
	if phase == "done":
		return
	phase = "done"
	if not grades.is_empty():
		# The block trains what he did here, not what the plan said.
		session.state.slots[slot] = CareerTraining.block_id("weights", PackedStringArray(grades.keys()))
	CareerTraining.grade_block(session.state, slot, grade())
	session.save()
	CampPlay.next(session, self)
