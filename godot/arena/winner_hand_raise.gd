class_name WinnerHandRaise
extends Node3D
## Announcement: the referee holds both fighters by the wrist and lifts the
## winner's arm above their heads (operator 28/11/2026: "he has to really hold
## the winner's wrist").
## Observed on the rig (28/11/2026): the original JA408 steps 0.52 m forward and
## its two hands end near the hanging wrists of fighters standing 0.72 m to each
## side and 0.8 m ahead of where he started; the left hand holds at shoulder
## height (1.55 m), the right one at 1.05 m.
## Prototype on top of that clip (the original fighter clips for this moment
## are not decoded, docs/cerimonia_pos_luta.md): each fighter's wrist follows
## the referee's palm (TwoBoneIK3D), and a second IK lifts the referee's
## winner-side hand from the clip's hold to RAISED_ABOVE_SHOULDERS_M.
## Example:
##   var hand_raise: WinnerHandRaise = WinnerHandRaise.create(ceremony)
##   hand_raise.begin(winner, loser, referee.rig, RefereeGestures.ANNOUNCE_LEFT)
##   hand_raise.update(referee.rig.current_position())  # every physics frame
##   hand_raise.end()

## Referee clip time window (s) with the hand up, from the hand traces.
const RAISE_WINDOWS: Dictionary = {
	RefereeGestures.ANNOUNCE_LEFT: Vector2(0.8, 3.6),
	RefereeGestures.ANNOUNCE_RIGHT: Vector2(0.4, 3.6),
}
const DEFAULT_WINDOW: Vector2 = Vector2(0.8, 3.6)
const RAISE_RAMP_SEC: float = 0.45
## He takes the wrists just before the lift starts and lets go while lowering.
const GRIP_LEAD_SEC: float = 0.3
## The raised arm leans this far from the vertical towards the referee: in the
## original the winner's arm goes up straight on the diagonal to the referee's
## hand (operator's screenshot, 30/11/2026: about 35 deg off the vertical);
## 25 deg read as straight up, with the referee's arm crossing over the
## winner's head. More would pass over the referee's shoulder at the original
## 0.72 m spacing.
const RAISE_TILT_DEG: float = 35.0
## Before the lift the referee stands holding both wrists while the result is
## read (operator's screenshot of the original): his clip pauses at the start
## of the lift window for HOLD_SEC, the grip already full.
const HOLD_SEC: float = 2.5
## Where the hold freezes the referee's clip: just after its YATR event 212
## (he takes the wrists: JA408 frame 23, JA409 frame 21), both hands low at
## the fighters' hips (0.93 m measured on the rig).
const HOLD_AT: Dictionary = {
	RefereeGestures.ANNOUNCE_LEFT: 0.45,
	RefereeGestures.ANNOUNCE_RIGHT: 0.42,
}
const HOLD_GRIP_SEC: float = 0.3
## While holding, the referee's arms open to the sides, about 45 deg down,
## towards each fighter's hip (the clip keeps them by his thighs).
const SPREAD_OUT_M: float = 0.36
const SPREAD_DROP_M: float = 0.36
## Keep the elbows slightly bent at full reach.
const REACH_FRACTION: float = 0.96
## The raised arm may open further than the hanging one.
const RAISED_REACH_FRACTION: float = 0.99
## Palm centre along the hand bone, from the wrist towards the middle knuckle.
const PALM_ALONG_HAND: float = 0.65
const FINGER_CURL_RAD: float = 0.52
const ARM_BONES: PackedStringArray = ["UpArmTwis", "Forearm", "ForeTwist", "Hand"]

var lift: float = 0.0
var grip: float = 0.0
## Seconds left of the hold with both wrists (HOLD_SEC once per announcement).
var hold_left: float = 0.0
var _held_once: bool = false
var _hold_at: float = 0.45
var _hold_grip: float = 0.0
var _referee_rig: FighterRig
var _referee_side: String = "L"
var _window: Vector2 = DEFAULT_WINDOW
var _holds: Array[WristHold] = []
var _lift_ik: TwoBoneIK3D
var _lift_target: Node3D
var _lift_pole: Node3D
## The referee's other arm (the loser's side), opened during the hold.
var _other_ik: TwoBoneIK3D
var _other_target: Node3D
var _other_pole: Node3D
var _spread: float = 0.0
## Referee wrist to palm centre, read after his modifiers (last frame).
var _palm_offset: Vector3 = Vector3.ZERO


