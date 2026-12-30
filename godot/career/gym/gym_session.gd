class_name GymSession
extends Node3D
## A strength session played instead of simulated (operator 16/12/2026: "uma dinâmica
## parecida com a 2K", "isso não deve ser uma trava e sim um treat"). The athlete walks the
## GymRoom with LS; ✕ at the place of any exercise starts it, until the session has its
## three. Third pass, 17/12/2026 ("tá tudo zuado tanto os movimentos quanto as
## dinamicas"): he walks to the place himself, the weight is the one lying there (GymRoom
## .weights), the hands close on it where the clip picks it up and open where the clip
## puts it down (GymGrip), the rig follows the pelvis from one clip to the next so nothing
## jumps, and the repetitions go by rhythm with the body never still (GymReps). ○ during
## an exercise puts the weight down with the clip's own way out; ○ while walking does
## nothing, and the session ends at the door. The mean of the three grades makes the block
## worth up to CareerTraining.PLAYED_BONUS more when the week runs.
## Example: GymSession.start(session, 1, hub)

const DOOR_PROMPT: String = "✕  LEAVE THE GYM"
## What the pad does in each kind of exercise (GymReps), under the bar.
const COMMAND_PROMPTS: Dictionary = {
	GymReps.STICK: "RS ↓  ON THE MARK",
	GymReps.TRIGGER: "R2  ON THE MARK",
	GymReps.BOTH: "L2 R2  ON THE MARK",
	GymReps.CROSS: "✕  ON THE MARK",
}
const HOLD_PROMPT: String = "LS  KEEP THE BODY IN THE MIDDLE"
const STATION_REACH_M: float = 1.2
const ARRIVE_M: float = 0.04
const TURN_RAD_PER_SEC: float = 7.0
const BLEND_SEC: float = 0.35
## Target duration before slowing the squat as the bar passes the head.
const ENTRY_MAX_SEC: float = 5.0
## exercise -> [second of its _START clip the hands close on the weight, second of its
## _END clip they open], measured on the palms' height (tools/measure_gym_grip.gd).
const GRAB_SEC: Dictionary = {
	"squat": [2.3, 4.4],
	"snatch": [3.6, 0.1],
	"high_pull": [0.0, 0.05],
	"swing": [2.3, 1.0],
}
## The file's way into the high pull is the repetition itself: he bends to the bell with
## a blend instead.
const NO_ENTRY: PackedStringArray = ["high_pull"]
const NO_ENTRY_SEC: float = 0.6
## A clip held on its first frame: at speed 0 the AnimationPlayer poses nothing.
const STILL_SPEED: float = 0.01
## The hands take this long to close on the weight, and the weight to leave the floor.
const EASE_SEC: float = 0.25
## A plank held less than this was not done.
const MIN_HOLD_SEC: float = 1.0

var session: CareerSession
var slot: int = 0
## The exercises he chose here, in the order he began them.
var exercises: PackedStringArray = []
## Exercise -> grade 0..1, as each one ends.
var grades: Dictionary = {}
var room: GymRoom
var rig: FighterRig
## "walk", "approach", "enter", "reps", "leave", "reaction" or "done".
var phase: String = "walk"
var current: String = ""
var reps: GymReps = null
var balance: GymBalance = null
var hud: GymHud
## The weight of the exercise under way (the room's own), and how much of the way the
## hands are on it and it is off the floor, 0..1.
var weight: Node3D = null
var hands_on: float = 0.0
var lifted: float = 0.0
var _rest: Transform3D
var _stroll: VenueStroll
var _grip: GymGrip = GymGrip.new()
var _slide_per_sec: Vector2 = Vector2.ZERO
var _slide_left: float = 0.0
var _entry_left: float = 0.0
var _reaction := ""
var _closed: bool = false
## What there is to do in the room and where (ArenaQuests), while he walks it.
var board: ArenaQuests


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
	add_to_group(PhonePad.FULL_CONTROLS)
	SoundtrackPlayer.ensure(get_tree()).set_muffled(true)
	room = GymRoom.new()
	add_child(room)
	rig = _athlete()
	_stroll = VenueStroll.create(self, rig, room.way, GymRoom.START, Vector2(0, -1), GymRoom.DOOR, DOOR_PROMPT)
	_stroll.arrived.connect(_confirmed)
	_stroll.skipped.connect(drop)
	_stroll.face_camera(room.inside)
	hud = GymHud.new()
	add_child(hud)
	hud.show_done(grades.size())
	_build_board()
	PauseMenu.install(self, DOOR_PROMPT.trim_prefix("✕  "), finish)


