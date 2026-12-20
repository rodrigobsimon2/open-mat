class_name WinnerArmRaise
extends RefCounted
## The referee lifts the winner's arm (operator 20/12/2026: "voltar com a cerimonia de
## erguer o braço, mas dessa vez sem aqueles erros grotescos de braços torcendo"). The
## two fighters walk to a line facing the camera with the referee between them, he takes
## the winner's wrist and the arm goes up, stays and comes down.
## The first one (WinnerHandRaise, removed 09/12/2026) chased the referee's palm with a
## pole-vector IK on each fighter's arm, and the pole flipped: the arms twisted. Here the
## winner's whole arm is carried, with no roll about itself, up by the front to a line up and
## toward the referee, and only then the referee's hand goes to that wrist by the bend
## solve of the grips (LimbDepenetration.bend, elbow kept on the side it was).
## The referee's body is the original's own announce gesture (referee.mpc JA408 with the
## left hand, JA409 with the right, picked by 0x82e94378 and 0x82cb7468): he steps in
## from behind the line, takes a wrist in each hand (YATR 212) and his fingers close on
## them (event 52, hand pose 25). The original has no fighter clip for this moment
## (common_9.mpc J/B has only the settles, the celebrations and the walks), so the
## fighters' arms are ours; the times, the spacing and
## the lean are Open Mat's calibration.
## Example:
##   var raise := WinnerArmRaise.begin(winner, loser, referee.rig, camera.global_position)
##   raise.advance(delta, referee.in_line())  # every physics frame, after the rigs posed

## Each fighter this far from the referee: the two arms meet over the gap between them.
## 0.62 m read as three men shoulder to shoulder and 0.85 m still as too close
## (operator 20/12/2026: "afaste os dois", then "melhorou mas afaste mais"); the original announce gesture JA408 put
## its hands 0.72 m to each side (measured on the rig 28/11/2026).
const SPACING_M: float = 1.0
## Standing square, for the three. Measured on the rig 20/12/2026 (feet one ahead of the
## other, shoulders turned): this loop 3 cm and 0 degrees, Mixamo's Idle 11 cm and 4, the
## library's UA_IDLE 40 cm and 13,
## and the original waits (JB050, the referee's JA000) are fighting stances (operator
## 20/12/2026: "tá tudo torto").
const LINE_CLIP: String = "MX_BRIEFCASE_IDLE"
## The arm leans this far from the vertical toward the referee; the next one is tried
## when his hand cannot get to the wrist (a winner much taller than him).
const LEAN_DEG: PackedFloat32Array = [35.0, 45.0, 55.0, 65.0, 75.0]
## The gesture's hand goes up from 0.5 s to 0.9 s and comes down from 3.6 s (measured on
## the rig 20/12/2026): the arm goes with it.
const HOLD_SEC: float = 0.45
const RAMP_SEC: float = 0.9
const UP_SEC: float = 2.0
## The gesture ends with him back on his feet, after the arm is down.
const TAIL_SEC: float = 0.6
const ANNOUNCE_LEFT: String = "JA408_00_A"
const ANNOUNCE_RIGHT: String = "JA409_00_A"
## Where each gesture carries his hips from where he started: to his left and ahead.
const ANNOUNCE_STEP: Dictionary = {ANNOUNCE_LEFT: Vector2(0.07, 0.52), ANNOUNCE_RIGHT: Vector2(-0.36, 0.42)}
## His hands hold this far ahead of his hips: he stands behind the line of the two.
const HANDS_AHEAD_M: float = 0.4
## They stop waiting for whoever is still on his way.
const WALK_TIMEOUT_SEC: float = 6.0
## The referee's palm closes this far below the winner's hand.
const WRIST_GRIP_M: float = 0.04
const REACH_PASSES: int = 3
## How far to the front the arm swings on its way up and down (1 = as far as it is long).
const FRONT_ARC: float = 0.8

var winner: FighterRig
var loser: FighterRig
## The referee's rig, or null: the winner then lifts the arm by himself.
var official: FighterRig
var walking: bool = true
var over: bool = false
## 0..1: how far up the arm is.
var lift: float = 0.0
var middle: Vector2
var facing: Vector2
var _spots: Array[Vector2] = []
var _clock: float = 0.0
## Which arm each one uses, chosen once: picked again every frame, the side changed as
## the wrist went over the referee's shoulder and his other arm jumped up.
var winner_side: String = ""
var official_side: String = ""
## The loser's wrist is in his other hand.
var loser_side: String = ""
var _limbs: LimbDepenetration = LimbDepenetration.new()


