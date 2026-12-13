class_name SkinSeparation
extends RefCounted
## Takes a limb out of the other fighter's skin after the ragdoll was drawn
## (operator 11/12/2026: "nos 100kg também tem atravessamentos e nas
## finalizações"). Measured over the holds with tools/measure_skin_crossing.gd:
## the hands sank 5-8 cm into the other's trunk (omoplata, guillotine, mount),
## the feet 7 cm into the armpit (inside heel hook) and the thighs 8-10 cm into
## each other (toe hold). The clips let those pairs touch (event 253) or the
## ragdoll's drive holds the hand against the clip, so the bodies stay there.
## Inference, not read from the original: the original draws the ragdoll as it
## is. This is a visual pass on the skeleton, after the physics and before the
## mat contact, and it never feeds the ragdoll's target (as MatContact).
## The capsules are the simulated ones (original size plus HumanColliders'
## margin). Where two of them sink more than TOLERANCE_M, the arm or leg that
## owns one of them swings about its shoulder or hip until it is out; when both
## belong to limbs each gives half, and the trunk, neck and head never move.
## Example:
##   skin_separation.restore()  # every tick, before the rigs sample their clips
##   skin_separation.apply(fighter_a, fighter_b)  # after the ragdolls were shown

## Skin takes this much of a pressed contact: a grip or a shin on the face.
const TOLERANCE_M: float = 0.006
const PASSES: int = 3
const OWN_EXTRA_PASSES: int = 3
## Most each fighter slides in one tick to get the trunks and heads apart.
const MAX_SHIFT_M: float = 0.06
## A settled hold repeats the last evaluation for this many ticks: a full one costs
## 2-7 ms (measured 11/12/2026), the replay a few hundred microseconds.
const REPLAY_TICKS: int = 3
## Most a limb turns about its root in one tick, over all its contacts.
const MAX_TURN_RAD: float = 0.6
## Contacts nearer the shoulder or hip than this turn the limb too little.
const MIN_LEVER_M: float = 0.08
## Tried 11/12/2026: growing every capsule by 1 cm (the cloth over the skin) made the
## skin worse in the mirrored holds (omoplata 24 -> 1.246, gogoplata 396 -> 1.374
## vertices inside): more contacts, and the limbs chase each other.
## A normal this vertical means one side is pushed into the mat: the other moves.
const VERTICAL_NORMAL: float = 0.5
## Limb of each RagdollShapes part: 0 left arm, 1 right arm, 2 left leg, 3 right
## leg, -1 trunk, neck, head and clavicles. Tried 11/12/2026: letting the head tilt
## about the neck (cap 7 and 17 degrees) cut the hugging guillotine 317 -> 113 and
## the piggyback choke 791 -> 609 vertices inside, but the plain guillotine went
## 26 -> 467 and the naked choke 396 -> 593: the head's capsule is not its skin.
const LIMB_OF_PART: PackedInt32Array = [
	-1, -1, 2, 3, 2, 3, 2, 3, 2, 3, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0, 1, 0, 1, 2, 3, 0, 1
]
## Parts of one fighter that meet in a hold: hand and hand, hand and forearm, foot and
## the other leg. [part, part]: 21/22 hands, 19/20 forearms, 6/7 feet, 2-5 thighs and calves.
const OWN_PAIRS: Array = [[21, 22], [21, 20], [22, 19], [6, 5], [7, 4], [6, 3], [7, 2], [6, 7]]
## The own pairs that make a hold what it is: hands clasped (kimura, triangle, RNC) and a
## foot against the other leg (triangle, figure-four). Freezing every own pair froze arms
## that merely cross and took the separation away from most holds (it was the tighter end cap, not the freeze, that took the total from 2.796 to 6.2k).
const LOCK_PAIRS: Array = [[21, 22], [6, 5], [7, 4], [6, 3], [7, 2]]
## Hands and wrists: what a clasp holds on to (the kimura's grip on the wrist).
const GRIP_PARTS: Array = [21, 22, 25, 26]
## Hinge bone of the distal parts: a hand or forearm turns about the elbow, a foot or
## calf about the knee, to leave a pair of the fighter's own parts without moving the
## arm or leg that holds the clasp or the lock (the kimura's hands, the triangle's foot).
const DISTAL_JOINT: Dictionary = {
	4: "Bip L Calf", 6: "Bip L Calf", 8: "Bip L Calf", 23: "Bip L Calf",
	5: "Bip R Calf", 7: "Bip R Calf", 9: "Bip R Calf", 24: "Bip R Calf",
	19: "Bip L Forearm", 21: "Bip L Forearm", 25: "Bip L Forearm",
	20: "Bip R Forearm", 22: "Bip R Forearm", 26: "Bip R Forearm",
}
## Most a hand or foot turns about its hinge in one tick.
const MAX_BEND_RAD: float = 0.25
## A clasp or a lock that is open by more than this is closed again.
const CLOSE_M: float = 0.002
## Above this height a hand or foot can go down to leave its own leg or arm: the mat is far.
const MAT_NEAR_M: float = 0.12
const MIN_BEND_LEVER_M: float = 0.06
const LIMB_ROOTS: PackedStringArray = ["Bip L UpperArm", "Bip R UpperArm", "Bip L Thigh", "Bip R Thigh"]
const LIMB_ENDS: PackedStringArray = ["Bip L Hand", "Bip R Hand", "Bip L Foot", "Bip R Foot"]
## A limb swings no further than this at its end (hand or foot): swinging a thigh out
## of the other leg by 34 degrees threw the foot 40 cm and opened the grip on it
## (toe hold, operator 11/12/2026: "dá pra ver gaps"); what is left sunk after
## that is the pair's to slide.
const MAX_END_M: float = 0.12
## Pairs of parts this near (skin to skin) are touching in the hold and stay so:
## a slide that opens a touching pair past GAP_TOL costs like a sink of that size
## (the piggyback choke's slide left the rider floating on the other's back).
const GAP_RANGE: float = 0.03
const GAP_TOL: float = 0.012
const GAP_WEIGHT: float = 1.0
## Fractions of the slide tried; the one with the lowest cost stays.
const SPREAD_SCALES: PackedFloat32Array = [1.0, 0.5, 0.25]