func _build_board() -> void:
	## Operator 18/12/2026: "coloque a hud de mini quests nos gyms também"; then, fourth
	## batch: "não precisa falar onde todos os exercícios estão na hud de miniquests, só
	## passar por cima deles já avisa". Only the way out, with its arrow.
	board = ArenaQuests.install(self, _stroll)
	board.add(LocalText.label("LEAVE THE GYM"), func() -> Vector2: return GymRoom.DOOR, Callable(), leave)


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
	## The prompt of where he stands: an exercise to do, else the door. It also arms the
	## walk again after a ○, which does nothing here.
	var id: String = near_exercise()
	if id.is_empty():
		_stroll.retarget(GymRoom.DOOR, DOOR_PROMPT)
	else:
		_stroll.retarget(GymRoom.station(id), "✕  " + LocalText.label(str(CareerTraining.EXERCISES[id][0])), STATION_REACH_M)


func _confirmed() -> void:
	## ✕: at an exercise it begins; at the door the session ends. During an exercise ✕ is
	## only the swing's command: it began the exercise again (operator 18/12/2026).
	if phase != "walk":
		_stroll.retarget(_stroll.target, _stroll.prompt_text, 99.0)
		return
	var id: String = near_exercise()
	if id.is_empty():
		leave()
	else:
		begin(id)


func begin(id: String) -> void:
	## He walks to the exercise's place and turns to the mirror; then its way in.
	current = id
	if not id in exercises:
		exercises.append(id)
	phase = "approach"
	_stroll.hold = true
	_stroll.retarget(GymRoom.station(id), "", 99.0)


func _approach(delta: float) -> void:
	var at: Vector2 = _stroll.ground_point()
	var to: Vector2 = GymRoom.station(current) - at
	var yaw: float = rig.global_rotation.y
	if to.length() > ARRIVE_M:
		rig.play_clip(VenueStroll.WALK_CLIP, true, 0.2)
		rig.global_rotation.y = rotate_toward(yaw, atan2(to.x, to.y), TURN_RAD_PER_SEC * delta)
		_stroll.stand_on(at + to.limit_length(MixamoMotion.speed(VenueStroll.WALK_CLIP) * delta))
		return
	rig.play_clip(VenueStroll.IDLE_CLIP, true, 0.2)
	rig.global_rotation.y = rotate_toward(yaw, GymRoom.FACING_YAW, TURN_RAD_PER_SEC * delta)
	if absf(angle_difference(rig.global_rotation.y, GymRoom.FACING_YAW)) < 0.02:
		enter()


func enter() -> void:
	## At his place, facing the mirror: the clip's way in, the weight still on the floor.
	phase = "enter"
	_stroll.stand_on(GymRoom.station(current))
	rig.global_rotation.y = GymRoom.FACING_YAW
	_stroll.camera_yaw = rig.global_rotation.y + PI * 0.82  # the camera comes round to his front
	weight = room.weights.get(current)
	hands_on = 0.0
	lifted = 0.0
	if weight != null:
		_rest = room.rests[current]
	if current in NO_ENTRY:
		_switch(_clip(), true, NO_ENTRY_SEC)
		rig.anim_player.speed_scale = STILL_SPEED
		_entry_left = NO_ENTRY_SEC
	else:
		_play_once(_clip() + "_START")


func _clip() -> String:
	return str(CareerTraining.EXERCISES[current][2])


func _switch(clip: String, looped: bool, blend_sec: float) -> void:
	## Another clip with the pelvis where it is: every clip starts over the rig's origin,
	## so the rig moves by the difference while the poses blend.
	var shift: Vector3 = GymGrip.shift_to(rig, clip)
	rig.play_clip(clip, looped, blend_sec)
	_slide_per_sec = Vector2(shift.x, shift.z) / blend_sec
	_slide_left = blend_sec


func _slide(delta: float) -> void:
	if _slide_left <= 0.0:
		return
	var step: float = minf(delta, _slide_left)
	_slide_left -= step
	_stroll.stand_on(_stroll.ground_point() + _slide_per_sec * step)


func _play_once(clip: String) -> void:
	_switch(clip, false, BLEND_SEC)
	rig.anim_player.speed_scale = maxf(1.0, rig.anim_player.get_animation(clip).length / ENTRY_MAX_SEC)


