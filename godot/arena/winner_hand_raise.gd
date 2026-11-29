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
## The wrist ends this far above the fighter's shoulder (his arm is 0.53 m).
const RAISED_ABOVE_SHOULDERS_M: float = 0.5
const RAISED_TOWARDS_REFEREE_M: float = 0.08
## Keep the elbows slightly bent at full reach.
const REACH_FRACTION: float = 0.96
## Palm centre along the hand bone, from the wrist towards the middle knuckle.
const PALM_ALONG_HAND: float = 0.65
const FINGER_CURL_RAD: float = 0.52
const ARM_BONES: PackedStringArray = ["UpArmTwis", "Forearm", "ForeTwist", "Hand"]

var lift: float = 0.0
var grip: float = 0.0
var _referee_rig: FighterRig
var _referee_side: String = "L"
var _window: Vector2 = DEFAULT_WINDOW
var _holds: Array[WristHold] = []
var _lift_ik: TwoBoneIK3D
var _lift_target: Node3D
var _lift_pole: Node3D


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
	## Where the referee holds the wrist at the top: straight above the
	## fighter's own shoulder, a little towards the referee, so the fighter's
	## arm goes up nearly straight. The first version aimed at the midpoint of
	## the two shoulders and the arm bent sideways at the elbow (operator
	## 29/11/2026: "braco torto"). Pulled in to the referee's reach.
	## Example: shoulders 0.14 m apart at 1.45 m -> 1.95 m high, 0.06 m from his.
	var towards: Vector3 = referee_shoulder - fighter_shoulder
	towards.y = 0.0
	towards = towards.normalized() if towards.length() > 0.001 else Vector3.ZERO
	var point: Vector3 = (
		fighter_shoulder
		+ towards * RAISED_TOWARDS_REFEREE_M
		+ Vector3(0.0, RAISED_ABOVE_SHOULDERS_M, 0.0)
	)
	var from_shoulder: Vector3 = point - referee_shoulder
	if from_shoulder.length() <= reach_m:
		return point
	return referee_shoulder + from_shoulder.normalized() * reach_m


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
	_holds = [_make_hold(winner, _referee_side), _make_hold(loser, other_side(_referee_side))]
	_lift_target = _marker("LiftTarget")
	_lift_pole = _marker("LiftPole")
	_lift_ik = _make_arm_ik(referee_rig, _referee_side, _lift_target, _lift_pole)
	referee_rig.skeleton.skeleton_updated.connect(_remember_palms)
	_remember_palms()
	update(0.0)


func update(clip_time: float) -> void:
	## Call after the three rigs were posed this physics frame.
	if not active():
		return
	lift = raise_weight(clip_time, _window)
	grip = grip_weight(clip_time, _window)
	_place_lift()
	for hold: WristHold in _holds:
		_place_hold(hold)
		_curl_fingers(_referee_rig, hold.referee_side, grip)


func end() -> void:
	if not active():
		return
	_referee_rig.skeleton.skeleton_updated.disconnect(_remember_palms)
	for node: Node in [_lift_ik, _lift_target, _lift_pole]:
		node.queue_free()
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
	# Side by side facing the camera: his left hand takes the fighter's right wrist.
	hold.fighter_side = other_side(referee_side)
	hold.wrist_target = _marker("WristTarget" + referee_side)
	hold.elbow_pole = _marker("ElbowPole" + referee_side)
	hold.wrist_ik = _make_arm_ik(fighter, hold.fighter_side, hold.wrist_target, hold.elbow_pole)
	return hold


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


func _place_lift() -> void:
	var winner_hold: WristHold = _holds[0]
	var shoulder: Vector3 = _shoulder(_referee_rig, _referee_side)
	var fighter_shoulder: Vector3 = _shoulder(winner_hold.fighter, winner_hold.fighter_side)
	var reach: float = arm_length(_referee_rig.skeleton, _referee_side) * REACH_FRACTION
	var raised: Vector3 = raised_grip_point(shoulder, fighter_shoulder, reach)
	var clip_hand: Vector3 = _referee_rig.get_bone_world_position("Bip %s Hand" % _referee_side)
	_lift_target.global_position = clip_hand.lerp(raised, lift)
	_lift_ik.influence = lift
	# Elbow away from the winner, down and behind.
	var away: Vector3 = _flat_direction(fighter_shoulder, shoulder)
	_lift_pole.global_position = (
		shoulder + away * 0.35 - _referee_rig.global_basis.z * 0.25 + Vector3(0.0, -0.35, 0.0)
	)


func _place_hold(hold: WristHold) -> void:
	var shoulder: Vector3 = _shoulder(hold.fighter, hold.fighter_side)
	var reach: float = arm_length(hold.fighter.skeleton, hold.fighter_side) * REACH_FRACTION
	var to_palm: Vector3 = hold.palm - shoulder
	if to_palm.length() > reach:
		to_palm = to_palm.normalized() * reach
	hold.wrist_target.global_position = shoulder + to_palm
	hold.wrist_ik.influence = grip
	# Elbow away from the referee and behind the fighter.
	var away: Vector3 = _flat_direction(_shoulder(_referee_rig, hold.referee_side), shoulder)
	hold.elbow_pole.global_position = (
		shoulder + away * 0.45 - hold.fighter.global_basis.z.normalized() * 0.32
	)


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