## Per part: [centre, radius] of a sphere round its capsules in the bone frame
## (unscaled), then its capsules as [from, to, radius].
static var _parts: Array = []

var _turned: Array = []  # [skeleton, bone, rotation or position] undone by restore()
var _ops: Array = []  # [skeleton, bone, world axis or move, angle], one per entry of _turned
var _cached: Array = []  # the ops of the last full evaluation, replayed while the hold is still
var _age: int = REPLAY_TICKS  # ticks since that evaluation
var _margins: Dictionary = {}  # skeleton instance id -> PackedFloat32Array per part
var _bone_cache: Dictionary = {}  # skeleton instance id -> bone index of each part
var _frozen: Dictionary = {}  # fighter * 8 + limb of an arm or leg in a clasp or a lock of its own


class Contact:
	extends RefCounted
	var rig: int  # index of the fighter whose part `part` sank
	var other_rig: int = 1  # the fighter the other part belongs to (the same one for a pair of his own)
	var part: int
	var other: int
	var depth: float
	var normal: Vector3  # from the other fighter's capsule towards this one
	var point: Vector3  # on this part's capsule axis, world
	var other_point: Vector3  # the same on the other fighter's capsule


func restore() -> void:
	_undo_to(0)


func _undo_to(mark: int) -> void:
	## Newest first, as LimbDepenetration: a bone turned twice ends where it began.
	for at: int in range(_turned.size() - 1, mark - 1, -1):
		var entry: Array = _turned[at]
		if not is_instance_valid(entry[0]):
			continue
		if entry[2] is Vector3:
			(entry[0] as Skeleton3D).set_bone_pose_position(entry[1], entry[2])
		else:
			(entry[0] as Skeleton3D).set_bone_pose_rotation(entry[1], entry[2])
	_turned.resize(mark)
	_ops.resize(mark)


static func excess(contacts: Array[Contact]) -> float:
	## Sum of the squared sink past the tolerance: deep contacts weigh most.
	## Example: excess([]) -> 0.0
	var total: float = 0.0
	for contact: Contact in contacts:
		# A fighter's own pairs count: leaving them out let the legs open the triangle's
		# lock and put the foot 10 cm into the other calf (11/12/2026).
		if contact.depth > TOLERANCE_M:
			total += (contact.depth - TOLERANCE_M) * (contact.depth - TOLERANCE_M)
	return total