class WristHold:
	extends RefCounted
	## One fighter's wrist kept in one of the referee's palms.
	var fighter: FighterRig
	var fighter_side: String
	var referee_side: String
	var wrist_ik: TwoBoneIK3D
	var wrist_target: Node3D
	var elbow_pole: Node3D
	var palm: Vector3


static func create(parent: Node) -> WinnerHandRaise:
	var hand_raise: WinnerHandRaise = WinnerHandRaise.new()
	hand_raise.name = "WinnerHandRaise"
	parent.add_child(hand_raise)
	return hand_raise


static func raise_weight(t: float, window: Vector2) -> float:
	## 0 -> 1 over RAISE_RAMP_SEC after the window opens, back to 0 at its end.
	## Example: raise_weight(2.0, Vector2(0.8, 3.6)) -> 1.0
	var up: float = clampf((t - window.x) / RAISE_RAMP_SEC, 0.0, 1.0)
	var down: float = clampf((window.y + RAISE_RAMP_SEC - t) / RAISE_RAMP_SEC, 0.0, 1.0)
	return smoothstep(0.0, 1.0, minf(up, down))


static func grip_weight(t: float, window: Vector2) -> float:
	## 1 while he holds the wrists: from GRIP_LEAD_SEC before the lift until the
	## arm is back down. Example: grip_weight(0.8, Vector2(0.8, 3.6)) -> 1.0
	var taking: float = clampf((t - window.x + GRIP_LEAD_SEC) / GRIP_LEAD_SEC, 0.0, 1.0)
	var releasing: float = clampf((window.y + RAISE_RAMP_SEC - t) / RAISE_RAMP_SEC, 0.0, 1.0)
	return smoothstep(0.0, 1.0, minf(taking, releasing))


static func raised_grip_point(
	referee_shoulder: Vector3, fighter_shoulder: Vector3, reach_m: float
) -> Vector3:
	## Where the referee holds the wrist at the top: the fighter's arm straight
	## (`reach_m` from his shoulder), tilted RAISE_TILT_DEG from the vertical
	## towards the referee, who stands RAISE_SIDE_M away as in the original
	## (fighters 0.72 m either side of JA408, kept apart by the 40 cm
	## collision cylinders, 0x82d6bc68). Straight over his own shoulder the
	## referee could only reach with the winner pressed into him (0.56 m: the
	## bodies went through each other, operator 29/11/2026).
	## Example: shoulders 0.53 m apart at 1.45 m, reach 0.53 -> 1.93 m high, 0.22 m in.
	var towards: Vector3 = referee_shoulder - fighter_shoulder
	towards.y = 0.0
	towards = towards.normalized() if towards.length() > 0.001 else Vector3.ZERO
	var tilt: float = deg_to_rad(RAISE_TILT_DEG)
	return fighter_shoulder + (towards * sin(tilt) + Vector3.UP * cos(tilt)) * reach_m


static func arm_length(skeleton: Skeleton3D, side: String) -> float:
	## Shoulder to wrist along the rest pose (0.534 m on the fighter rig).
	var total: float = 0.0
	for bone: String in ARM_BONES:
		var index: int = skeleton.find_bone("Bip %s %s" % [side, bone])
		if index >= 0:
			total += skeleton.get_bone_rest(index).origin.length()
	return total


static func other_side(side: String) -> String:
	return "R" if side == "L" else "L"


func active() -> bool:
	return _lift_ik != null


func begin(
	winner: FighterRig, loser: FighterRig, referee_rig: FighterRig, announce_clip: String
) -> void:
	## The winner stands on the referee's JA408 (left) or JA409 (right) side.
	end()
	_referee_rig = referee_rig
	_referee_side = "L" if announce_clip == RefereeGestures.ANNOUNCE_LEFT else "R"
	_window = RAISE_WINDOWS.get(announce_clip, DEFAULT_WINDOW)
	_hold_at = float(HOLD_AT.get(announce_clip, 0.45))
	_holds = [_make_hold(winner, _referee_side), _make_hold(loser, other_side(_referee_side))]
	_lift_target = _marker("LiftTarget")
	_lift_pole = _marker("LiftPole")
	_lift_ik = _make_arm_ik(referee_rig, _referee_side, _lift_target, _lift_pole)
	_other_target = _marker("OtherTarget")
	_other_pole = _marker("OtherPole")
	_other_ik = _make_arm_ik(referee_rig, other_side(_referee_side), _other_target, _other_pole)
	_spread = 0.0
	hold_left = 0.0
	_held_once = false
	_hold_grip = 0.0
	referee_rig.position = Vector3.ZERO
	referee_rig.skeleton.skeleton_updated.connect(_remember_palms)
	_remember_palms()
	update(0.0)


