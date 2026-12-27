extends "res://tools/build_ufc1_ground.gd"
## Packs the techniques of BeJJ chosen for the gi (tools/gi_ground_table.gd), already on our skeleton
## and out of each other (tools/unity_clips, commands `apart` and `calm`), into the library of the gi bouts.
## A technique of BeJJ is one clip from the position to the tap. A submission is cut here into what
## StagedHold plays: the attempt up to where the hold is nearly on, five stages from there to where
## it stops moving, each a short sway back and forth, the way out (the clip backwards) and the tap.
## The waits of each position, the defences and the changes of guard are packed with whoever is on top
## (or, standing, who goes first) in track A, as in the game's own idles.
## Example: godot --headless --path godot -s tools/build_gi_ground.gd -- $PWD/analysis/cache/bejj/gi_calm

const GI_LIBRARY_PATH: String = ExtraMotion.GI_GROUND_PATH
const SLICE_FPS: float = 30.0
## A sway is slow: fewer keys are enough.
const SWAY_FPS: float = 10.0
## The hold is nearly on when the pair stays this close to its last pose, and on at the second distance.
const NEAR_M: float = 0.12
const ON_M: float = 0.02
const LEAST_SQUEEZE_SEC: float = 0.25
const SWAY_SEC: float = 2.0
## How far the pair gives in each stage's sway: still loose in the first, where a chase starts and may
## stay for seconds (operator 27/12/2026: "A finalização trava/buga o game" — it read as frozen).
const SWAY_M: Array[float] = [0.08, 0.06, 0.05, 0.045, 0.04, 0.035]
## The longest stretch of the technique a sway may go back over.
const MAX_SWAY_BACK_SEC: float = 0.5
## A calm wait: the first moments of BeJJ's own, back and forth.
const CALM_M: float = 0.06
const CALM_SEC: float = 3.0
## A change of guard comes from this far into the new guard's wait, in this long.
const REGRIP_FROM_SEC: float = 0.35
const REGRIP_SEC: float = 0.7
## Every throw comes together and goes through the same grip (5 to 15 cm apart in all of them), some of
## them staying in it: it starts from the last moment it is this close to the grip's wait.
const GRIP_SLACK_M: float = 0.02
const LATEST_GRIP_SEC: float = 1.6
const GRIP_ENTRY_SEC: float = 0.6
const ENTER_SEC: float = 0.4
const BACKWARDS_SPEED: float = 1.5
## The cards run twice as long as the game's own moves (median 3.0 s against 1.4) with the bodies
## at the same speed (0.80 m/s against 0.89, 0.67 to 1.42): played this much faster they stay in
## that range. The number is the project's.
const FORWARD_SPEED: float = 1.25
## Each frame leans this far to both sides of its moment. In the twelve shakiest cards the frames
## with a hand or foot shaking went from 14.8 to 9.6% and the deepest hand in a body from 27 to
## 8.5 cm; twice as much halves the shake and lets twice as much skin through.
const EASE_SEC: float = 0.025
const WIN_SEC: float = 2.0
## Share of a stage given back while the loser taps.
const WIN_SHARE: float = 0.5
## The loser's free hand pats this many times, this far, from this second on. BeJJ has no tap.
const TAPS: int = 4
const TAP_M: float = 0.09
const TAP_FROM_SEC: float = 0.5
const TAP_EVERY_SEC: float = 0.3
## After the tap the hold is let go: the last moments of BeJJ's `E` cards, which are the technique again
## with the one who did it getting off and the other left lying there (seen on 144E and 158E, 27/12/2026).
## Without it the two stayed in the hold for good ("A finalização trava/buga o game").
const LET_GO: String = "E"
const LEAST_JOIN_SEC: float = 0.1
## Seconds of blend for each metre between the tap's last pose and the first of the letting go.
const JOIN_SEC_PER_M: float = 2.0
## Bones whose places say how far a pose is from another.
const MARKS: PackedStringArray = [
	"Bip Pelvis", "Bip Spine1", "Bip Head", "Bip L Forearm", "Bip R Forearm", "Bip L Hand", "Bip R Hand",
	"Bip L Calf", "Bip R Calf", "Bip L Foot", "Bip R Foot",
]

var _source: AnimationLibrary
var _packed: AnimationLibrary = AnimationLibrary.new()
var _gi_events: Dictionary = {}