static func key_of(contact: Contact) -> int:
	## One number per pair of parts and fighters. Example: key_of(c) == key_of(c)
	var parts: int = RagdollShapes.PART_COUNT
	return ((contact.rig * 2 + contact.other_rig) * parts + contact.part) * parts + contact.other


static func counts(contact: Contact) -> bool:
	## A pair counts once: the first fighter's side of a pair between the two, or
	## either side of a pair of one fighter's own parts.
	return contact.rig == 0 or contact.rig == contact.other_rig


static func tracked_of(contacts: Array[Contact]) -> PackedInt32Array:
	## The pairs of parts touching (within GAP_TOL) or sunk, keyed by key_of(): the
	## fighters' own hands, feet and legs too, so a clasp or a lock stays closed.
	var keys: PackedInt32Array = PackedInt32Array()
	for contact: Contact in contacts:
		if counts(contact) and contact.depth > -GAP_TOL:
			keys.append(key_of(contact))
	return keys


static func score(contacts: Array[Contact], tracked: PackedInt32Array) -> float:
	## What a pose costs: the squared sink past the tolerance, plus the squared gap
	## past GAP_TOL of every pair that was touching (`tracked`, from the first pose).
	## Example: score(contacts, tracked_of(contacts)) == excess(contacts)
	var now: Dictionary = {}
	for contact: Contact in contacts:
		if counts(contact):
			now[key_of(contact)] = contact.depth
	var gaps: float = 0.0
	for key: int in tracked:
		var open: float = -float(now.get(key, -GAP_RANGE - 0.07)) - GAP_TOL
		if open > 0.0:
			gaps += open * open
	return excess(contacts) + GAP_WEIGHT * gaps


func apply(first: FighterRig, second: FighterRig, settled: bool = false) -> void:
	## `settled`: no clip is changing, so the last evaluation can be replayed for
	## REPLAY_TICKS ticks instead of measured again.
	## First the limbs swing out; then, if the pair still sinks, the two fighters slide
	## apart and the limbs get one more pass. Each step stays only if it lowers
	## `excess`, so a limb pushed out of one body into another is taken back.
	## Example: apply(fighter_a, fighter_b) -> deepest limb sink back to ~1 cm
	if OS.get_environment("SKIN_SEPARATION") == "0":  # measuring tools: the ragdoll as it is
		return
	if settled and _age < REPLAY_TICKS:
		_age += 1
		_replay()
		return
	_age = 0
	var rigs: Array[FighterRig] = [first, second]
	var spent: Dictionary = {}  # skeleton id * 8 + limb -> radians turned this tick
	var start: int = _turned.size()
	_evaluate(rigs, spent)
	_cached = _ops.slice(start)


func _replay() -> void:
	_apply_ops(_cached.duplicate())


func _apply_ops(ops: Array) -> void:
	for op: Array in ops:
		if not is_instance_valid(op[0]):
			continue
		if op[2] is Vector3 and op[3] == 0.0:
			_move_root(op[0], op[1], op[2])
		else:
			_turn(op[0], op[1], op[2], op[3])


func _evaluate(rigs: Array[FighterRig], spent: Dictionary) -> void:
	var contacts: Array[Contact] = contacts_between(rigs)
	if excess(contacts) <= 0.0:
		return
	var tracked: PackedInt32Array = tracked_of(contacts)
	_freeze_holds(contacts)
	contacts = _settle_own(rigs, contacts, spent)
	var start: int = _turned.size()
	var best: float = excess(contacts)
	contacts = _swing_out(rigs, contacts, PASSES, spent)
	if excess(contacts) > best:  # a limb pushed out of one body went into another
		_undo_to(start)
		contacts = contacts_between(rigs)
	best = score(contacts, tracked)  # from here on a gap opened costs too
	if OS.get_environment("SKIN_SPREAD") == "0":  # limbs only (measuring)
		return
	var base: int = _turned.size()
	var winner: Array = []
	for scale: float in SPREAD_SCALES:
		if not _spread(rigs, contacts, scale):
			break
		var trial: float = score(_swing_out(rigs, contacts_between(rigs), 1, spent.duplicate()), tracked)
		if trial < best:
			best = trial
			winner = _ops.slice(base)
		_undo_to(base)
	_apply_ops(winner)