static func begin(won: FighterRig, other: FighterRig, referee_rig: FighterRig, camera_at: Vector3) -> WinnerArmRaise:
	var raise: WinnerArmRaise = WinnerArmRaise.new()
	raise.winner = won
	raise.loser = other
	raise.official = referee_rig
	var a: Vector3 = won.get_pelvis_world_position()
	var b: Vector3 = other.get_pelvis_world_position()
	var axis: Vector2 = Vector2(b.x - a.x, b.z - a.z)
	axis = axis.normalized() if axis.length() > 0.1 else Vector2.RIGHT
	raise.middle = Vector2(a.x + b.x, a.z + b.z) * 0.5
	raise.facing = Vector2(-axis.y, axis.x)
	if raise.facing.dot(Vector2(camera_at.x, camera_at.z) - raise.middle) < 0.0:
		raise.facing = -raise.facing
	raise._spots = [raise.middle - axis * SPACING_M, raise.middle + axis * SPACING_M]
	for rig: FighterRig in [won, other]:
		MixamoMotion.install(rig)
		rig.crossfade_to(PostBoutHandshake.WALK_CLIP, true, PostBoutHandshake.BLEND_SEC)
	return raise


func advance(delta: float, official_there: bool = true) -> void:
	## One frame, after the three rigs sampled their clips.
	_limbs._turned.clear()  # the looping clips set the arms again every frame
	if over:
		return
	_clock += delta
	if walking:
		var here: bool = PostBoutHandshake._walk(winner, _spots[0], facing, delta, LINE_CLIP)
		here = PostBoutHandshake._walk(loser, _spots[1], facing, delta, LINE_CLIP) and here
		if (here and official_there) or _clock >= WALK_TIMEOUT_SEC:
			walking = false
			_clock = 0.0
		return
	lift = lift_at(_clock)
	if lift > 0.0:
		_raise()
	if _clock >= HOLD_SEC + RAMP_SEC * 2.0 + UP_SEC + (TAIL_SEC if official != null else 0.0):
		over = true
		PostBoutClips.settle(winner)
		PostBoutClips.settle(loser, true)


func announce_clip() -> String:
	## The gesture whose raising hand is on the winner's side. Example: referee.announce(raise.announce_clip())
	return ANNOUNCE_LEFT if (_spots[0] - middle).dot(_left()) > 0.0 else ANNOUNCE_RIGHT


func official_spot() -> Vector2:
	## Where the referee waits: his gesture then steps him in behind the middle of the line.
	var step: Vector2 = ANNOUNCE_STEP[announce_clip()]
	return middle - facing * (step.y + HANDS_AHEAD_M) - _left() * step.x


func _left() -> Vector2:
	## The left of someone who faces `facing`.
	return Vector2(facing.y, -facing.x)


static func lift_at(sec: float) -> float:
	## Example: lift_at(0.3) -> 0.0, lift_at(2.0) -> 1.0
	var up: float = smoothstep(HOLD_SEC, HOLD_SEC + RAMP_SEC, sec)
	return up - smoothstep(HOLD_SEC + RAMP_SEC + UP_SEC, HOLD_SEC + RAMP_SEC * 2.0 + UP_SEC, sec)


static func near_side(rig: FighterRig, other: Vector3) -> String:
	## The arm on the side of `other`. Example: near_side(winner, referee_pelvis) -> "R"
	var left: float = rig.get_bone_world_position(GymGrip.ARM_CHAINS["L"][0]).distance_to(other)
	return "L" if left < rig.get_bone_world_position(GymGrip.ARM_CHAINS["R"][0]).distance_to(other) else "R"


func _raise() -> void:
	var beside: Vector3 = Vector3(middle.x, 0.0, middle.y)
	if winner_side == "":
		winner_side = near_side(winner, beside)
		official_side = "L" if announce_clip() == ANNOUNCE_LEFT else "R"
		loser_side = near_side(loser, beside)
	var side: String = winner_side
	var chain: Array = GymGrip.ARM_CHAINS[side]
	var shoulder: Vector3 = winner.get_bone_world_position(chain[0])
	var elbow: Vector3 = winner.get_bone_world_position(chain[1])
	var wrist: Vector3 = winner.get_bone_world_position(chain[2])
	var up: Vector3 = _line(shoulder, beside, elbow.distance_to(shoulder) + wrist.distance_to(elbow))
	# The whole arm, as it hangs, is carried by the shortest turn from where it hangs to
	# where it points now, and where it points goes up by the front, in the referee's
	# hand. So at every moment it is rolled about itself as little as an arm can be.
	# Half a turn about one axis reached the same line with the arm rolled half a turn
	# on the way (operator 20/12/2026: "há uma torção no giro do braço do vencedor");
	# out by the side it swung away from the hand that lifts it; aimed bone by bone, the
	# hand rolled 38 degrees in one frame.
	var hangs: Vector3 = (wrist - shoulder).normalized()
	var points: Vector3 = (hangs.slerp(up, lift) + Vector3(facing.x, 0.0, facing.y) * sin(PI * lift) * FRONT_ARC).normalized()
	_spin(winner, chain[0], Quaternion(hangs, points))
	if official != null:
		var held: Vector3 = winner.get_bone_world_position(chain[2])
		_take(held - (held - winner.get_bone_world_position(chain[1])).normalized() * WRIST_GRIP_M, official_side, winner)
		_give_wrist()