func _start_reps() -> void:
	phase = "reps"
	var command: String = str(CareerTraining.EXERCISES[current][5])
	if not current in NO_ENTRY:
		_switch(_clip(), true, BLEND_SEC)
	rig.anim_player.speed_scale = 1.0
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
		# The player runs at the repetition's pace and is set on GymReps' clock; the
		# stroll's own advance poses him. With speed_scale 0 the AnimationPlayer ignores
		# seek(): that was the body frozen through every repetition (operator 17/12/2026).
		rig.anim_player.speed_scale = reps.pace()
		rig.anim_player.seek(reps.clip_position(), false)
		hud.show_reps(reps)
	if (balance != null and balance.finished()) or (reps != null and reps.finished()):
		end_exercise()


func drop() -> void:
	## ○ during an exercise stops it with the clip's own way out (operator 17/12/2026:
	## "o só larga o exercicio parando ele, tocando a animação de end dele"). Walking, ○
	## does nothing.
	if phase in ["enter", "reps"]:
		end_exercise()
	elif phase == "reaction":
		_resume_walk()
	elif phase == "leave":
		_stroll.retarget(GymRoom.station(current), "", 99.0)  # the walk stays armed


func done_so_far() -> float:
	## The grade of the exercise under way with what was done of it (-1 = nothing yet).
	if reps != null and not reps.scores.is_empty():
		return reps.grade()
	if balance != null and balance.elapsed >= MIN_HOLD_SEC:
		return balance.grade() * minf(balance.elapsed / GymBalance.HOLD_SEC, 1.0)
	return -1.0


func end_exercise() -> void:
	## The repetitions are over, or he stopped: what was done is kept and he puts the
	## weight down. With nothing done the exercise is still his to do.
	var grade_now: float = done_so_far()
	_reaction = ""
	if grade_now >= 0.0 or (reps != null and reps.finished()):
		var success := reps.scores.size() >= GymReps.REPS if reps != null else balance.finished() and grade_now >= 0.7
		_reaction = "MX_FIST_PUMP" if success else "MX_DISAPPOINTED"
	if grade_now >= 0.0:
		grades[current] = grade_now
	var holding: bool = phase == "reps" or lifted > 0.0 or weight == null
	phase = "leave"
	reps = null
	balance = null
	hud.stop_hint.hide()
	hud.done_pips.show_done(grades.size())
	_stroll.retarget(GymRoom.station(current), "", 99.0)
	if holding and phase_has_way_out():
		_play_once(_clip() + "_END")
	else:
		_back_on_his_feet()  # he had not reached the weight yet


func phase_has_way_out() -> bool:
	return rig.has_clip(_clip() + "_END")


func _back_on_his_feet() -> void:
	_put_down()
	hud.show_done(grades.size())
	rig.anim_player.speed_scale = 1.0
	if not _reaction.is_empty():
		phase = "reaction"
		_switch(_reaction, false, BLEND_SEC)
		return
	_resume_walk()


func _resume_walk() -> void:
	_reaction = ""
	_stroll.retarget(GymRoom.station(current), "", 99.0)
	_switch(VenueStroll.IDLE_CLIP, true, BLEND_SEC)
	# Back to his place while he straightens: the snatch ends 27 cm ahead, on the strip the
	# bar blocks, and he could not walk out of it (operator 18/12/2026).
	_slide_per_sec = (GymRoom.station(current) - _stroll.ground_point()) / BLEND_SEC
	rig.anim_player.speed_scale = 1.0
	_stroll.hold = false
	_stroll.camera_yaw = rig.global_rotation.y
	current = ""
	phase = "walk"  # the three done, the prompt shows him the door: nothing cuts away


func _put_down() -> void:
	if weight != null:
		weight.global_transform = _rest
	weight = null
	hands_on = 0.0
	lifted = 0.0
	rig.hand_poses.held_pose = HandPoses.NO_POSE


func _clip_over() -> bool:
	var clip: Animation = rig.anim_player.get_animation(rig.current_clip())
	return not rig.anim_player.is_playing() or rig.current_position() >= clip.length - 0.05


