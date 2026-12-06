class_name LimbDepenetration
extends RefCounted
## Holds each gripping limb on its point of the partner's body, as the
## original's IK does (GripPoints: clip events 225/226 and 250/251, two-bone
## solve, 15-frame blend). Until 05/12/2026 this class also pushed joints out of
## calibrated capsules (TrunkContact, SegmentContact); the simulated ragdoll
## with the original shapes (RagdollBodies) replaced that.
## Example:
##   var contact: LimbDepenetration = LimbDepenetration.new()
##   contact.restore()  # before the rigs sample their clips
##   contact.apply(fighter_a, fighter_b, delta)  # after both rigs were posed

## [upper bone, lower bone, end bone, is an arm].
const LIMBS: Array = [
	["Bip L UpperArm", "Bip L Forearm", "Bip L Hand", true],
	["Bip R UpperArm", "Bip R Forearm", "Bip R Hand", true],
	["Bip L Thigh", "Bip L Calf", "Bip L Foot", false],
	["Bip R Thigh", "Bip R Calf", "Bip R Foot", false],
]
## A gap smaller than this is left alone.
const MIN_PUSH_M: float = 0.002
## No distance cut-off: the original stores only the point ids and the 15-frame
## blend (0x82d81370, 0x82d7dea8); the limb's own length limits the reach
## (bend() straightens it towards a target out of range). MAX_GRIP_M only
## guards against a broken point (a target metres away).
const MAX_GRIP_M: float = 1.5
const GRIP_PASSES: int = 2
## [skeleton, bone, rotation] of every bone turned this frame. A held pose is
## not sampled again, so the push has to be undone before the next frame or it
## would pile up (and the twist bones would read it as the clip's own pose).
var _turned: Array = []
## Master switch (tests).
var enabled: bool = true
## Whether GrapplingArena also runs the grips while the ragdolls are stepped.
## Off: the running original has no IK stage between the clip and the ragdoll's
## target (docs/desempenho_corpos.md "Quinta passada") and its ragdoll opens a
## fighter's own grips by 1.5 cm (7.3 -> 8.8). Measured 06/12/2026 over the 31
## holds (tools/measure_ragdoll_tracking.gd ik=0|1), target -> bodies: without
## the stage the bodies keep the clip's grips (own 9.3 -> 9.3 cm, all 9.4 ->
## 10.0) and sit nearer their targets (hand 12/27 degrees median/p90, upper arm
## 4/11); with it the ragdoll opens what the IK closed (own 6.3 -> 8.3, all
## 2.8 -> 6.5), the arms sit further off (hand 15/39, upper arm 6/19) and the
## mounted arm triangle's forearm grip took the hand 38 cm under the mat.
var before_ragdoll: bool = false


static func bend(
	root: Vector3, hint: Vector3, target: Vector3, upper_m: float, lower_m: float
) -> Vector3:
	## Middle joint of a two-bone chain reaching `target`, bent towards `hint`.
	## Example: bend(Vector3.ZERO, Vector3(0.3, 0.1, 0), Vector3(0.5, 0, 0), 0.3, 0.3) -> (0.25, 0.166, 0)
	var reach: Vector3 = target - root
	var distance: float = clampf(reach.length(), 0.001, upper_m + lower_m - 0.0005)
	var along: Vector3 = reach.normalized() if reach.length() > 0.0001 else Vector3.RIGHT
	var foot: float = (
		(upper_m * upper_m - lower_m * lower_m + distance * distance) / (2.0 * distance)
	)
	var height: float = sqrt(maxf(upper_m * upper_m - foot * foot, 0.0))
	var side: Vector3 = (hint - root) - along * (hint - root).dot(along)
	side = side.normalized() if side.length() > 0.0001 else along.cross(Vector3.UP).normalized()
	return root + along * foot + side * height


func restore() -> void:
	# Newest first: a bone turned twice in a frame (pinned, then pushed) must end
	# on the rotation it had before the first turn. In the other order the loop
	# seam captured a half-restored pose and the hand jumped 33 cm (29/11/2026).
	for at: int in range(_turned.size() - 1, -1, -1):
		var entry: Array = _turned[at]
		if is_instance_valid(entry[0]):
			(entry[0] as Skeleton3D).set_bone_pose_rotation(entry[1], entry[2])
	_turned.clear()


func apply(first: FighterRig, second: FighterRig, _delta: float) -> void:
	# Grips only since 05/12/2026: keeping bodies out of each other is the
	# simulated ragdoll's job (RagdollBodies), as in the original.
	# Twice: a hand held on the other's hand (or its own) chases a limb that
	# is itself corrected by a grip; the second pass lands it (4-10 cm left).
	for _pass: int in range(GRIP_PASSES if enabled else 0):
		hold_grips(first, second)
		hold_grips(second, first)


func hold_grips(rig: FighterRig, partner: FighterRig) -> void:
	## Bring each gripping limb's own point onto its target point.
	for grip: GripPoints.Grip in GripPoints.active(rig.current_clip(), rig.current_position() * 60.0):
		var own: Vector3 = GripPoints.world_point(rig, grip.own_point)
		var target: Vector3 = GripPoints.world_point(rig if grip.on_self else partner, grip.target_point)
		if not own.is_finite() or not target.is_finite():
			continue
		var gap: Vector3 = target - own
		if gap.length() > MAX_GRIP_M:
			continue  # not a real grip: a point on the far side of the arena
		_reach(rig, grip, own, gap * grip.weight)


func _reach(rig: FighterRig, grip: GripPoints.Grip, own: Vector3, gap: Vector3) -> void:
	if gap.length() < MIN_PUSH_M:
		return
	var chain: Array = GripPoints.LIMB_CHAINS[grip.limb]
	var bone: String = str(GripPoints.point(grip.own_point)["bone"])
	var root: Vector3 = rig.get_bone_world_position(chain[0])
	if bone == chain[0]:
		_turn(rig, chain[0], own - root, own + gap - root)
		return
	if bone != chain[1] and bone != chain[2]:
		return
	var middle: Vector3 = rig.get_bone_world_position(chain[1])
	var end: Vector3 = rig.get_bone_world_position(chain[2])
	var target: Vector3 = end + gap
	var joint: Vector3 = bend(root, middle + gap * 0.5, target, root.distance_to(middle), middle.distance_to(end))
	_turn(rig, chain[0], middle - root, joint - root)
	_turn(rig, chain[1], rig.get_bone_world_position(chain[2]) - joint, target - joint)


func _turn(rig: FighterRig, bone: String, from: Vector3, to: Vector3) -> void:
	## Rotate a bone about its own origin so that `from` points along `to` (world).
	if from.length() < 0.0001 or to.length() < 0.0001:
		return
	var skeleton: Skeleton3D = rig.skeleton
	var index: int = skeleton.find_bone(bone)
	var to_local: Basis = skeleton.global_basis.orthonormalized().inverse()
	var swing: Quaternion = Quaternion(to_local * from.normalized(), to_local * to.normalized())
	_turned.append([skeleton, index, skeleton.get_bone_pose_rotation(index)])
	var pose: Transform3D = skeleton.get_bone_global_pose(index)
	pose.basis = Basis(swing) * pose.basis
	skeleton.set_bone_global_pose(index, pose)