static func _spin(rig: FighterRig, bone: String, turn: Quaternion) -> void:
	## Turns a bone, and the limb under it, by a rotation given in world axes.
	var skeleton: Skeleton3D = rig.skeleton
	var index: int = skeleton.find_bone(bone)
	var world: Basis = skeleton.global_basis.orthonormalized()
	var pose: Transform3D = skeleton.get_bone_global_pose(index)
	pose.basis = world.inverse() * Basis(turn) * world * pose.basis
	skeleton.set_bone_global_pose(index, pose)


func _line(shoulder: Vector3, beside: Vector3, arm_m: float) -> Vector3:
	## Up and toward the referee, the first lean that leaves the wrist within his reach.
	var toward: Vector3 = Vector3(beside.x - shoulder.x, 0.0, beside.z - shoulder.z).normalized()
	var line: Vector3 = Vector3.UP
	for degrees: float in LEAN_DEG:
		line = Vector3.UP.slerp(toward, deg_to_rad(degrees) / (PI * 0.5))
		if official == null:
			break
		var side: String = official_side
		if official.get_bone_world_position(GymGrip.ARM_CHAINS[side][0]).distance_to(shoulder + line * arm_m) <= GymGrip.arm_reach(official, side):
			break
	return line


func _take(wrist: Vector3, side: String, whose: FighterRig) -> void:
	## The referee's `side` hand onto a wrist of `whose`, `lift` of the way.
	var chain: Array = GymGrip.ARM_CHAINS[side]
	for step: int in REACH_PASSES:
		var move: Vector3 = (wrist - GymGrip.palm(official, side)) * (lift if step == 0 else lift * GymGrip.DAMP)
		if move.length() < GymGrip.MIN_REACH_M:
			return
		var root: Vector3 = official.get_bone_world_position(chain[0])
		var elbow: Vector3 = official.get_bone_world_position(chain[1])
		var hand: Vector3 = official.get_bone_world_position(chain[2])
		var hint: Vector3 = (elbow + move * 0.5 - root).normalized().lerp(_elbow_out(whose), minf(lift * 4.0, 1.0))
		var joint: Vector3 = LimbDepenetration.bend(root, root + hint, hand + move, root.distance_to(elbow), elbow.distance_to(hand))
		_limbs._turn(official, chain[0], elbow - root, joint - root)
		_limbs._turn(official, chain[1], official.get_bone_world_position(chain[2]) - joint, hand + move - joint)


func _give_wrist() -> void:
	## The loser's whole arm swings, as it hangs, toward the referee's other hand, and that
	## hand comes the rest of the way. Bent to the hand by an elbow solve, the arm rolled
	## (operator 20/12/2026: "o braço do perdedor tá torcendo também").
	var chain: Array = GymGrip.ARM_CHAINS[loser_side]
	var other: String = "R" if official_side == "L" else "L"
	var root: Vector3 = loser.get_bone_world_position(chain[0])
	var hangs: Vector3 = loser.get_bone_world_position(chain[2]) - root
	var swing: Quaternion = Quaternion(hangs.normalized(), (GymGrip.palm(official, other) - root).normalized())
	_spin(loser, chain[0], Quaternion.IDENTITY.slerp(swing, lift))
	_take(loser.get_bone_world_position(chain[2]), other, loser)


func _elbow_out(whose: FighterRig) -> Vector3:
	## Where the referee's elbow points while his hand goes up by the front: out toward the
	## fighter and down. The clip's own elbow hangs under the shoulder, in line with an arm
	## that reaches up, and bent by it the elbow swung 21 cm round the arm in one frame.
	var out: Vector3 = whose.get_pelvis_world_position() - official.get_pelvis_world_position()
	out.y = 0.0
	return (out.normalized() + Vector3.DOWN * 0.5).normalized()
