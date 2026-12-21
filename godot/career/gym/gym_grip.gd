class_name GymGrip
extends RefCounted
## How the athlete holds the barbell or the kettlebell of the strength gym (operator
## 17/12/2026: "não tá pegando no kettlebell direito, as barras estão atravessando a
## perna do personagem", "muitos atravessamentos e gaps"). After the clip posed him:
##   1. pose_of(): the weight where the clip's hands are;
##   2. clear(): pushed out of his own body (the ragdoll's capsules, RagdollShapes);
##   3. within_reach(): pulled toward the shoulders until both arms can get to it (in
##      the swing the clip's arms are straight and 40 cm apart: the hands stayed 10 cm
##      short of the handle, operator 17/12/2026: "tá fantasma");
##   4. reach(): the two hands brought onto it by the two-bone solve of the grips
##      (LimbDepenetration) and the wrists turned so the fists close around it, undone
##      by restore() before the clip is sampled again.
## Mixamo's clips were made for another body and another weight, so the clip's hands
## alone leave the weight inside the thighs or the neck and the palms off it.
## Example:
##   grip.restore()
##   var pose: Transform3D = GymGrip.clear(rig, GymGrip.pose_of(rig, false), false)
##   bar.global_transform = pose
##   grip.reach(rig, pose, false, 1.0)

const BAR_RADIUS_M: float = 0.02
const BAR_HALF_M: float = 1.05
## The hands on the bar are never nearer or farther than this.
const BAR_HANDS_M: Vector2 = Vector2(0.4, 1.3)
const BELL_RADIUS_M: float = 0.09
## The bar's plates (VenueProps "gym-barbell" is 0.45 m tall).
const PLATE_RADIUS_M: float = 0.225
## From the palms down to the middle of the bell, and up to the top of its handle.
const BELL_DROP_M: float = 0.16
const HANDLE_TOP_M: float = 0.02
## The two fists side by side on the handle: each palm this far from its middle.
const BELL_HAND_M: float = 0.05
const CLEAR_M: float = 0.01
const PASSES: int = 4
## The joints of the middle finger: closed, the bar lies in the hollow between them.
const GRIP_BONES: PackedStringArray = ["Finger2", "Finger21", "Finger22"]
const MIN_REACH_M: float = 0.002
const REACH_PASSES: int = 8
## Later passes go this share of what is left: a nearly straight arm overshoots.
const DAMP: float = 0.6
## The arm is never asked to be straighter than this share of its length. At 0.94, and
## with half the palm counted in arm_reach(), the weight was pulled 6 cm toward the chest
## and a straight arm bent 65 degrees at the elbow through the whole kettlebell swing
## (operator 18/12/2026: "tá deformando"; now 26 at most, the clip 0).
const ARM_SHARE: float = 0.97
## The wrist turns the fist onto the handle no farther than this from the clip's hand.
const MAX_WRAP_RAD: float = 0.7
## Parts of RagdollShapes.PART_BONES the weight never collides with: the arms that hold
## it and, for the bell, the legs it swings between and the hips it swings under (kept
## out of the hips, the bell left the hands at the back of every swing).
const ARMS: PackedInt32Array = [15, 16, 17, 18, 19, 20, 21, 22, 25, 26]
const LEGS: PackedInt32Array = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 23, 24]
const ARM_CHAINS: Dictionary = {
	"L": ["Bip L UpperArm", "Bip L Forearm", "Bip L Hand"],
	"R": ["Bip R UpperArm", "Bip R Forearm", "Bip R Hand"],
}

var _limbs: LimbDepenetration = LimbDepenetration.new()
## [skeleton, bone, position, rotation, scale] of the arms before reach() moved them.
var _kept: Array = []


func restore() -> void:
	## Undoes reach(): before the rig samples its clip again. The whole pose of each
	## bone, not only the rotation the solve keeps: set_bone_global_pose() writes the
	## position and the scale too, and the left arm grew 8 cm over a session.
	_limbs.restore()
	for row: Array in _kept:
		var skeleton: Skeleton3D = row[0]
		skeleton.set_bone_pose_position(row[1], row[2])
		skeleton.set_bone_pose_rotation(row[1], row[3])
		skeleton.set_bone_pose_scale(row[1], row[4])
	_kept.clear()


