class_name WristGrip
extends RefCounted
## The referee's hand round a fighter's wrist, seated on it for as long as it holds (operator
## 29/12/2026: "fica atravessando, escapando e saindo, temos que ajustar para que durante os clipe fique
## tudo encaixado"). The clip says from which side the hand comes and when it lets go; our fighter's
## forearm says where the palm is: on its skin, always as far from the hand, with the fingers across
## it and closed until they touch.
## Example: WristGrip.new(referee_rig, "L", winner_rig, "R").hold(1.0)

## Measured on the base human, on the hand bone's own axes: X to the fingers, -Z out of the palm.
const PALM_X_M: float = 0.078
const PALM_SKIN_M: float = 0.016
const FINGER_RADIUS_M: float = 0.008
const TIP_M: float = 0.022
## The forearm 6 to 10 cm above the wrist (2.5 to 3.0 cm in the same measure).
const FOREARM_RADIUS_M: float = 0.028
## From the wrist back to the middle of the palm: 4 to 12 cm in the original (measured on its 30 arm
## raises), and here clear of the hand of the fighter.
const ALONG_M: float = 0.07
## The fingers stay this far from square across the forearm at most: a grip is a little diagonal
## (calibration).
const DIAGONAL_RAD: float = 0.45
## The wrist bends this far to the palm or the back of the hand at most; from there on the hand goes round
## the forearm it holds (calibration).
const WRIST_RAD: float = 1.1
## A fighter taller or shorter than the original's has his wrist off its place: he brings it back this part
## of the way and the referee goes the rest (calibration).
const GIVES: float = 0.5
## The arm that is too short leaves the rest to the other, and the hand is seated again.
const PASSES: int = 2
const NEAR_M: float = 0.002
const THUMB: PackedStringArray = ["Finger0", "Finger01", "Finger02"]
const FINGERS: Array[String] = ["Finger1", "Finger2", "Finger3", "Finger4"]

var holder: FighterRig
var held: FighterRig
var _hand: PackedStringArray
var _arm: PackedStringArray


func _init(by: FighterRig, hand: String, of: FighterRig, side: String) -> void:
	holder = by
	held = of
	_hand = chain(hand)
	_arm = chain(side)


static func chain(side: String) -> PackedStringArray:
	## Example: chain("L")[2] -> "Bip L Hand"
	return PackedStringArray(
		["Bip %s UpperArm" % side, "Bip %s Forearm" % side, "Bip %s Hand" % side]
	)


func hold(firm: float) -> void:
	## After both were posed this frame. `firm` is how much of a hold it is: 0 leaves the clip alone.
	if firm <= 0.0:
		return
	for rig: FighterRig in [holder, held]:
		if rig.twist_bones != null:
			rig.twist_bones.restore()
	var clip_hand: Transform3D = _bone(holder, _hand[2])
	var from: Vector3 = _side(clip_hand)
	var off: Vector3 = clip_hand.origin - seat(clip_hand, from).origin
	_reach(held, _arm, _bone(held, _arm[2]).origin + off * GIVES * firm)
	for _pass: int in PASSES:
		var goal: Transform3D = clip_hand.interpolate_with(seat(clip_hand, from), firm)
		_reach(holder, _hand, goal.origin)
		var short: Vector3 = _bone(holder, _hand[2]).origin - goal.origin
		if short.length() > NEAR_M:
			_reach(held, _arm, _bone(held, _arm[2]).origin + short)
		_turn_to(holder, _hand[2], goal.basis)
	_close(firm)
	for rig: FighterRig in [holder, held]:
		if rig.twist_bones != null:
			rig.twist_bones.apply()


func _side(clip_hand: Transform3D) -> Vector3:
	## The way the palm is from the forearm in the scene itself, before a taller or a shorter fighter: his
	## wrist is off its place there, and from one frame to the next the hand would come from the other side.
	var put: Vector3 = held.global_position
	var there: Vector3 = (_middle() - put) / CutsceneStage.height_of(held) + put
	return (
		(clip_hand * Vector3(PALM_X_M * CutsceneStage.height_of(holder), 0.0, 0.0) - there)
		. normalized()
	)


func seat(clip_hand: Transform3D, from: Vector3) -> Transform3D:
	## Where the hand is with its palm on the forearm, turned as little as it can from the clip's.
	var size: float = CutsceneStage.height_of(holder)
	var along: Vector3 = _axis()
	var across: Vector3 = clip_hand.basis.y.normalized()
	var square: Vector3 = along * signf(across.dot(along))
	var off: float = across.angle_to(square)
	if off > DIAGONAL_RAD:
		across = across.slerp(square, 1.0 - DIAGONAL_RAD / off)
	var middle: Vector3 = _middle()
	var back: Vector3 = clip_hand.basis.z.normalized() + from
	back = (back - across * back.dot(across)).normalized()
	var turned: Basis = _within_the_wrist(Basis(across.cross(back), across, back))
	var palm: Vector3 = Vector3(PALM_X_M * size, 0.0, -PALM_SKIN_M * size - radius())
	return Transform3D(turned, middle - turned * palm)