func _hold_targets() -> Vector2:
	## Where hands_on (x) and lifted (y) are going, by the clip's second.
	var at: float = rig.current_position()
	var times: Array = GRAB_SEC.get(current, [0.0, 0.0])
	match phase:
		"enter":
			if current in NO_ENTRY:
				return Vector2(1.0, 0.0)
			return Vector2(1.0 if at >= float(times[0]) - EASE_SEC else 0.0, 1.0 if at >= float(times[0]) else 0.0)
		"reps":
			return Vector2.ONE
		"leave":
			return Vector2(0.0 if at >= float(times[1]) else 1.0, 0.0 if at >= float(times[1]) - EASE_SEC else 1.0)
	return Vector2.ZERO


func _ease_hold(delta: float) -> void:
	var targets: Vector2 = _hold_targets()
	hands_on = move_toward(hands_on, targets.x, delta / EASE_SEC)
	lifted = move_toward(lifted, targets.y, delta / EASE_SEC)


func _physics_process(delta: float) -> void:
	# Before the stroll samples the clip this tick: the hands go back to the clip's.
	_grip.restore()
	_slide(delta)
	# Let the wrists follow the bar over the head without rushing the change of grip.
	if current == "squat" and phase in ["enter", "leave"]:
		var at := rig.current_position()
		var crossing := 3.8 if phase == "enter" else 2.9
		var pace := maxf(1.0, rig.anim_player.get_animation(rig.current_clip()).length / ENTRY_MAX_SEC)
		rig.anim_player.speed_scale = lerpf(0.8, pace, smoothstep(0.28, 0.8, absf(at - crossing)))
	board.visible = phase == "walk"  # it reads ▲ ▼ and L3: gone while he lifts
	match phase:
		"walk":
			_point_the_way()
		"approach":
			_approach(delta)
		"enter":
			_entry_left -= delta
			if (current in NO_ENTRY and _entry_left <= 0.0) or (not current in NO_ENTRY and _clip_over()):
				_start_reps()
		"reps":
			work(delta, pad())
		"reaction":
			if _clip_over():
				_resume_walk()
		"leave":
			if rig.current_position() >= GymReps.FLASH_SEC:
				hud.bar.hide()
			if _clip_over():
				_back_on_his_feet()
	if weight != null:
		_ease_hold(delta)


func _process(_delta: float) -> void:
	## After the clip posed him this tick: the weight in his hands, the hands on it.
	_grip.restore()
	if weight == null:
		return
	weight.global_transform = hold(rig, _grip, _rest, holds_bell(), hands_on, lifted, room.way.floor_y(_stroll.ground_point()))
	rig.hand_poses.held_pose = HandPoses.FIST_POSE if hands_on > 0.5 else HandPoses.NO_POSE


func holds_bell() -> bool:
	## The weight under way is a kettlebell (by the exercise, never by the node's name:
	## the room's second bell is "kettlebell2", and the swing held it as a bar).
	return GymRoom.RESTS.has(current) and GymRoom.RESTS[current][0] == "kettlebell"


static func hold(athlete: FighterRig, grip: GymGrip, rest: Transform3D, bell: bool, on: float, up: float, floor_y: float = 0.0) -> Transform3D:
	## Where the weight is this frame, with the hands brought onto it: at `rest` on the
	## floor (up 0) or in the clip's hands, clear of his body (up 1) and never under the
	## floor he stands on (the clips were made for smaller plates and a smaller bell).
	var pose: Transform3D = rest
	if up > 0.0:
		pose = rest.interpolate_with(GymGrip.held(athlete, bell), smoothstep(0.0, 1.0, up))
		pose.origin.y += maxf(floor_y - GymGrip.lowest(pose, bell), 0.0)
	if on > 0.0:
		grip.reach(athlete, pose, bell, smoothstep(0.0, 1.0, on))
	return pose


func grade() -> float:
	## Mean of the session's three exercises; one not done counts 0.
	var total: float = 0.0
	for id: String in grades:
		total += float(grades[id])
	return total / CareerTraining.SESSION_EXERCISES


func close() -> void:
	## The block keeps its worth, and trains what he did here, not what the plan said.
	if _closed:
		return
	_closed = true
	phase = "done"
	if not grades.is_empty():
		session.state.slots[slot] = CareerTraining.block_id("weights", PackedStringArray(grades.keys()))
	CareerTraining.grade_block(session.state, slot, grade())
	session.save()


func leave() -> void:
	## ✕ at the door: the camp goes on behind the loading cover.
	close()
	CampPlay.go(session, self)


func finish() -> Node:
	## The same at once, with no cover (the hub comes back).
	if _closed:
		return null
	close()
	return CampPlay.back(session, self)