func _finish(_clips: Array, library: AnimationLibrary) -> void:
	_source = library
	for card: String in GiGroundTable.MOVES:
		var from: float = _grip_moment(card, GiGroundTable.MOVES[card][1][0])
		_add(GiGroundTable.clip(card), card, _stretched(from, _length(card), (_length(card) - from) / FORWARD_SPEED), false)
	for state: String in GiGroundTable.GRIP_ENTRIES:
		_add(GiGroundTable.entry(state), GiGroundTable.GRIP_ENTRIES[state], _stretched(0.0, GiGroundTable.WAITS[state][1], GRIP_ENTRY_SEC), false)
	for card: String in GiGroundTable.HOLDS:
		_cut(card, GiGroundTable.leaves_alone(card), _grip_moment(card, GiGroundTable.HOLDS[card][1][0]))
	for state: String in GiGroundTable.WAITS:
		_add_waits(state, GiGroundTable.WAITS[state])
	_add_defences()
	for card: String in GiGroundTable.BACKWARDS:
		var length: float = _length(card)
		_add(GiGroundTable.backwards(card), card, _stretched(length, 0.0, length / FORWARD_SPEED), false, SLICE_FPS, true)
	_save_events(GI_LIBRARY_PATH, "BeJJ 4.132, clips of the cards in tools/gi_ground_table.gd", _gi_events)
	quit(_save(_packed, GI_LIBRARY_PATH))


## The second a technique starts from: 0 on the ground, the grip on the feet.
func _grip_moment(card: String, state: String) -> float:
	if not state.begins_with("CLINCH_"):
		return 0.0
	var wait: Array = GiGroundTable.WAITS[state]
	var grip: PackedVector3Array = _marks(wait[0], wait[1])
	var off: Array = range(int(LATEST_GRIP_SEC * SLICE_FPS)).map(func(frame: int) -> float: return PoseFit.distance(_marks(card, frame / SLICE_FPS), grip))
	var nearest: float = off.min()
	return off.rfind_custom(func(error: float) -> bool: return error <= nearest + GRIP_SLACK_M) / SLICE_FPS


## The calm wait, the livelier ones and the change of grip that ends in it.
func _add_waits(state: String, row: Array) -> void:
	var from: float = row[1]
	var swapped: bool = row[2] == "B"
	var ahead: float = _moved(row[0], from, 1.0, CALM_M)
	_add(GiGroundTable.wait(state), row[0], _sway(from, from - ahead, CALM_SEC, SWAY_FPS), true, SWAY_FPS, swapped)
	for index: int in (row[3] as Array).size():
		var busy: String = row[3][index]
		_add(GiGroundTable.busy(state)[index], busy, _steady(_length(busy)), false, SLICE_FPS, swapped)
	if GiGroundTable.REGRIPS.any(func(regrip: Array) -> bool: return regrip[1] == state):
		_add(GiGroundTable.regrip(state), row[0], _stretched(from + REGRIP_FROM_SEC, from, REGRIP_SEC), false, SLICE_FPS, not swapped)


func _add_defences() -> void:
	for state: String in GiGroundTable.BLOCKS:
		for role: String in GiGroundTable.BLOCKS[state]:
			for card: String in GiGroundTable.BLOCKS[state][role]:
				if not _packed.has_animation(GiGroundTable.block(card) + "_A"):
					_add(GiGroundTable.block(card), card, _steady(_length(card)), false, SLICE_FPS, role == "B")
	for card: String in GiGroundTable.COUNTERS.keys() + GiGroundTable.GRIP_BREAKS.values():
		if not _packed.has_animation(GiGroundTable.clip(card) + "_A"):
			_add(GiGroundTable.clip(card), card, _steady(_length(card)), false)


## The second, up to `reach` away from `at`, by which the pair has moved `far`.
func _moved(card: String, at: float, reach: float, far: float) -> float:
	var here: PackedVector3Array = _marks(card, at)
	var steps: int = roundi(absf(reach) * SLICE_FPS)
	for step: int in range(1, steps + 1):
		var time: float = clampf(at + signf(reach) * step / SLICE_FPS, 0.0, _length(card))
		if _apart(_marks(card, time), here) >= far:
			return time
	return clampf(at + reach, 0.0, _length(card))