func _keep(rig: FighterRig) -> void:
	if not _kept.is_empty():
		return
	for side: String in ARM_CHAINS:
		for bone: String in ARM_CHAINS[side]:
			var index: int = rig.skeleton.find_bone(bone)
			_kept.append([rig.skeleton, index, rig.skeleton.get_bone_pose_position(index), rig.skeleton.get_bone_pose_rotation(index), rig.skeleton.get_bone_pose_scale(index)])


static func palm(rig: FighterRig, side: String) -> Vector3:
	## The hollow of a hand, where what it holds lies (with the fist closed, inside it;
	## the knuckle alone left the bar across the back of the fingers).
	## Example: GymGrip.palm(rig, "L")
	var sum: Vector3 = Vector3.ZERO
	for bone: String in GRIP_BONES:
		sum += rig.get_bone_world_position("Bip %s %s" % [side, bone])
	return sum / GRIP_BONES.size()


static func arm_reach(rig: FighterRig, side: String) -> float:
	## How far from the shoulder that hand's hollow can get, metres.
	var shoulder: Vector3 = rig.get_bone_world_position(ARM_CHAINS[side][0])
	var elbow: Vector3 = rig.get_bone_world_position(ARM_CHAINS[side][1])
	var wrist: Vector3 = rig.get_bone_world_position(ARM_CHAINS[side][2])
	return (shoulder.distance_to(elbow) + elbow.distance_to(wrist)) * ARM_SHARE + wrist.distance_to(palm(rig, side))


static func within_reach(rig: FighterRig, pose: Transform3D, bell: bool) -> Transform3D:
	## The same pose pulled toward the shoulders until both hands get to their places.
	var out: Transform3D = pose
	var chest: Vector3 = (rig.get_bone_world_position(ARM_CHAINS["L"][0]) + rig.get_bone_world_position(ARM_CHAINS["R"][0])) * 0.5
	for _pass: int in PASSES:
		var places: Dictionary = holds(rig, out, bell)
		var short: float = 0.0
		for side: String in ARM_CHAINS:
			short = maxf(short, rig.get_bone_world_position(ARM_CHAINS[side][0]).distance_to(places[side]) - arm_reach(rig, side))
		if short <= 0.0:
			break
		out.origin += (chest - out.origin).normalized() * (short if bell else short + 0.005)
	return out


static func pose_of(rig: FighterRig, bell: bool) -> Transform3D:
	## The weight between the clip's two palms: X along them (right to left), Y toward
	## the arms. The bar's origin is its middle; the bell's, the top of its handle.
	var left: Vector3 = palm(rig, "L")
	var right: Vector3 = palm(rig, "R")
	var elbows: Vector3 = (rig.get_bone_world_position("Bip L Forearm") + rig.get_bone_world_position("Bip R Forearm")) * 0.5
	var middle: Vector3 = (left + right) * 0.5
	var across: Vector3 = (left - right).normalized()
	if bell:
		# Both fists are on one handle, a few centimetres apart: the line between them
		# is noise, and the bell and the wrists turned with it (operator 18/12/2026:
		# "tá deformando também nos exercícios com kettlebell"). The handle lies along
		# the shoulders instead.
		across = (rig.get_bone_world_position(ARM_CHAINS["L"][0]) - rig.get_bone_world_position(ARM_CHAINS["R"][0])).normalized()
	var up: Vector3 = elbows - middle
	up = (up - across * up.dot(across)).normalized()
	var front: Vector3 = across.cross(up).normalized()
	if front.is_zero_approx():
		return Transform3D(Basis.IDENTITY, middle)  # hands on the elbows' line
	return Transform3D(Basis(across, up, front), middle + up * (HANDLE_TOP_M if bell else 0.0))


static func shape(pose: Transform3D, bell: bool) -> Array:
	## What collides with his body: [from, to, radius].
	if bell:
		var middle: Vector3 = pose.origin - pose.basis.y * (BELL_DROP_M + HANDLE_TOP_M)
		return [middle, middle, BELL_RADIUS_M]
	return [pose.origin - pose.basis.x * BAR_HALF_M, pose.origin + pose.basis.x * BAR_HALF_M, BAR_RADIUS_M]