func _settle_own(rigs: Array[FighterRig], contacts: Array[Contact], spent: Dictionary) -> Array[Contact]:
	## First the hands and feet leave their own arms and legs, or come back to a clasp or
	## lock that opened, on their own guard: a foot goes out of the other calf about half
	## the way each pass, and the other contacts must not decide whether the lock stays
	## closed (the mirrored triangle kept the foot 11 cm inside the calf).
	if not _own_trouble(contacts):
		return contacts
	var start: int = _turned.size()
	var before: float = excess(contacts)
	for _pass: int in range(PASSES + OWN_EXTRA_PASSES):
		for contact: Contact in contacts:
			if _is_lock(contact) and (contact.depth > TOLERANCE_M or _open_lock(contact)):
				_push(rigs, contact, spent)
		contacts = contacts_between(rigs)
		if not _own_trouble(contacts):
			break
	if excess(contacts) > before:
		_undo_to(start)
		return contacts_between(rigs)
	return contacts


static func _own_trouble(contacts: Array[Contact]) -> bool:
	for contact: Contact in contacts:
		if _is_lock(contact) and (contact.depth > TOLERANCE_M or _open_lock(contact)):
			return true
	return false


func _freeze_holds(contacts: Array[Contact]) -> void:
	## An arm or a leg touching another of the fighter's own (hands clasped, a foot
	## behind the other knee) is what the hold is: it is not swung (operator
	## 11/12/2026: the kimura's hands did not meet and the triangle did not close).
	_frozen.clear()
	for contact: Contact in contacts:
		if _is_lock(contact) and contact.depth > -GAP_TOL:
			_frozen[contact.rig * 8 + LIMB_OF_PART[contact.part]] = true
			_frozen[contact.rig * 8 + LIMB_OF_PART[contact.other]] = true
	# What the clasped hands hold (the wrist in a kimura) stays in the grip: it came
	# 3 cm out of it when the other fighter's arm swung away from his own contacts.
	for contact: Contact in contacts:
		var held: int = LIMB_OF_PART[contact.other]
		if contact.rig != contact.other_rig and held >= 0 and contact.part in GRIP_PARTS and contact.depth > -GAP_TOL and _frozen.has(contact.rig * 8 + LIMB_OF_PART[contact.part]):
			_frozen[contact.other_rig * 8 + held] = true


func _swing_out(rigs: Array[FighterRig], contacts: Array[Contact], passes: int, spent: Dictionary) -> Array[Contact]:
	## `passes` rounds of pushing every sunk limb out; the contacts left.
	for _pass: int in range(passes):
		if contacts.is_empty():
			break
		for contact: Contact in contacts:
			if (contact.depth > TOLERANCE_M and LIMB_OF_PART[contact.part] >= 0) or _open_lock(contact):
				_push(rigs, contact, spent)
		contacts = contacts_between(rigs)
	return contacts


func _spread(rigs: Array[FighterRig], contacts: Array[Contact], scale: float) -> bool:
	## Moves the two fighters apart by the typical sink of all their contacts, the
	## trunks and heads too, which no limb can swing out of (operador 11/12/2026:
	## guilhotina e gogoplata). Flat, half each; up for the one pushed up, never down.
	var push: Vector3 = Vector3.ZERO
	var weight: float = 0.0
	for contact: Contact in contacts:
		if contact.rig == 0 and contact.other_rig == 1 and contact.depth > TOLERANCE_M:
			var over: float = contact.depth - TOLERANCE_M
			push += contact.normal * over * over
			weight += over
	if weight <= 0.0:
		return false
	var shift: Vector3 = push / weight * scale  # from the second fighter towards the first
	var flat: Vector3 = Vector3(shift.x, 0.0, shift.z) * 0.5
	var up: Vector3 = Vector3.UP * absf(shift.y)
	_slide(rigs[0], (flat + (up if shift.y > 0.0 else Vector3.ZERO)).limit_length(MAX_SHIFT_M))
	_slide(rigs[1], (-flat + (up if shift.y < 0.0 else Vector3.ZERO)).limit_length(MAX_SHIFT_M))
	return true


func _slide(rig: FighterRig, world_move: Vector3) -> void:
	## Move the whole skeleton by `world_move`, through its root bone.
	_move_root(rig.skeleton, rig.skeleton.find_bone("Bip"), world_move)