func update(clip_time: float) -> void:
	## Call after the three rigs were posed this physics frame.
	if not active():
		return
	_hold_both(clip_time)
	_stay_in_line()
	lift = raise_weight(clip_time, _window)
	grip = grip_weight(clip_time, _window)
	if _held_once and clip_time < _window.x:
		# From the hold to the lift he keeps both wrists.
		_hold_grip = move_toward(_hold_grip, 1.0, get_physics_process_delta_time() / HOLD_GRIP_SEC)
		grip = maxf(grip, smoothstep(0.0, 1.0, _hold_grip))
	_spread = minf(smoothstep(0.0, 1.0, _hold_grip), grip)
	_place_lift()
	_place_other()
	for hold: WristHold in _holds:
		_place_hold(hold)
		_curl_fingers(_referee_rig, hold.referee_side, grip)


func _stay_in_line() -> void:
	## Keep the animated referee centered on the fighters. Referencing the
	## previous idle pose preserved its lateral root offset during the gesture.
	var lineup: Node3D = _referee_rig.get_parent_node_3d()
	var winner_root: Vector3 = _holds[0].fighter.get_bip_world_position()
	var loser_root: Vector3 = _holds[1].fighter.get_bip_world_position()
	var middle: Vector3 = lineup.to_local(winner_root.lerp(loser_root, 0.5))
	var root: Vector3 = lineup.to_local(_referee_rig.get_bip_world_position())
	var animated_offset: Vector3 = root - _referee_rig.position
	_referee_rig.position = Vector3(middle.x - animated_offset.x, 0.0, -animated_offset.z)


func holding() -> bool:
	return hold_left > 0.0


func _hold_both(clip_time: float) -> void:
	## Freeze the referee's clip where the lift would start, wrists in hand.
	var anim: AnimationPlayer = _referee_rig.anim_player
	if not _held_once and clip_time >= _hold_at:
		_held_once = true
		hold_left = HOLD_SEC
		anim.speed_scale = 0.0
	elif hold_left > 0.0:
		hold_left -= get_physics_process_delta_time()
		if hold_left <= 0.0:
			hold_left = 0.0
			anim.speed_scale = 1.0


func end() -> void:
	if not active():
		return
	if _referee_rig != null and _referee_rig.anim_player != null:
		_referee_rig.anim_player.speed_scale = 1.0
		_referee_rig.position = Vector3.ZERO
	hold_left = 0.0
	_referee_rig.skeleton.skeleton_updated.disconnect(_remember_palms)
	for node: Node in [_lift_ik, _lift_target, _lift_pole, _other_ik, _other_target, _other_pole]:
		node.queue_free()
	_other_ik = null
	_spread = 0.0
	for hold: WristHold in _holds:
		for node: Node in [hold.wrist_ik, hold.wrist_target, hold.elbow_pole]:
			node.queue_free()
	_holds = []
	_lift_ik = null
	lift = 0.0
	grip = 0.0


func _make_hold(fighter: FighterRig, referee_side: String) -> WristHold:
	var hold: WristHold = WristHold.new()
	hold.fighter = fighter
	hold.referee_side = referee_side
	hold.fighter_side = nearest_hand(fighter, _referee_rig, referee_side)
	hold.wrist_target = _marker("WristTarget" + referee_side)
	hold.elbow_pole = _marker("ElbowPole" + referee_side)
	hold.wrist_ik = _make_arm_ik(fighter, hold.fighter_side, hold.wrist_target, hold.elbow_pole)
	return hold


