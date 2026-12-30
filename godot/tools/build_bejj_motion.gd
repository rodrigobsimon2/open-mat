extends "res://tools/build_ufc1_ground.gd"
## Packs the techniques of BeJJ the operator picked (tools/bejj_table.gd), already on our skeleton and
## out of each other, into the library the arena installs (ExtraMotion). They keep the speed they have
## in BeJJ (operator 27/12/2026, on the gi: "Os clipes de kimono estão muito rápidos").
## A submission of BeJJ is one clip from the position to the end. It is cut here into what StagedHold
## plays: the attempt up to where the hold is nearly on, five stages from there to where it stops
## moving, each a short sway back and forth, the way out (the clip backwards) and the tap.
## Example: godot --headless --path godot -s tools/build_bejj_motion.gd -- $O/chosen $O/throws $O/extra
## $O/delariva/s1 … s5 $O/delariva/hug_apart $O/pulls/apart, with O=$PWD/analysis/cache/bejj/nogi, the pairs written by
## the reader (NOTICE.md, BeJJ). A card in two files is the one of the last.

const BEJJ_LIBRARY_PATH: String = ExtraMotion.BEJJ_PATH
const SLICE_FPS: float = 30.0
const SOURCE_FPS: float = 60.0
## A sway is slow: fewer keys are enough.
const SWAY_FPS: float = 10.0
## The hold is nearly on when the pair stays this close to its last pose, and on at the second distance.
const NEAR_M: float = 0.12
const ON_M: float = 0.02
const LEAST_SQUEEZE_SEC: float = 0.25
const SWAY_SEC: float = 2.0
const WAIT_SWAY_SEC: float = 3.0
## How far the pair gives in each stage's sway: still loose in the first, where a chase starts and may
## stay for seconds (operator 27/12/2026: "A finalização trava/buga o game" — it read as frozen).
const SWAY_M: Array[float] = [0.08, 0.06, 0.05, 0.045, 0.04, 0.035]
## The longest stretch of the technique a sway may go back over.
const MAX_SWAY_BACK_SEC: float = 0.5
const ENTER_SEC: float = 0.4
const BACKWARDS_SPEED: float = 1.5
const WIN_SEC: float = 2.0
## Share of a stage given back while the loser taps.
const WIN_SHARE: float = 0.5
## The loser's free hand pats this many times, this far, from this second on. BeJJ has no tap.
const TAPS: int = 4
const TAP_M: float = 0.09
const TAP_FROM_SEC: float = 0.5
const TAP_EVERY_SEC: float = 0.3
## After the tap the hold is let go: the last moments of BeJJ's `E` cards, which are the technique again
## with the one who did it getting off and the other left lying there.
const LET_GO: String = "E"
const LEAST_JOIN_SEC: float = 0.1
## Seconds of blend for each metre between the tap's last pose and the first of the letting go.
const JOIN_SEC_PER_M: float = 2.0
## Bones whose places say how far a pose is from another.
const MARKS: PackedStringArray = [
	"Bip Pelvis",
	"Bip Spine1",
	"Bip Head",
	"Bip L Forearm",
	"Bip R Forearm",
	"Bip L Hand",
	"Bip R Hand",
	"Bip L Calf",
	"Bip R Calf",
	"Bip L Foot",
	"Bip R Foot",
]

var _source: AnimationLibrary = AnimationLibrary.new()
var _packed: AnimationLibrary = AnimationLibrary.new()
var _packed_events: Dictionary = {}