func _move_root(skeleton: Skeleton3D, root_bone: int, world_move: Vector3) -> void:
	var parent_basis: Basis = (skeleton.global_transform * skeleton.get_bone_global_pose(skeleton.get_bone_parent(root_bone))).basis
	_turned.append([skeleton, root_bone, skeleton.get_bone_pose_position(root_bone)])
	_ops.append([skeleton, root_bone, world_move, 0.0])
	skeleton.set_bone_pose_position(root_bone, skeleton.get_bone_pose_position(root_bone) + parent_basis.inverse() * world_move)


func contacts_between(rigs: Array[FighterRig]) -> Array[Contact]:
	## Every pair of simulated capsules that sink or lie within GAP_RANGE, both ways,
	## deepest first (a gap has a negative depth). Example: contacts_between([a, b])[0].depth -> 0.07
	var first: Array = _placed(rigs[0])
	var second: Array = _placed(rigs[1])
	var found: Array[Contact] = []
	for i: int in range(RagdollShapes.PART_COUNT):
		var a: Array = first[i]
		for j: int in range(RagdollShapes.PART_COUNT):
			var b: Array = second[j]
			var reach: float = float(a[1]) + float(b[1])
			if (a[0] as Vector3).distance_squared_to(b[0]) <= reach * reach:
				_collide(a, b, i, j, found)
	for index: int in range(2):
		_collide_own(index, [first, second][index], found)
	found.sort_custom(func(x: Contact, y: Contact) -> bool: return x.depth > y.depth)
	return found


static func _collide_own(index: int, placed: Array, found: Array[Contact]) -> void:
	## The pairs of one fighter's own limbs that meet in holds (operator 11/12/2026:
	## the kimura's hands must touch, the triangle's foot must not go through the
	## knee): counted like any other, so a step cannot open a clasp or close a lock
	## into the leg.
	for pair: Array in OWN_PAIRS:
		var a: Array = placed[pair[0]]
		var b: Array = placed[pair[1]]
		var reach: float = float(a[1]) + float(b[1])
		if (a[0] as Vector3).distance_squared_to(b[0]) > reach * reach:
			continue
		var start: int = found.size()
		_collide(a, b, pair[0], pair[1], found)
		for at: int in range(start, found.size()):
			found[at].rig = index
			found[at].other_rig = index


static func _collide(a: Array, b: Array, i: int, j: int, found: Array[Contact]) -> void:
	## The deepest of the capsules of part i of the first fighter and part j of the
	## second, added for both sides when it sinks past TOLERANCE_M.
	var deepest: Contact = null
	var caps_b: Array = _capsules_of(b)
	for cap_a: Array in _capsules_of(a):
		for cap_b: Array in caps_b:
			var contact: Contact = _depth(cap_a, cap_b)
			if contact != null and (deepest == null or contact.depth > deepest.depth):
				deepest = contact
	if deepest == null:
		return
	deepest.rig = 0
	deepest.part = i
	deepest.other = j
	found.append(deepest)
	var mirrored: Contact = Contact.new()
	mirrored.rig = 1
	mirrored.other_rig = 0
	mirrored.part = j
	mirrored.other = i
	mirrored.depth = deepest.depth
	mirrored.normal = -deepest.normal
	mirrored.point = deepest.other_point
	mirrored.other_point = deepest.point
	found.append(mirrored)


static func _depth(cap_a: Array, cap_b: Array) -> Contact:
	## [from, to, radius] world capsules; null unless they sink or lie within GAP_RANGE.
	## `depth` is negative for a gap.
	var nearest: PackedVector3Array = Geometry3D.get_closest_points_between_segments(
		cap_a[0], cap_a[1], cap_b[0], cap_b[1]
	)
	var gap: Vector3 = nearest[0] - nearest[1]
	var depth: float = float(cap_a[2]) + float(cap_b[2]) - gap.length()
	if depth <= -GAP_RANGE:
		return null
	var contact: Contact = Contact.new()
	contact.depth = depth
	contact.normal = gap.normalized() if gap.length() > 0.0001 else Vector3.UP
	contact.point = nearest[0]
	contact.other_point = nearest[1]
	return contact


func _placed(rig: FighterRig) -> Array:
	## Per part: [centre, radius, capsules (null until a neighbour needs them), pose,
	## scale, margin, local capsules], radii with the margin.
	var skeleton: Skeleton3D = rig.skeleton
	var scale: float = skeleton.global_basis.get_scale().x
	var margins: PackedFloat32Array = _margins_of(rig)
	var bones: PackedInt32Array = _bones_of(skeleton)
	var placed: Array = []
	for part: int in range(RagdollShapes.PART_COUNT):
		var local: Array = _local_part(part)
		var pose: Transform3D = skeleton.global_transform * skeleton.get_bone_global_pose(bones[part])
		placed.append([pose * ((local[0] as Vector3) * scale), float(local[1]) * scale + margins[part], null, pose, scale, margins[part], local[2]])
	return placed