static func nearest_hand(fighter: FighterRig, referee_rig: FighterRig, referee_side: String) -> String:
	## The fighter's hand nearer the referee's `referee_side` hand. Side by side
	## facing the camera his left hand takes the fighter's right wrist, but the
	## red rig's standing-still clip has the hands on the other sides (measured
	## 29/11/2026), and the referee reached for the far wrist.
	## Example: nearest_hand(winner, referee.rig, "L") -> "R"
	var reference: Vector3 = referee_rig.get_bone_world_position("Bip %s Hand" % referee_side)
	var crossed: String = other_side(referee_side)
	var same: String = referee_side
	var crossed_m: float = fighter.get_bone_world_position("Bip %s Hand" % crossed).distance_to(reference)
	var same_m: float = fighter.get_bone_world_position("Bip %s Hand" % same).distance_to(reference)
	return crossed if crossed_m <= same_m else same


func held_side(fighter: FighterRig) -> String:
	## Which of `fighter`'s hands the referee holds ("" when not held).
	for hold: WristHold in _holds:
		if hold.fighter == fighter:
			return hold.fighter_side
	return ""


func _marker(node_name: String) -> Node3D:
	var marker: Node3D = Node3D.new()
	marker.name = node_name
	add_child(marker)
	return marker


static func _make_arm_ik(
	rig: FighterRig, side: String, target: Node3D, pole: Node3D
) -> TwoBoneIK3D:
	var ik: TwoBoneIK3D = TwoBoneIK3D.new()
	ik.name = "HandRaiseArmIK"
	rig.skeleton.add_child(ik)
	ik.setting_count = 1
	ik.set_root_bone_name(0, "Bip %s UpperArm" % side)
	ik.set_middle_bone_name(0, "Bip %s Forearm" % side)
	ik.set_end_bone_name(0, "Bip %s Hand" % side)
	ik.set_target_node(0, ik.get_path_to(target))
	ik.set_pole_node(0, ik.get_path_to(pole))
	ik.influence = 0.0
	return ik


func _remember_palms() -> void:
	## After the referee's modifiers ran: where his palms really are. The
	## fighters' wrists go there on the next frame (modified poses are rolled back
	## before the next physics step, so this is the only place to read them).
	for hold: WristHold in _holds:
		var wrist: Vector3 = _referee_rig.get_bone_world_position("Bip %s Hand" % hold.referee_side)
		var knuckle: Vector3 = _referee_rig.get_bone_world_position(
			"Bip %s Finger2" % hold.referee_side
		)
		hold.palm = wrist.lerp(knuckle, PALM_ALONG_HAND)
		if hold.referee_side == _referee_side:
			_palm_offset = hold.palm - wrist


func _raised_wrist() -> Vector3:
	## Top of the raise: the winner's own arm goes up nearly straight above his
	## shoulder (raised_grip_point). He leads and the referee's hand follows his
	## wrist. Before, his wrist chased the referee's palm, which was held back
	## by the referee's reach and a frame late, and the arm went up bent across
	## towards the referee (operator 29/11/2026: "o braço sobe todo torto").
	var winner_hold: WristHold = _holds[0]
	var fighter_shoulder: Vector3 = _shoulder(winner_hold.fighter, winner_hold.fighter_side)
	var reach: float = (
		arm_length(winner_hold.fighter.skeleton, winner_hold.fighter_side) * RAISED_REACH_FRACTION
	)
	return raised_grip_point(_shoulder(_referee_rig, _referee_side), fighter_shoulder, reach)


func _place_lift() -> void:
	var winner_hold: WristHold = _holds[0]
	var shoulder: Vector3 = _shoulder(_referee_rig, _referee_side)
	var fighter_shoulder: Vector3 = _shoulder(winner_hold.fighter, winner_hold.fighter_side)
	var reach: float = arm_length(_referee_rig.skeleton, _referee_side) * RAISED_REACH_FRACTION
	# His palm on the winner's raised wrist: his wrist sits one palm below it.
	var hold_point: Vector3 = _raised_wrist() - _palm_offset
	if hold_point.distance_to(shoulder) > reach:
		hold_point = shoulder + (hold_point - shoulder).normalized() * reach
	var clip_hand: Vector3 = _referee_rig.get_bone_world_position("Bip %s Hand" % _referee_side)
	var opened: Vector3 = clip_hand.lerp(_spread_point(_referee_side, fighter_shoulder), _spread)
	_lift_target.global_position = opened.lerp(hold_point, lift)
	_lift_ik.influence = maxf(lift, _spread)
	# Elbow away from the winner, down and behind.
	var away: Vector3 = _flat_direction(fighter_shoulder, shoulder)
	_lift_pole.global_position = (
		shoulder + away * 0.35 - _referee_rig.global_basis.z * 0.25 + Vector3(0.0, -0.35, 0.0)
	)