## One submission: attempt, stages, the ways between them, the tap and, for the gi's own, the way back.
func _cut(card: String, own: bool, from: float) -> void:
	var hold: String = GiGroundTable.clip(card)
	var on: Vector2 = _squeeze(card)
	var step: float = (on.y - on.x) / StagedHold.STAGES
	_add(hold + "_ATTEMPT_00", card, _stretched(from, on.x, (on.x - from) / FORWARD_SPEED), false)
	for stage: int in StagedHold.STAGES + 1:
		var at: float = on.x + step * stage
		var back: float = at - _moved(card, at, -MAX_SWAY_BACK_SEC, SWAY_M[stage])
		_add("%s_STAGE_%d" % [hold, stage], card, _sway(at, back, SWAY_SEC, SWAY_FPS), true, SWAY_FPS)
		if stage > 0:
			_add("%s_ENTER_%d" % [hold, stage], card, _stretched(at - step, at, ENTER_SEC), false)
	_add(hold + "_WIN_1", card, _sway(on.y, step * WIN_SHARE, WIN_SEC, SLICE_FPS), false)
	_tap(_packed.get_animation(hold + "_WIN_1_A"), _packed.get_animation(hold + "_WIN_1_B"))
	if _source.has_animation(card + LET_GO + TRACKS[0]):
		_let_go(hold + "_WIN_1", card + LET_GO, _marks(card, on.y))
	if own:
		_add(hold + "_ATTEMPT_01", card, _stretched(on.x, 0.0, on.x / BACKWARDS_SPEED), false)
		_add(hold + "_BREAK", card, _stretched(on.y, 0.0, on.y / BACKWARDS_SPEED), false)
	print("hold\t%s\t%.2f\t%.2f\t%.2f" % [card, on.x, on.y, _length(card)])


## Adds to the tap how the hold is let go: from the last moment of `card` that looks like `held` to its end.
func _let_go(tap: String, card: String, held: PackedVector3Array) -> void:
	var length: float = _length(card)
	var off: Array = range(int(length * SLICE_FPS) + 1).map(func(frame: int) -> float: return _apart(_marks(card, frame / SLICE_FPS), held))
	var nearest: float = off.min()
	var from: float = off.rfind_custom(func(error: float) -> bool: return error <= nearest + ON_M) / SLICE_FPS
	var join: float = maxf(LEAST_JOIN_SEC, nearest * JOIN_SEC_PER_M)
	for track: String in TRACKS:
		var rest: Animation = _slice(_source.get_animation(card + track), _stretched(from, length, length - from), SLICE_FPS)
		_append(_packed.get_animation(tap + track), rest, join)
	print("let go\t%s\t%.2f to %.2f\t%.2f m" % [card, from, length, nearest])


static func _append(first: Animation, rest: Animation, join: float) -> void:
	var start: float = first.length + join
	for track: int in rest.get_track_count():
		var to: int = first.find_track(rest.track_get_path(track), rest.track_get_type(track))
		first.track_insert_key(to, first.length, first.track_get_key_value(to, first.track_get_key_count(to) - 1))
		for key: int in rest.track_get_key_count(track):
			first.track_insert_key(to, start + rest.track_get_key_time(track, key), rest.track_get_key_value(track, key))
	first.length = start + rest.length


## Seconds at which the hold is nearly on (x) and on (y).
func _squeeze(card: String) -> Vector2:
	var length: float = _length(card)
	var last: PackedVector3Array = _marks(card, length)
	var found: Vector2 = Vector2.ZERO
	for frame: int in int(length * SLICE_FPS) + 1:
		var time: float = frame / SLICE_FPS
		var off: float = _apart(_marks(card, time), last)
		if off > NEAR_M:
			found.x = time
		if off > ON_M:
			found.y = time
	found.y = minf(found.y + 1.0 / SLICE_FPS, length)
	found.x = maxf(minf(found.x, found.y - LEAST_SQUEEZE_SEC), 0.2)
	return found


static func _apart(one: PackedVector3Array, other: PackedVector3Array) -> float:
	var sum: float = 0.0
	for at: int in one.size():
		sum += one[at].distance_squared_to(other[at])
	return sqrt(sum / one.size())


func _marks(card: String, time: float) -> PackedVector3Array:
	var marks: PackedVector3Array = []
	for track: String in TRACKS:
		_pose(_source.get_animation(card + track), time)
		for bone: String in MARKS:
			marks.append(_skeleton.get_bone_global_pose(_skeleton.find_bone(bone)).origin)
	return marks


func _length(card: String) -> float:
	return _source.get_animation(card + "_A").length


## The seconds of the source shown at each frame of a slice.
static func _steady(to: float) -> PackedFloat32Array:
	return _stretched(0.0, to, to / FORWARD_SPEED)


static func _stretched(from: float, to: float, seconds: float) -> PackedFloat32Array:
	var times: PackedFloat32Array = []
	var frames: int = maxi(roundi(seconds * SLICE_FPS), 1)
	for frame: int in frames + 1:
		times.append(lerpf(from, to, float(frame) / frames))
	return times


static func _sway(at: float, back: float, seconds: float, fps: float) -> PackedFloat32Array:
	var times: PackedFloat32Array = []
	var frames: int = roundi(seconds * fps)
	for frame: int in frames + 1:
		times.append(at - back * 0.5 * (1.0 - cos(TAU * frame / frames)))
	return times


