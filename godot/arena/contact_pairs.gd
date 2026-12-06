class_name ContactPairs
extends RefCounted
## Which body parts of the two fighters may pass through each other, from the clip
## events 253 {a = group, b = second group, 0 = every part} and 254 {a = group}
## (0x82c2d700 -> 0x82c1d560(partner + 0xbbfc, a, on, b)). Before 30/11/2026 the
## prototype read only `a` and freed the limb against the whole other body.
## Reading: `a` names a group of the clip owner's
## partner and `b` one of the owner's own; the pair is mutual.
## Groups (table 0x83334158, body names from table 0x83333f18, both read
## 05/12/2026): 27 and 1-6 trunk, neck and head; 30/7-11 and 31/12-16 the left
## and right arm, 28/17-21 and 29/22-26 the left and right leg; mirrored clips
## swap sides (0x821502c0). Until 05/12/2026 arms and legs were swapped here
## (read from the group order alone), so a clip that let a leg touch the trunk
## freed an arm instead.
## Example: ContactPairs.free_parts(first, second)[2 * 27 + 12] == 1 lets the
## first fighter's left thigh into the second's upper spine.

const EXEMPT_EVENT: int = 253
const RESTORE_EVENT: int = 254
## Body parts (RagdollShapes.PART_BONES numbers) of each group, table 0x83334158.
# Plain arrays: as Array[PackedInt32Array] the constant read back garbage (Godot 4.7.2).
const GROUP_PARTS: Array = [
	[], [1], [10], [11], [12], [13], [14], [15], [17], [19], [25], [21], [16], [18], [20],
	[26], [22], [2], [4], [23], [6], [8], [3], [5], [24], [7], [9], [1, 10, 11, 12],
	[2, 4, 23, 6, 8], [3, 5, 24, 7, 9], [15, 17, 19, 25, 21], [16, 18, 20, 26, 22],
]
## Group of the other side in a mirrored clip, table 0x821502c0.
const MIRRORED_GROUP: PackedInt32Array = [
	0, 1, 2, 3, 4, 5, 6, 12, 13, 14, 15, 16, 7, 8, 9, 10, 11, 22, 23, 24, 25, 26, 17, 18,
	19, 20, 21, 27, 29, 28, 31, 30,
]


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


static func parts_of(group: int, mirrored: bool) -> PackedInt32Array:
	## Body parts of a group; group 0 is every part. Example: parts_of(28, true)
	## -> the right leg [3, 5, 24, 7, 9].
	if group <= 0 or group >= GROUP_PARTS.size():
		return PackedInt32Array(range(RagdollShapes.PART_COUNT)) if group == 0 else PackedInt32Array()
	return PackedInt32Array(GROUP_PARTS[MIRRORED_GROUP[group] if mirrored else group] as Array)


static func free_parts(first: FighterRig, second: FighterRig) -> PackedByteArray:
	## 27 x 27 flags: [first part * 27 + second part] is 1 when the clips in
	## play let those two parts pass through each other (event 253 {a = group
	## of the clip owner's partner, b = group of the owner, 0 = all of it}).
	var free: PackedByteArray = PackedByteArray()
	free.resize(RagdollShapes.PART_COUNT * RagdollShapes.PART_COUNT)
	_mark(free, second, 1, RagdollShapes.PART_COUNT)  # second's clip: a = first's parts
	_mark(free, first, RagdollShapes.PART_COUNT, 1)  # first's clip: a = second's parts
	return free


static func _mark(free: PackedByteArray, owner: FighterRig, partner_step: int, own_step: int) -> void:
	var mirrored: bool = owner.current_clip().begins_with("mirror/")
	for pair: Vector2i in _pairs(owner):
		var partner_parts: PackedInt32Array = parts_of(pair.x, mirrored)
		var own_parts: PackedInt32Array = parts_of(pair.y, mirrored)
		for i: int in range(partner_parts.size()):
			for j: int in range(own_parts.size()):
				free[partner_parts[i] * partner_step + own_parts[j] * own_step] = 1


static func _pairs(rig: FighterRig) -> Array[Vector2i]:
	return active_pairs(AnimationCycle.events_for(rig.current_clip()), rig.current_position() * 60.0)