func _within_the_wrist(turned: Basis) -> Basis:
	## The hand turned round the held forearm for its wrist not to bend more than one does.
	var arm: Vector3 = _bone(holder, _hand[1]).basis.x.normalized()
	arm -= turned.y * arm.dot(turned.y)  # short when the two forearms run together: no way round helps
	var bent: float = turned.x.signed_angle_to(arm, turned.y)
	return turned.rotated(
		turned.y, (bent - clampf(bent, -WRIST_RAD, WRIST_RAD)) * arm.length_squared()
	)


func radius() -> float:
	return FOREARM_RADIUS_M * CutsceneStage.height_of(held)


func _axis() -> Vector3:
	return (_bone(held, _arm[2]).origin - _bone(held, _arm[1]).origin).normalized()


func _middle() -> Vector3:
	## The middle of the forearm where the palm goes.
	return _bone(held, _arm[2]).origin - _axis() * ALONG_M * CutsceneStage.height_of(held)


func _close(firm: float) -> void:
	## Each finger bent joint by joint until it lies on the skin, the thumb from the other side.
	var side: String = _hand[2].replace("Hand", "")
	for finger: String in FINGERS:
		_wrap(
			PackedStringArray([side + finger, side + finger + "1", side + finger + "2"]), 1.0, firm
		)
	_wrap(PackedStringArray([side + THUMB[0], side + THUMB[1], side + THUMB[2]]), -1.0, firm)


func _wrap(bones: PackedStringArray, way: float, firm: float) -> void:
	var hand: Transform3D = _bone(holder, _hand[2])
	var along: Vector3 = _axis()
	var round_way: Vector3 = hand.basis.y.normalized() * way
	round_way = along * signf(round_way.dot(along))
	var size: float = CutsceneStage.height_of(holder)
	for index: int in bones.size():
		var from: Transform3D = _bone(holder, bones[index])
		var next: Vector3 = from.origin + from.basis.x.normalized() * TIP_M * size
		if index + 1 < bones.size():
			next = _bone(holder, bones[index + 1]).origin
		var goal: Vector3 = on_skin(
			from.origin, next, _middle(), round_way, radius() + FINGER_RADIUS_M * size
		)
		var swing: Quaternion = Quaternion(
			(next - from.origin).normalized(), (goal - from.origin).normalized()
		)
		_turn_to(holder, bones[index], Basis(Quaternion.IDENTITY.slerp(swing, firm)) * from.basis)


static func on_skin(
	joint: Vector3, next: Vector3, middle: Vector3, along: Vector3, far: float
) -> Vector3:
	## Where the next joint of a finger goes for this stretch of it to lie on the skin: touching a circle
	## of `far` round the forearm, the way round that turns by the right hand about `along`.
	## Example: on_skin(Vector3(0, 6, 0), Vector3(4, 6, 0), Vector3.ZERO, Vector3.FORWARD, 3.0)
	##   -> (2, 2.54, 0): 4 from the joint, 30 degrees off the line to the middle
	var slide: float = (next - joint).dot(along)
	var reach: float = sqrt(maxf((next - joint).length_squared() - slide * slide, 0.0))
	var spoke: Vector3 = joint - middle
	spoke -= along * spoke.dot(along)
	var up: Vector3 = spoke.normalized()
	var turn: float = asin(clampf(far / maxf(spoke.length(), 0.0001), 0.0, 1.0))
	return joint + along * slide + (-up * cos(turn) + along.cross(up) * sin(turn)) * reach


static func _reach(rig: FighterRig, arm: PackedStringArray, goal: Vector3) -> void:
	## The hand to `goal`, bending the arm the way it was bent.
	var shoulder: Vector3 = _bone(rig, arm[0]).origin
	var elbow: Vector3 = _bone(rig, arm[1]).origin
	var hand: Vector3 = _bone(rig, arm[2]).origin
	var joint: Vector3 = LimbDepenetration.bend(
		shoulder, elbow, goal, shoulder.distance_to(elbow), elbow.distance_to(hand)
	)
	_swing(rig, arm[0], elbow - shoulder, joint - shoulder)
	_swing(rig, arm[1], _bone(rig, arm[2]).origin - joint, goal - joint)


static func _swing(rig: FighterRig, bone: String, from: Vector3, to: Vector3) -> void:
	if from.length() < 0.0001 or to.length() < 0.0001:
		return
	_turn_to(
		rig, bone, Basis(Quaternion(from.normalized(), to.normalized())) * _bone(rig, bone).basis
	)


static func _bone(rig: FighterRig, bone: String) -> Transform3D:
	return (
		rig.skeleton.global_transform
		* rig.skeleton.get_bone_global_pose(rig.skeleton.find_bone(bone))
	)


static func _turn_to(rig: FighterRig, bone: String, world: Basis) -> void:
	## A bone turned in the world, where it is.
	var index: int = rig.skeleton.find_bone(bone)
	var over: int = rig.skeleton.get_bone_parent(index)
	var above: Basis = rig.skeleton.global_basis * rig.skeleton.get_bone_global_pose(over).basis
	var turn: Quaternion = (
		(above.orthonormalized().inverse() * world.orthonormalized()).get_rotation_quaternion()
	)
	rig.skeleton.set_bone_pose_rotation(index, turn)