func _spread_point(side: String, fighter_shoulder: Vector3) -> Vector3:
	## His hand opened towards that fighter's hip, arm out and down.
	var shoulder: Vector3 = _shoulder(_referee_rig, side)
	var out: Vector3 = _flat_direction(shoulder, fighter_shoulder)
	return shoulder + out * SPREAD_OUT_M + Vector3.DOWN * SPREAD_DROP_M - _palm_offset * 0.5


func _place_other() -> void:
	var side: String = other_side(_referee_side)
	var loser_hold: WristHold = _holds[1]
	var fighter_shoulder: Vector3 = _shoulder(loser_hold.fighter, loser_hold.fighter_side)
	var clip_hand: Vector3 = _referee_rig.get_bone_world_position("Bip %s Hand" % side)
	_other_target.global_position = clip_hand.lerp(_spread_point(side, fighter_shoulder), _spread)
	_other_ik.influence = _spread
	var shoulder: Vector3 = _shoulder(_referee_rig, side)
	_other_pole.global_position = (
		shoulder - _referee_rig.global_basis.z * 0.3 + Vector3(0.0, -0.4, 0.0)
		+ _flat_direction(fighter_shoulder, shoulder) * 0.1
	)


func _place_hold(hold: WristHold) -> void:
	var shoulder: Vector3 = _shoulder(hold.fighter, hold.fighter_side)
	var reach: float = arm_length(hold.fighter.skeleton, hold.fighter_side) * REACH_FRACTION
	var to_palm: Vector3 = hold.palm - shoulder
	if to_palm.length() > reach:
		to_palm = to_palm.normalized() * reach
	var held: Vector3 = shoulder + to_palm
	var behind: Vector3 = -hold.fighter.global_basis.z.normalized()
	var away: Vector3 = _flat_direction(_shoulder(_referee_rig, hold.referee_side), shoulder)
	# Hanging: elbow away from the referee and behind the fighter.
	var pole: Vector3 = shoulder + away * 0.45 + behind * 0.32
	if hold == _holds[0]:
		# Raised: the wrist goes to the top of the raise, the elbow points back
		# and only a little out, as an arm held straight up does.
		var full: float = arm_length(hold.fighter.skeleton, hold.fighter_side)
		var raised: Vector3 = shoulder + (_raised_wrist() - shoulder).limit_length(
			full * RAISED_REACH_FRACTION
		)
		held = held.lerp(raised, lift)
		pole = pole.lerp(shoulder + behind * 0.4 + away * 0.12 + Vector3.UP * 0.15, lift)
	hold.wrist_target.global_position = held
	hold.wrist_ik.influence = grip
	hold.elbow_pole.global_position = pole


static func _shoulder(rig: FighterRig, side: String) -> Vector3:
	return rig.get_bone_world_position("Bip %s UpperArm" % side)


static func _flat_direction(from: Vector3, to: Vector3) -> Vector3:
	var direction: Vector3 = to - from
	direction.y = 0.0
	return direction.normalized() if direction.length() > 0.01 else Vector3.ZERO


static func _curl_fingers(rig: FighterRig, side: String, weight: float) -> void:
	## Fingers are never keyed (FighterRig.helper_bones return to rest every
	## frame), so the curl has to be written after each advance_pose.
	if weight <= 0.05:
		return
	var skeleton: Skeleton3D = rig.skeleton
	var axis: Vector3 = Vector3(0.0, 0.0, 1.0 if side == "L" else -1.0)
	var curl: Quaternion = Quaternion(axis, FINGER_CURL_RAD * weight)
	for finger: int in range(1, 5):
		for joint: String in ["", "1", "2"]:
			var index: int = skeleton.find_bone("Bip %s Finger%d%s" % [side, finger, joint])
			if index < 0:
				continue
			var rest: Quaternion = skeleton.get_bone_rest(index).basis.get_rotation_quaternion()
			skeleton.set_bone_pose_rotation(index, rest * curl)
