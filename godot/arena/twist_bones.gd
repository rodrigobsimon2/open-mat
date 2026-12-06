class_name TwistBones
extends RefCounted
## Spreads limb roll over the twist bones. The clips key 24 bones only; the
## twist bones (Bip ? UpArmTwis, ForeTwist, ThighTwis, CalfTwist, NeckTwist)
## carry about half of each limb's skin and stayed at rest, so the whole roll
## bunched up at the shoulder and the wrist (measured 29/11/2026: ForeTwist holds
## more skin weight than Forearm).
## Inference, not read from the original: the runtime code that drives these
## helper bones is not decoded. This is the usual Biped twist-link rule, half of
## the roll on the twist bone (all of it on the wrist and ankle: BODY_SHARE,
## measured), and it never moves the keyed child bones in the world (hands,
## feet, forearms stay where the clip puts them).
## Example:
##   var twist: TwistBones = TwistBones.new(rig.skeleton)
##   twist.restore()  # every frame, before the pose is sampled or captured
##   twist.apply()  # after the pose was sampled

const SHARE: float = 0.5
## Twist bone under a keyed limb bone: the limb bone gives up part of its roll.
const PROXIMAL: Array = [
	["Bip L UpperArm", "Bip L UpArmTwis"],
	["Bip R UpperArm", "Bip R UpArmTwis"],
	["Bip L Thigh", "Bip L ThighTwis"],
	["Bip R Thigh", "Bip R ThighTwis"],
]
## Share of the ragdoll's own twist bones (its "Wrist" and "Ankle" bodies).
## Measured on the running original (session3, 06/12/2026, animated target
## +0xfc of 768 arms and legs, engaged or not): the wrist turns about the
## forearm by -77..68 degrees and the hand never twists against it (largest
## departure 0.9 degrees), the ankle likewise under the foot (0.0): they carry
## all of the roll. With SHARE the hand's hinge chain chased a wrist that kept
## none of it while the hand kept all.
const BODY_SHARE: float = 1.0
## Twist bone above a keyed end bone: it takes this share of that bone's roll.
const DISTAL: Array = [
	["Bip L ForeTwist", "Bip L Hand", BODY_SHARE],
	["Bip R ForeTwist", "Bip R Hand", BODY_SHARE],
	["Bip L CalfTwist", "Bip L Foot", BODY_SHARE],
	["Bip R CalfTwist", "Bip R Foot", BODY_SHARE],
	["Bip NeckTwist", "Bip Head", SHARE],
]

var skeleton: Skeleton3D
var _links: Array[TwistLink] = []


class TwistLink:
	extends RefCounted
	var keyed: int
	var twist: int
	var proximal: bool
	var share: float
	var on_body: bool  # the twist bone is a ragdoll body (RagdollShapes.PART_BONES)
	var axis: Vector3
	var keyed_rest: Quaternion
	var twist_rest: Quaternion
	## The clip's own rotation of the keyed bone and what was written over it:
	## a held pose is not sampled again, and must not be twisted twice.
	var authored: Quaternion = Quaternion.IDENTITY
	var written: Quaternion = Quaternion.IDENTITY
	var seen: bool = false


func _init(target: Skeleton3D) -> void:
	skeleton = target
	for names: Array in PROXIMAL:
		_add_link(names[0], names[1], true, SHARE)
	for names: Array in DISTAL:
		_add_link(names[1], names[0], false, float(names[2]))


static func twist_about(rotation: Quaternion, axis: Vector3) -> Quaternion:
	## The part of `rotation` that turns around `axis` (swing-twist split).
	## Example: twist_about(Quaternion(Vector3.RIGHT, 0.4), Vector3.RIGHT) -> the same rotation
	var along: Vector3 = axis * Vector3(rotation.x, rotation.y, rotation.z).dot(axis)
	var twist: Quaternion = Quaternion(along.x, along.y, along.z, rotation.w)
	if twist.length_squared() < 0.000001:
		return Quaternion.IDENTITY
	twist = twist.normalized()
	return -twist if twist.w < 0.0 else twist


func link_count() -> int:
	return _links.size()


func restore() -> void:
	## Put the clip's own rotation back on the keyed bones before the pose is
	## sampled, blended or captured. A pose blend that started from a twisted
	## snapshot took the roll off twice: at every loop seam and transition start
	## the thigh turned and the foot jumped 30 cm (measured 29/11/2026 in the
	## rear naked choke and triangle holds).
	for link: TwistLink in _links:
		if link.seen and skeleton.get_bone_pose_rotation(link.keyed).is_equal_approx(link.written):
			skeleton.set_bone_pose_rotation(link.keyed, link.authored)
			skeleton.set_bone_pose_rotation(link.twist, link.twist_rest)
		link.seen = false


func apply(on_bodies: bool = true, others: bool = true) -> void:
	## Spread the roll. The ragdoll chases the wrist and ankle bones as spread
	## and then puts them on its bodies: apply(true, false) before it steps,
	## apply(false, true) after it showed the bodies.
	for link: TwistLink in _links:
		if not (on_bodies if link.on_body else others):
			continue
		var current: Quaternion = skeleton.get_bone_pose_rotation(link.keyed)
		if not link.seen or not current.is_equal_approx(link.written):
			link.authored = current
			link.seen = true
		if link.proximal:
			_spread_proximal(link)
		else:
			_spread_distal(link)


func _spread_proximal(link: TwistLink) -> void:
	## limb = rest * swing * roll: keep (1 - SHARE) of the roll on the limb bone
	## and give SHARE to its twist child, whose children end up where they were.
	var roll: Quaternion = twist_about(link.keyed_rest.inverse() * link.authored, link.axis)
	var part: Quaternion = Quaternion.IDENTITY.slerp(roll, link.share)
	link.written = link.authored * part.inverse()
	skeleton.set_bone_pose_rotation(link.keyed, link.written)
	skeleton.set_bone_pose_rotation(link.twist, part * link.twist_rest)


func _spread_distal(link: TwistLink) -> void:
	## end = roll * swing * rest in the twist bone's frame: the twist bone takes
	## SHARE of the roll and the end bone gives it back.
	var relative: Quaternion = link.authored * link.keyed_rest.inverse()
	var roll: Quaternion = twist_about(relative.inverse(), link.axis).inverse()
	var part: Quaternion = Quaternion.IDENTITY.slerp(roll, link.share)
	link.written = part.inverse() * link.authored
	skeleton.set_bone_pose_rotation(link.keyed, link.written)
	skeleton.set_bone_pose_rotation(link.twist, link.twist_rest * part)


func _add_link(keyed_name: String, twist_name: String, proximal: bool, share: float) -> void:
	var keyed: int = skeleton.find_bone(keyed_name)
	var twist: int = skeleton.find_bone(twist_name)
	if keyed < 0 or twist < 0:
		return
	var child: int = twist if proximal else keyed
	var parent: int = keyed if proximal else twist
	if skeleton.get_bone_parent(child) != parent:
		return  # a rig without this chain keeps the clip's pose
	var offset: Vector3 = skeleton.get_bone_rest(child).origin
	if offset.length() < 0.001:
		return
	var link: TwistLink = TwistLink.new()
	link.keyed = keyed
	link.twist = twist
	link.proximal = proximal
	link.share = share
	link.on_body = RagdollShapes.PART_BONES.has(twist_name)
	link.axis = offset.normalized()
	link.keyed_rest = skeleton.get_bone_rest(keyed).basis.get_rotation_quaternion()
	link.twist_rest = skeleton.get_bone_rest(twist).basis.get_rotation_quaternion()
	_links.append(link)