static func lowest(pose: Transform3D, bell: bool) -> float:
	## The height of the weight's lowest point (the bell's belly, the rim of the bar's
	## plates). Example: lowest(rest, true) -> 0.0 for a bell standing on the floor
	var solid: Array = shape(pose, bell)
	return minf((solid[0] as Vector3).y, (solid[1] as Vector3).y) - (BELL_RADIUS_M if bell else PLATE_RADIUS_M)


static func _deepest(rig: FighterRig, pose: Transform3D, bell: bool) -> Array:
	## [depth, the way out] of the part of his body the weight is deepest in.
	var solid: Array = shape(pose, bell)
	var worst: Array = [-CLEAR_M, Vector3.ZERO]
	for capsule: Array in RagdollShapes.world_capsules(rig):
		if int(capsule[0]) in ARMS or (bell and int(capsule[0]) in LEGS):
			continue
		var near: PackedVector3Array = Geometry3D.get_closest_points_between_segments(solid[0], solid[1], capsule[1], capsule[2])
		var apart: Vector3 = near[0] - near[1]
		var depth: float = float(solid[2]) + float(capsule[3]) - apart.length()
		if depth > float(worst[0]) and apart.length() > 0.0001:
			worst = [depth, apart.normalized()]
	return worst


static func sink(rig: FighterRig, pose: Transform3D, bell: bool) -> float:
	## How deep the weight is in his body, metres (0 = clear).
	return maxf(0.0, float(_deepest(rig, pose, bell)[0]))


static func clear(rig: FighterRig, pose: Transform3D, bell: bool) -> Transform3D:
	## The same pose moved out of his body, CLEAR_M off the skin.
	var out: Transform3D = pose
	for _pass: int in PASSES:
		var worst: Array = _deepest(rig, out, bell)
		if float(worst[0]) <= -CLEAR_M + 0.0001:
			break
		out.origin += (worst[1] as Vector3) * (float(worst[0]) + CLEAR_M)
	return out


static func held(rig: FighterRig, bell: bool) -> Transform3D:
	## Where the weight is in the clip's hands: out of his body and within both arms'
	## reach (the one undoes a little of the other, so twice).
	var pose: Transform3D = pose_of(rig, bell)
	for _pass: int in 2:
		pose = clear(rig, within_reach(rig, pose, bell), bell)
	return pose


static func holds(rig: FighterRig, pose: Transform3D, bell: bool) -> Dictionary:
	## Where each palm goes on the weight: {"L": point, "R": point}.
	var half: float = BELL_HAND_M
	if not bell:
		half = clampf(palm(rig, "L").distance_to(palm(rig, "R")), BAR_HANDS_M.x, BAR_HANDS_M.y) * 0.5
	var handle: Vector3 = pose.origin - pose.basis.y * (HANDLE_TOP_M if bell else 0.0)
	return {"L": handle + pose.basis.x * half, "R": handle - pose.basis.x * half}


static func gap(rig: FighterRig, pose: Transform3D, bell: bool) -> float:
	## The farther of the two palms from its place on the weight, metres.
	var places: Dictionary = holds(rig, pose, bell)
	return maxf(palm(rig, "L").distance_to(places["L"]), palm(rig, "R").distance_to(places["R"]))


func reach(rig: FighterRig, pose: Transform3D, bell: bool, weight: float) -> void:
	## Brings the hands onto the weight; `weight` 0..1 is how much of the way. In passes:
	## each solve moves the wrist, and the hand ahead of it turns with it. All the way
	## there, the wrists turn so the knuckles lie along the bar or the handle.
	_keep(rig)
	var places: Dictionary = holds(rig, pose, bell)
	var refine := smoothstep(0.75, 1.0, weight)
	for step: int in REACH_PASSES if refine > 0.0 else 1:
		for side: String in ARM_CHAINS:
			var gap: Vector3 = places[side] - palm(rig, side)
			var fraction := weight if step == 0 else DAMP * refine
			_reach(rig, ARM_CHAINS[side], gap * fraction, weight if step == 0 else 0.0)
			if step == 0:
				_wrap(rig, side, pose.basis.x, weight)