func _build() -> void:
	var paths: PackedStringArray = OS.get_cmdline_user_args()
	if paths.is_empty():
		push_error("expected the pairs of the reader, without extension, got nothing")
		quit(1)
		return
	_set_up()
	for path: String in paths:
		_read_newer(path)
	_take_from_game(BejjTable.GETTING_UP)
	for card: String in BejjTable.MOVES:
		var row: Array = BejjTable.MOVES[card]
		var until: int = BejjTable.UNTIL.get(card, 0)
		_add(BejjTable.clip(card), row[0], _onwards(row[0], row[1], until), false)
	for card: String in BejjTable.HOLDS:
		_cut(card)
	_add(
		BejjTable.clip(BejjTable.SPRAWL),
		BejjTable.SPRAWL,
		_onwards(BejjTable.SPRAWL, BejjTable.SPRAWL_FROM),
		false
	)
	for place: Dictionary in BejjTable.PLACES.values():
		_add_wait(place)
	_save_events(
		BEJJ_LIBRARY_PATH, "BeJJ 4.132, clips of the cards in tools/bejj_table.gd", _packed_events
	)
	quit(_save(_packed, BEJJ_LIBRARY_PATH))


## Pairs read later replace the ones of the same name.
func _read_newer(path: String) -> void:
	var read: AnimationLibrary = AnimationLibrary.new()
	_read_pairs(path, read)
	for name: String in read.get_animation_list():
		if _source.has_animation(name):
			_source.remove_animation(name)
		_source.add_animation(name, read.get_animation(name))


## A clip of the original, to be cut like BeJJ's.
func _take_from_game(clip: String) -> void:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	for track: String in TRACKS:
		_source.add_animation(clip + track, rig.anim_player.get_animation(clip + track))
	rig.queue_free()


## How a pair waits in a position of its own: BeJJ's loop, or a sway over its first moments.
func _add_wait(place: Dictionary) -> void:
	var card: String = place["card"]
	if not place.has("sway_sec"):
		_add(place["idle"], card, _onwards(card, 0), true)
		return
	var times: PackedFloat32Array = _sway(0.0, -float(place["sway_sec"]), WAIT_SWAY_SEC, SWAY_FPS)
	_add(place["idle"], card, times, true, SWAY_FPS)


## The seconds of `card` from a frame of the source to another, or to its end.
func _onwards(card: String, frame: int, until: int = 0) -> PackedFloat32Array:
	var from: float = frame / SOURCE_FPS
	var to: float = minf(until / SOURCE_FPS, _length(card)) if until > 0 else _length(card)
	return _stretched(from, to, to - from)


## The second, up to `reach` away from `at`, by which the pair has moved `far`.
func _moved(card: String, at: float, reach: float, far: float) -> float:
	var here: PackedVector3Array = _marks(card, at)
	var steps: int = roundi(absf(reach) * SLICE_FPS)
	for step: int in range(1, steps + 1):
		var time: float = clampf(at + signf(reach) * step / SLICE_FPS, 0.0, _length(card))
		if _apart(_marks(card, time), here) >= far:
			return time
	return clampf(at + reach, 0.0, _length(card))


## One submission: attempt, stages, the ways between them, the tap and the way back.
func _cut(card: String) -> void:
	var hold: String = BejjTable.clip(card)
	var on: Vector2 = _squeeze(card)
	var step: float = (on.y - on.x) / StagedHold.STAGES
	var from: float = BejjTable.HOLD_FROM.get(card, 0) / SOURCE_FPS
	_add(hold + "_ATTEMPT_00", card, _stretched(from, on.x, on.x - from), false)
	for stage: int in StagedHold.STAGES + 1:
		var at: float = on.x + step * stage
		var back: float = at - _moved(card, at, -MAX_SWAY_BACK_SEC, SWAY_M[stage])
		_add(
			"%s_STAGE_%d" % [hold, stage], card, _sway(at, back, SWAY_SEC, SWAY_FPS), true, SWAY_FPS
		)
		if stage > 0:
			_add("%s_ENTER_%d" % [hold, stage], card, _stretched(at - step, at, ENTER_SEC), false)
	_add(hold + "_WIN_1", card, _sway(on.y, step * WIN_SHARE, WIN_SEC, SLICE_FPS), false)
	_tap(_packed.get_animation(hold + "_WIN_1_A"), _packed.get_animation(hold + "_WIN_1_B"))
	_let_go(hold + "_WIN_1", card + LET_GO, _marks(card, on.y))
	_add(hold + "_ATTEMPT_01", card, _stretched(on.x, from, (on.x - from) / BACKWARDS_SPEED), false)
	_add(hold + "_BREAK", card, _stretched(on.y, from, (on.y - from) / BACKWARDS_SPEED), false)
	print("hold\t%s\t%.2f\t%.2f\t%.2f" % [card, on.x, on.y, _length(card)])


