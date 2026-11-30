extends RefCounted
## Worst case over the frames with the arm fully up (winner blue at the
## referee's left: JA408 holds the winner's right and the loser's left wrist).
var samples: int = 0
var open_samples: int = 0
var widest_open_grip: float = 0.0
var widest_center_offset: float = 0.0
## Closest horizontal pelvis distance between the referee and a held fighter.
var closest_body_gap: float = INF
var lowest_wrist_above_head: float = INF
var widest_winner_grip: float = 0.0
## Shoulder-elbow-wrist angle of the raised arm (180 = straight).
var most_bent_elbow_deg: float = 180.0
## How far the raised wrist leans off the vertical over his shoulder (m).
var widest_lean_m: float = 0.0
var widest_loser_grip: float = 0.0
var closest_bodies: float = INF
var _rigs: Array[FighterRig] = []
var _seen: Dictionary = {}


func watch(winner: FighterRig, loser: FighterRig, referee_rig: FighterRig) -> void:
	_rigs = [winner, loser, referee_rig]
	winner.skeleton.skeleton_updated.connect(
		_see.bind(winner, ["Bip", "Bip L Hand", "Bip R Hand", "Bip Head", "Bip R UpperArm", "Bip R Forearm"])
	)
	loser.skeleton.skeleton_updated.connect(_see.bind(loser, ["Bip", "Bip L Hand", "Bip R Hand"]))
	referee_rig.skeleton.skeleton_updated.connect(
		_see.bind(referee_rig, ["Bip", "Bip L Hand", "Bip R Hand", "Bip L Finger2", "Bip R Finger2"])
	)


func unwatch() -> void:
	for rig: FighterRig in _rigs:
		for connection: Dictionary in rig.skeleton.skeleton_updated.get_connections():
			if (connection["callable"] as Callable).get_object() == self:
				rig.skeleton.skeleton_updated.disconnect(connection["callable"])


func _see(rig: FighterRig, bones: Array) -> void:
	for bone: String in bones:
		_seen[[rig, bone]] = rig.get_bone_world_position(bone)


func _at(rig: FighterRig, bone: String) -> Vector3:
	return _seen.get([rig, bone], Vector3.INF)


func _palm(side: String) -> Vector3:
	return _at(_rigs[2], "Bip %s Hand" % side).lerp(
		_at(_rigs[2], "Bip %s Finger2" % side), WinnerHandRaise.PALM_ALONG_HAND
	)


func take_open_grip(hand_raise: WinnerHandRaise) -> void:
	if not is_zero_approx(hand_raise.lift):
		return
	open_samples += 1
	for index: int in range(2):
		var fighter: FighterRig = _rigs[index]
		var wrist: Vector3 = _at(fighter, "Bip %s Hand" % hand_raise.held_side(fighter))
		var palm: Vector3 = _palm("L" if index == 0 else "R")
		widest_open_grip = maxf(widest_open_grip, wrist.distance_to(palm))
	var middle: Vector3 = _at(_rigs[0], "Bip").lerp(_at(_rigs[1], "Bip"), 0.5)
	var lateral: Vector3 = _rigs[2].global_basis.x
	var offset: float = lateral.dot(_at(_rigs[2], "Bip") - middle)
	widest_center_offset = maxf(widest_center_offset, absf(offset))
	for index: int in range(2):
		var gap: Vector3 = _at(_rigs[index], "Bip") - _at(_rigs[2], "Bip")
		closest_body_gap = minf(closest_body_gap, Vector2(gap.x, gap.z).length())


func take() -> void:
	var winner: FighterRig = _rigs[0]
	var referee_rig: FighterRig = _rigs[2]
	samples += 1
	var wrist: Vector3 = _at(winner, "Bip R Hand")
	lowest_wrist_above_head = minf(lowest_wrist_above_head, wrist.y - _at(winner, "Bip Head").y)
	widest_winner_grip = maxf(widest_winner_grip, wrist.distance_to(_palm("L")))
	var shoulder: Vector3 = _at(winner, "Bip R UpperArm")
	var elbow: Vector3 = _at(winner, "Bip R Forearm")
	most_bent_elbow_deg = minf(most_bent_elbow_deg, rad_to_deg((shoulder - elbow).angle_to(wrist - elbow)))
	widest_lean_m = maxf(widest_lean_m, Vector2(wrist.x - shoulder.x, wrist.z - shoulder.z).length())
	# The held hand is the one nearer the referee (WinnerHandRaise.nearest_hand).
	widest_loser_grip = maxf(
		widest_loser_grip,
		minf(
			_at(_rigs[1], "Bip L Hand").distance_to(_palm("R")),
			_at(_rigs[1], "Bip R Hand").distance_to(_palm("R"))
		)
	)
	closest_bodies = minf(
		closest_bodies,
		winner.get_pelvis_world_position().distance_to(referee_rig.get_pelvis_world_position())
	)