func _add(name: String, card: String, times: PackedFloat32Array, looped: bool, fps: float = SLICE_FPS, swapped: bool = false) -> void:
	for at: int in TRACKS.size():
		var track: String = TRACKS[at]
		var slice: Animation = _slice(_source.get_animation(card + TRACKS[1 - at if swapped else at]), times, fps)
		_packed.add_animation(name + track, slice)
		var frames: float = slice.length * _fps + 1.0
		_gi_events[name + track] = _events({"loop": looped, "frames": frames}) + _touches(slice, looped)


static func _slice(source: Animation, times: PackedFloat32Array, fps: float) -> Animation:
	var slice: Animation = Animation.new()
	slice.length = (times.size() - 1) / fps
	for track: int in source.get_track_count():
		var type: Animation.TrackType = source.track_get_type(track)
		var to: int = _track(slice, type, source.track_get_path(track).get_subname(0))
		for frame: int in (1 if source.track_get_key_count(track) == 1 else times.size()):
			if type == Animation.TYPE_ROTATION_3D:
				slice.rotation_track_insert_key(to, frame / fps, _eased_turn(source, track, times[frame]))
			else:
				slice.position_track_insert_key(to, frame / fps, _eased_place(source, track, times[frame]))
	return slice


static func _eased_turn(source: Animation, track: int, time: float) -> Quaternion:
	var before: Quaternion = source.rotation_track_interpolate(track, maxf(time - EASE_SEC, 0.0))
	var after: Quaternion = source.rotation_track_interpolate(track, minf(time + EASE_SEC, source.length))
	return source.rotation_track_interpolate(track, time).slerp(before.slerp(after, 0.5), 0.5)


static func _eased_place(source: Animation, track: int, time: float) -> Vector3:
	var before: Vector3 = source.position_track_interpolate(track, maxf(time - EASE_SEC, 0.0))
	var after: Vector3 = source.position_track_interpolate(track, minf(time + EASE_SEC, source.length))
	return source.position_track_interpolate(track, time).lerp((before + after) * 0.5, 0.5)


## The loser pats with the hand that is further from the hands holding him: up from the mat or off
## the body it lies on, and down again.
func _tap(winner: Animation, loser: Animation) -> void:
	var side: String = _free_side(winner, loser)
	var track: int = loser.find_track(NodePath("Skeleton3D:Bip %s Forearm" % side), Animation.TYPE_ROTATION_3D)
	for key: int in loser.track_get_key_count(track):
		var time: float = loser.track_get_key_time(track, key)
		var lift: float = _tap_height(time)
		if lift > 0.0:
			_pose(loser, time)
			loser.track_set_key_value(track, key, _lifted(side, lift))


static func _tap_height(time: float) -> float:
	## 0 with the hand down, 1 at the top of a pat. Example: _tap_height(0.65) -> 1.0
	var pats: float = (time - TAP_FROM_SEC) / TAP_EVERY_SEC
	return sin(PI * fposmod(pats, 1.0)) if pats > 0.0 and pats < TAPS else 0.0


func _free_side(winner: Animation, loser: Animation) -> String:
	_pose(winner, 0.0)
	var grips: Array[Vector3] = [_place("Bip L Hand"), _place("Bip R Hand")]
	_pose(loser, 0.0)
	var room: Callable = func(side: String) -> float:
		var hand: Vector3 = _place("Bip %s Hand" % side)
		return minf(hand.distance_to(grips[0]), hand.distance_to(grips[1]))
	return "L" if room.call("L") > room.call("R") else "R"


## The forearm's own turn with the hand raised by `lift` of a pat.
func _lifted(side: String, lift: float) -> Quaternion:
	var bone: int = _skeleton.find_bone("Bip %s Forearm" % side)
	var elbow: Transform3D = _skeleton.get_bone_global_pose(bone)
	var arm: Vector3 = _place("Bip %s Hand" % side) - elbow.origin
	var axis: Vector3 = arm.cross(Vector3.UP)
	if axis.length() < 0.05:
		axis = elbow.basis.z
	var raised: Basis = Basis(axis.normalized(), lift * TAP_M / maxf(arm.length(), 0.1)) * elbow.basis
	var parent: Basis = _skeleton.get_bone_global_pose(_skeleton.get_bone_parent(bone)).basis
	return (parent.inverse() * raised).get_rotation_quaternion()


func _place(bone: String) -> Vector3:
	return _skeleton.get_bone_global_pose(_skeleton.find_bone(bone)).origin