## Adds to the tap how the hold is let go: from the last moment of `card` that looks like `held` to its end.
func _let_go(tap: String, card: String, held: PackedVector3Array) -> void:
	var length: float = _length(card)
	var off: Array = range(int(length * SLICE_FPS) + 1).map(
		func(frame: int) -> float: return _apart(_marks(card, frame / SLICE_FPS), held)
	)
	var nearest: float = off.min()
	var from: float = (
		off.rfind_custom(func(error: float) -> bool: return error <= nearest + ON_M) / SLICE_FPS
	)
	var join: float = maxf(LEAST_JOIN_SEC, nearest * JOIN_SEC_PER_M)
	for track: String in TRACKS:
		var rest: Animation = _slice(
			_source.get_animation(card + track), _stretched(from, length, length - from), SLICE_FPS
		)
		_append(_packed.get_animation(tap + track), rest, join)
	print("let go\t%s\t%.2f to %.2f\t%.2f m" % [card, from, length, nearest])


static func _append(first: Animation, rest: Animation, join: float) -> void:
	var start: float = first.length + join
	for track: int in rest.get_track_count():
		var to: int = first.find_track(rest.track_get_path(track), rest.track_get_type(track))
		first.track_insert_key(
			to, first.length, first.track_get_key_value(to, first.track_get_key_count(to) - 1)
		)
		for key: int in rest.track_get_key_count(track):
			first.track_insert_key(
				to,
				start + rest.track_get_key_time(track, key),
				rest.track_get_key_value(track, key)
			)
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


func _add(
	name: String, card: String, times: PackedFloat32Array, looped: bool, fps: float = SLICE_FPS
) -> void:
	for track: String in TRACKS:
		var slice: Animation = _slice(_source.get_animation(card + track), times, fps)
		_packed.add_animation(name + track, slice)
		var frames: float = slice.length * SOURCE_FPS + 1.0
		_packed_events[name + track] = (
			_events({"loop": looped, "frames": frames}) + _touches(slice, looped)
		)


static func _slice(source: Animation, times: PackedFloat32Array, fps: float) -> Animation:
	var slice: Animation = Animation.new()
	slice.length = (times.size() - 1) / fps
	for track: int in source.get_track_count():
		var type: Animation.TrackType = source.track_get_type(track)
		var to: int = _track(slice, type, source.track_get_path(track).get_subname(0))
		for frame: int in 1 if source.track_get_key_count(track) == 1 else times.size():
			if type == Animation.TYPE_ROTATION_3D:
				slice.rotation_track_insert_key(
					to, frame / fps, source.rotation_track_interpolate(track, times[frame])
				)
			else:
				slice.position_track_insert_key(
					to, frame / fps, source.position_track_interpolate(track, times[frame])
				)
	return slice


## The loser pats with the hand that is further from the hands holding him: up from the mat or off
## the body it lies on, and down again.
func _tap(winner: Animation, loser: Animation) -> void:
	var side: String = _free_side(winner, loser)
	var track: int = loser.find_track(
		NodePath("Skeleton3D:Bip %s Forearm" % side), Animation.TYPE_ROTATION_3D
	)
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
	var raised: Basis = (
		Basis(axis.normalized(), lift * TAP_M / maxf(arm.length(), 0.1)) * elbow.basis
	)
	var parent: Basis = _skeleton.get_bone_global_pose(_skeleton.get_bone_parent(bone)).basis
	return (parent.inverse() * raised).get_rotation_quaternion()


func _place(bone: String) -> Vector3:
	return _skeleton.get_bone_global_pose(_skeleton.find_bone(bone)).origin