static func _capsules_of(entry: Array) -> Array:
	## The world capsules [from, to, radius] of a placed part, made on first use.
	if entry[2] != null:
		return entry[2]
	var pose: Transform3D = entry[3]
	var scale: float = entry[4]
	var caps: Array = []
	for cap: Array in entry[6]:
		caps.append([pose * ((cap[0] as Vector3) * scale), pose * ((cap[1] as Vector3) * scale), float(cap[2]) * scale + float(entry[5])])
	entry[2] = caps
	return caps


func _bones_of(skeleton: Skeleton3D) -> PackedInt32Array:
	var id: int = skeleton.get_instance_id()
	if not _bone_cache.has(id):
		var bones: PackedInt32Array = PackedInt32Array()
		for part: int in range(RagdollShapes.PART_COUNT):
			bones.append(skeleton.find_bone(RagdollShapes.PART_BONES[part]))
		_bone_cache[id] = bones
	return _bone_cache[id]


func _margins_of(rig: FighterRig) -> PackedFloat32Array:
	var id: int = rig.skeleton.get_instance_id()
	if not _margins.has(id):
		var margins: PackedFloat32Array = PackedFloat32Array()
		for part: int in range(RagdollShapes.PART_COUNT):
			margins.append(HumanColliders.margin_m(rig, part))
		_margins[id] = margins
	return _margins[id]


static func _local_part(part: int) -> Array:
	if _parts.is_empty():
		_parts = _build_parts()
	return _parts[part]


static func _build_parts() -> Array:
	var caps: Array = []
	caps.resize(RagdollShapes.PART_COUNT)
	for part: int in range(RagdollShapes.PART_COUNT):
		caps[part] = []
	for capsule: Array in RagdollShapes.local_capsules():
		(caps[int(capsule[0])] as Array).append([capsule[1], capsule[2], capsule[3]])
	var parts: Array = []
	for part: int in range(RagdollShapes.PART_COUNT):
		parts.append(_sphere_round(caps[part]))
	return parts


static func _sphere_round(caps: Array) -> Array:
	var centre: Vector3 = Vector3.ZERO
	for cap: Array in caps:
		centre += ((cap[0] as Vector3) + (cap[1] as Vector3)) * 0.5
	centre = centre / maxf(float(caps.size()), 1.0)
	var radius: float = 0.0
	for cap: Array in caps:
		var far: float = maxf(centre.distance_to(cap[0]), centre.distance_to(cap[1]))
		radius = maxf(radius, far + float(cap[2]))
	return [centre, radius, caps]


func _push(rigs: Array[FighterRig], contact: Contact, spent: Dictionary) -> bool:
	var limb: int = LIMB_OF_PART[contact.part]
	if contact.rig == contact.other_rig:
		return _is_lock(contact) and _bend_own(rigs[contact.rig], contact, spent)
	if _frozen.has(contact.rig * 8 + limb):
		return false
	var share: float = _share(contact)
	var other_limb: int = LIMB_OF_PART[contact.other]
	if other_limb >= 0 and _frozen.has(contact.other_rig * 8 + other_limb) and share > 0.0:
		if contact.other in GRIP_PARTS:
			return false  # the clasped hands hold this arm or leg: it stays in the grip
		share = 1.0  # the other side is held where it is
	var move: Vector3 = contact.normal * ((contact.depth - TOLERANCE_M) * share)
	move.y = maxf(move.y, 0.0)  # never into the mat
	return _swing(rigs[contact.rig], limb, contact.point, move, spent)


static func _is_lock(contact: Contact) -> bool:
	## One of LOCK_PAIRS, on one fighter, whichever part is named first. Bending a hand
	## off its own forearm pulled the clasped hands apart (the mirrored side kimura).
	return contact.rig == contact.other_rig and ([contact.part, contact.other] in LOCK_PAIRS or [contact.other, contact.part] in LOCK_PAIRS)


