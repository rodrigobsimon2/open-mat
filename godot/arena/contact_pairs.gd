class_name ContactPairs
extends RefCounted
## Which of the other fighter's parts each limb may pass through, from the clip
## events 253 {a = group, b = second group, 0 = every part} and 254 {a = group}
## (0x82c2d700 -> 0x82c1d560(partner + 0xbbfc, a, on, b)). Before 30/11/2026 the
## prototype read only `a` and freed the limb against the whole other body.
## Reading (as in LimbDepenetration): `a` names a group of the clip owner's
## partner and `b` one of the owner's own; the pair is mutual.
## Groups (table 0x83334158): 27 and 1-6 trunk, neck and head; 28/17-21 and
## 29/22-26 the arms, 30/7-11 and 31/12-16 the legs, first of each pair left
## (sys/ragd order, inference); mirrored clips swap sides (0x821502c0).
## Example: ContactPairs.of(mover, other)[0] -> {TRUNK: true} lets the left
## arm into the other's trunk only.

const EXEMPT_EVENT: int = 253
const RESTORE_EVENT: int = 254
const TRUNK: int = -1
const EVERYTHING: int = 99
const UNKNOWN: int = -2
const TRUNK_GROUPS: PackedInt32Array = [1, 2, 3, 4, 5, 6, 27]
## Limb index (LimbDepenetration.LIMBS: left arm, right arm, left leg, right leg).
const LIMB_OF_GROUP: Dictionary = {
	17: 0, 18: 0, 19: 0, 20: 0, 21: 0, 28: 0,
	22: 1, 23: 1, 24: 1, 25: 1, 26: 1, 29: 1,
	7: 2, 8: 2, 9: 2, 10: 2, 11: 2, 30: 2,
	12: 3, 13: 3, 14: 3, 15: 3, 16: 3, 31: 3,
}
const MIRRORED_LIMB: PackedInt32Array = [1, 0, 3, 2]


static func group_kind(group: int, mirrored: bool) -> int:
	## TRUNK, a limb index 0..3, or UNKNOWN. Example: group_kind(28, true) -> 1.
	if group in TRUNK_GROUPS:
		return TRUNK
	if not LIMB_OF_GROUP.has(group):
		return UNKNOWN
	var limb: int = int(LIMB_OF_GROUP[group])
	return MIRRORED_LIMB[limb] if mirrored else limb


static func active_pairs(events: Array, frame: float) -> Array[Vector2i]:
	## (a, b) pairs switched off at `frame`; 254 restores every pair of its `a`.
	var pairs: Array[Vector2i] = []
	for event: Dictionary in events:
		if float(event["frame"]) > frame:
			continue
		var group: int = int(event["a"])
		if int(event["kind"]) == EXEMPT_EVENT:
			pairs.append(Vector2i(group, int(event["b"])))
		elif int(event["kind"]) == RESTORE_EVENT:
			pairs = pairs.filter(func(pair: Vector2i) -> bool: return pair.x != group)
	return pairs


static func of(mover: FighterRig, other: FighterRig) -> Dictionary:
	## Mover limb -> {other part kind: true}; EVERYTHING frees the limb entirely.
	var exempt: Dictionary = {}
	for pair: Vector2i in _pairs(other):
		var mirrored: bool = other.current_clip().begins_with("mirror/")
		var limb: int = group_kind(pair.x, mirrored)
		var part: int = EVERYTHING if pair.y == 0 else group_kind(pair.y, mirrored)
		_add(exempt, limb, part)
	for pair: Vector2i in _pairs(mover):
		var mirrored_own: bool = mover.current_clip().begins_with("mirror/")
		var part_of_other: int = group_kind(pair.x, mirrored_own)
		if pair.y == 0:
			for limb: int in range(MIRRORED_LIMB.size()):
				_add(exempt, limb, part_of_other)
		else:
			_add(exempt, group_kind(pair.y, mirrored_own), part_of_other)
	return exempt


static func frees(exempt: Dictionary, limb: int, part: int) -> bool:
	## True when `limb` may pass through the other's `part` (TRUNK or a limb).
	var parts: Dictionary = exempt.get(limb, {}) as Dictionary
	return parts.has(EVERYTHING) or parts.has(part)


static func _pairs(rig: FighterRig) -> Array[Vector2i]:
	return active_pairs(AnimationCycle.events_for(rig.current_clip()), rig.current_position() * 60.0)


static func _add(exempt: Dictionary, limb: int, part: int) -> void:
	if limb < 0 or part == UNKNOWN:
		return
	if not exempt.has(limb):
		exempt[limb] = {}
	(exempt[limb] as Dictionary)[part] = true