func _wrap(rig: FighterRig, side: String, axis: Vector3, weight: float) -> void:
	## Turns the hand about the wrist so its knuckle line lies along `axis`.
	var knuckles: Vector3 = rig.get_bone_world_position("Bip %s Finger4" % side) - rig.get_bone_world_position("Bip %s Finger1" % side)
	var along: Vector3 = axis if knuckles.dot(axis) >= 0.0 else -axis
	var off: float = knuckles.angle_to(along)
	if off > MAX_WRAP_RAD * weight:
		along = knuckles.normalized().slerp(along.normalized(), MAX_WRAP_RAD * weight / off)  # a wrist bends so far
	_limbs._turn(rig, "Bip %s Hand" % side, knuckles, along)


func _reach(rig: FighterRig, chain: Array, move: Vector3, support: float = 0.0) -> void:
	if move.length() < MIN_REACH_M:
		return
	var root: Vector3 = rig.get_bone_world_position(chain[0])
	var middle: Vector3 = rig.get_bone_world_position(chain[1])
	var target: Vector3 = rig.get_bone_world_position(chain[2]) + move
	# Near extension the elbow can cross the shoulder-wrist axis in one
	# frame. Bias the first solve outward and back, then refine the grip.
	var hint := middle + move * 0.5
	if support > 0.0:
		var outward := Vector3.RIGHT if chain == ARM_CHAINS["L"] else Vector3.LEFT
		if rig.current_clip().begins_with("MX_SQUAT"):
			support *= smoothstep(0.72, 0.96, root.distance_to(target - move) / (root.distance_to(middle) + middle.distance_to(target - move)))
		hint += rig.global_basis * (outward - Vector3.BACK * 0.6) * 0.09 * support * smoothstep(MIN_REACH_M, 0.018, move.length())
	var joint: Vector3 = LimbDepenetration.bend(root, hint, target, root.distance_to(middle), middle.distance_to(target - move))
	_limbs._turn(rig, chain[0], middle - root, joint - root)
	_limbs._turn(rig, chain[1], rig.get_bone_world_position(chain[2]) - joint, target - joint)


static func shift_to(rig: FighterRig, clip: String) -> Vector3:
	## How far the rig moves so the pelvis stays where it is when `clip` takes over from
	## the one playing. Example: rig.position += GymGrip.shift_to(rig, "MX_IDLE")
	return root_at(rig, rig.current_clip(), rig.current_position()) - root_at(rig, clip, 0.0)


static func root_at(rig: FighterRig, clip: String, time_sec: float) -> Vector3:
	## Where a clip carries the pelvis from the rig's origin at `time_sec`, in world axes.
	## Every Mixamo clip starts with the pelvis over the origin, so from one clip to the
	## next the body jumped (the snatch, 26 cm): GymSession moves the rig by the
	## difference.
	## Example: GymGrip.root_at(rig, "MX_SNATCH_START", 4.5) -> about (0, 0.35, -0.26)
	var skeleton: Skeleton3D = rig.skeleton
	var clip_data: Animation = rig.anim_player.get_animation(clip)
	var chain: PackedInt32Array = []
	var bone: int = skeleton.find_bone("Bip Pelvis")
	while bone >= 0:
		chain.insert(0, bone)
		bone = skeleton.get_bone_parent(bone)
	var pose: Transform3D = Transform3D.IDENTITY
	for link: int in chain:
		var rest: Transform3D = skeleton.get_bone_rest(link)
		var path: NodePath = NodePath("Skeleton3D:" + skeleton.get_bone_name(link))
		var moved: int = clip_data.find_track(path, Animation.TYPE_POSITION_3D)
		var turned: int = clip_data.find_track(path, Animation.TYPE_ROTATION_3D)
		var at: Vector3 = clip_data.position_track_interpolate(moved, time_sec) if moved >= 0 else rest.origin
		var facing: Basis = Basis(clip_data.rotation_track_interpolate(turned, time_sec)) if turned >= 0 else rest.basis
		pose = pose * Transform3D(facing, at)
	return skeleton.global_transform * pose.origin - rig.global_position