static func _open_lock(contact: Contact) -> bool:
	## Hands or a foot and the other leg of one fighter, a little apart: the kimura's
	## hands that no longer meet (operator 11/12/2026).
	return _is_lock(contact) and contact.depth < -CLOSE_M


func _bend_own(rig: FighterRig, contact: Contact, spent: Dictionary) -> bool:
	## Out of a pair of the fighter's own parts by turning the hand or foot about its
	## elbow or knee, half each when both are distal.
	if not DISTAL_JOINT.has(contact.part):
		return false
	var skeleton: Skeleton3D = rig.skeleton
	var joint: int = skeleton.find_bone(str(DISTAL_JOINT[contact.part]))
	var lever: Vector3 = contact.point - (skeleton.global_transform * skeleton.get_bone_global_pose(joint)).origin
	var reach: float = lever.length()
	var share: float = 0.5 if DISTAL_JOINT.has(contact.other) else 1.0
	var gap: bool = contact.depth < -CLOSE_M
	var move: Vector3 = contact.normal * ((contact.depth - TOLERANCE_M) * share)
	if not gap and contact.point.y < MAT_NEAR_M:
		move.y = maxf(move.y, 0.0)  # never into the mat
	if reach < MIN_BEND_LEVER_M or move.length() < 0.0005:
		return false
	var across: Vector3 = move - lever / reach * move.dot(lever / reach)
	var key: int = skeleton.get_instance_id() * 8 + 7 + 8 * joint
	var angle: float = minf(across.length() / reach, MAX_BEND_RAD - float(spent.get(key, 0.0)))
	if angle < 0.001:
		return false
	spent[key] = float(spent.get(key, 0.0)) + angle
	_turn(skeleton, joint, lever.cross(across).normalized(), angle)
	return true


static func _share(contact: Contact) -> float:
	## Part of the way out this side goes: all of it against the trunk, half
	## against another limb, none when it would be pushed into the mat.
	if contact.normal.y < -VERTICAL_NORMAL:
		return 0.0
	var other_limb: bool = LIMB_OF_PART[contact.other] >= 0
	if not other_limb or contact.normal.y > VERTICAL_NORMAL:
		return 1.0
	return 0.5


func _swing(rig: FighterRig, limb: int, point: Vector3, move: Vector3, spent: Dictionary) -> bool:
	## Turn the limb about its shoulder or hip so `point` goes by `move`.
	var skeleton: Skeleton3D = rig.skeleton
	var root_bone: int = skeleton.find_bone(LIMB_ROOTS[limb])
	var lever: Vector3 = point - (skeleton.global_transform * skeleton.get_bone_global_pose(root_bone)).origin
	var reach: float = lever.length()
	if reach < MIN_LEVER_M or move.length() < 0.0005:
		return false
	var end_reach: float = (skeleton.global_transform * skeleton.get_bone_global_pose(skeleton.find_bone(LIMB_ENDS[limb]))).origin.distance_to((skeleton.global_transform * skeleton.get_bone_global_pose(root_bone)).origin)
	var along: Vector3 = lever / reach
	var across: Vector3 = move - along * move.dot(along)
	var key: int = skeleton.get_instance_id() * 8 + limb
	var budget: float = minf(MAX_TURN_RAD, MAX_END_M / maxf(end_reach, 0.1)) - float(spent.get(key, 0.0))  # over all the limb's contacts
	var angle: float = minf(across.length() / reach, budget)
	if angle < 0.001:
		return false
	spent[key] = float(spent.get(key, 0.0)) + angle
	_turn(skeleton, root_bone, lever.cross(across).normalized(), angle)
	return true


func _turn(skeleton: Skeleton3D, bone: int, axis: Vector3, angle: float) -> void:
	## Rotate `bone` by `angle` about the world `axis` through its own joint.
	var parent: int = skeleton.get_bone_parent(bone)
	var parent_basis: Basis = (skeleton.global_transform * skeleton.get_bone_global_pose(parent)).basis.orthonormalized()
	var current: Basis = (skeleton.global_transform * skeleton.get_bone_global_pose(bone)).basis.orthonormalized()
	var turned: Basis = Basis(axis, angle) * current
	_turned.append([skeleton, bone, skeleton.get_bone_pose_rotation(bone)])
	_ops.append([skeleton, bone, axis, angle])
	skeleton.set_bone_pose_rotation(bone, (parent_basis.inverse() * turned).orthonormalized().get_rotation_quaternion())

