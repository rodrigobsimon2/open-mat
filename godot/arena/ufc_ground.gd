class_name UfcGround
extends RefCounted
## Ground clips of EA Sports UFC (mobile, 2014) as further takes of the moves the game already has,
## and the few trades it did not have (operator 26/12/2026: "implementar tudo de chão do ufc
## mobile 1"). Input, cost and rules are those of the move a take stands in for; only the clip
## changes. Fits measured by tools/measure_ufc1_ground.gd.
## In a gi bout (`gi`) the techniques of BeJJ come first, with the chokes only the gi has (operator
## 27/12/2026: "as animações do BEJJ eu queria deixar pro kimono mesmo"; tools/measure_gi_ground.gd),
## and between moves the pair waits in its grips (GiWaits).
## Example: arena.ground.begin("GROUND_HALFGUARD", "A", entry, "HD201_00", 1) -> {clip, blue, …}

const DATA_PATH: String = "res://assets/ufc1_ground.json"
const PREFIX: String = "UG_"
const GI_DATA_PATH: String = "res://assets/gi_ground.json"
const GI_PREFIX: String = "GI_"
## How often a move of a gi bout is shown by a gi clip, where there is one.
const GI_SHARE: float = 0.75
## Share of a clip after which it only settles, so the next technique may take over (ChainWindow).
const CHAIN_FROM: float = 0.85
## A hold that never got this far is an attempt denied: both go back to where it came from.
const EARLY: float = 0.25
## Longest blend into a clip that starts far from where a fight for the grips left the pair.
const MAX_SEAM_SEC: float = 0.8
const SEAM_BONES: PackedStringArray = ["Bip Pelvis", "Bip Head", "Bip L Hand", "Bip R Hand", "Bip L Foot", "Bip R Foot", "Bip L Calf", "Bip R Calf"]
static var _data: Dictionary = {}
static var _gi_data: Dictionary = {}

## Off, the game keeps its own clip wherever it has one (lessons, tests that name a clip).
var enabled: bool = true
## The bout is fought in the gi (BoutRules.is_gi).
var gi: bool = false
## A lesson shows the technique it talks about: {clip of the route: card} (PracticeLessons.shown_clips).
var taught: Dictionary = {}
## The ragdoll moves the bank's clips too (tools/measure_ufc1_crossing.gd compares both).
var simulate: bool = false
var rng: RandomNumberGenerator = RandomNumberGenerator.new()
var waits: GiWaits = GiWaits.new(rng)
## The hold being played stage by stage, null in every other position.
var hold: StagedHold
## The furthest the running chase got, 0 to 1.
var peak: float = 0.0
## Least blend into the game's own clip that leaves a staged hold: it starts in another pose.
var parting_sec: float = 0.0
var _take: Dictionary = {}
var _mirrored: bool = false
var _from: String = ""
## {state, clip}: how the pair waits in a position reached by a clip of the bank.
var _idle: Dictionary = {}
var _landing: Dictionary = {}
## The gi's defence of the one attacked, for the move now playing: {clip, side}.
var _defence: Dictionary = {}
var _side: int = 1
var _last_variant: String = ""
var _in_flight: bool = false


static func data() -> Dictionary:
	if _data.is_empty() and FileAccess.file_exists(DATA_PATH):
		_data = JSON.parse_string(FileAccess.get_file_as_string(DATA_PATH)) as Dictionary
	return _data


static func gi_data() -> Dictionary:
	if _gi_data.is_empty() and FileAccess.file_exists(GI_DATA_PATH):
		_gi_data = JSON.parse_string(FileAccess.get_file_as_string(GI_DATA_PATH)) as Dictionary
	return _gi_data


static func routes(in_gi: bool = false) -> Array:
	## Trades only this bank has, in the format of OriginalRoutes; `in_gi`, the gi's too.
	return data().get("routes", []) + (gi_data().get("routes", []) if in_gi else [])


static func state_clip(state: String, field: String) -> String:
	## Clip of a position only this bank has. state_clip("SUBMIT_INVERTED_TRIANGLE_SIDE", "idle")
	var states: Dictionary = data().get("states", {})
	return str((states.get(state, gi_data().get("states", {}).get(state, {})) as Dictionary).get(field, ""))


static func hold_of(name: String) -> Dictionary:
	## What was measured of a staged hold, of either bank.
	return data()["holds"].get(name, gi_data().get("holds", {}).get(name, {}))


static func takes_for(state: String, track: String, clip: String, in_gi: bool = false) -> Array:
	return (gi_data() if in_gi else data()).get("takes", {}).get(TransitionDefense.key(state, track, clip), [])


static func ways_out() -> PackedStringArray:
	## Every clip that ends a hold in favour of the defender, or lets go of it.
	var clips: PackedStringArray = []
	for hold: String in data().get("holds", {}):
		clips.append_array([hold + "_ATTEMPT_01", hold + "_BREAK"])
	for hold: String in gi_data().get("holds", {}):
		if not hold_of(hold)["games_escape"]:
			clips.append_array([hold + "_ATTEMPT_01", hold + "_BREAK"])
	for origins: Dictionary in data().get("denied", {}).values():
		for takes: Array in origins.values():
			for take: Dictionary in takes:
				clips.append(str(take["clip"]))
	return clips


static func oriented(clip: String, mirrored: bool) -> String:
	return MirrorBaker.PREFIX + clip if mirrored and clip != "" else clip


## The bank's pairs were pushed apart when they were converted (tools/ant_bank), skin against skin:
## they are shown as they are. The ragdoll's capsules are thinner than the skin in places and
## pressed them back into each other.
func needs_ragdoll(clip: String) -> bool:
	return simulate or not is_own(clip.trim_prefix(MirrorBaker.PREFIX))


static func is_own(clip: String) -> bool:
	## Whether the clip is of one of the two banks. Example: is_own("GI_63") -> true
	return clip.begins_with(PREFIX) or clip.begins_with(GI_PREFIX)


func begin(from: String, track: String, entry: Dictionary, clip: String, side: int) -> Dictionary:
	## A move starts from `from`, by the fighter on `track`, with the pair on `side`. Returns what is
	## shown in place of `clip`: {clip, blue (the actor's track), blend, settle}, {} for `clip` itself.
	parting_sec = hold.parting_sec() if hold != null else 0.0
	hold = null
	peak = 0.0
	_from = from
	_landing = {}
	_in_flight = true
	_side = side
	_defence = _drawn_defence(from, GrapplingArena._other_track(track)) if gi else {}
	_take = _choose(from, track, entry, clip.trim_prefix(MirrorBaker.PREFIX))
	if _take.is_empty():
		return {}
	_mirrored = side * int(_take["clip_side"]) < 0
	_landing = _waiting(str(entry["next"]), "idle")
	if _take.has("hold"):
		hold = StagedHold.new(str(_take["hold"]), str(_take["blue"]), _mirrored, str(entry["next"]))
		hold.came_from(from, track, side, float(_take["end_error_m"]))
	return {
		"clip": oriented(str(_take["clip"]), _mirrored), "blue": _take["blue"],
		"blend": OriginalRoutes.blend_sec(float(_take["start_error_m"])),
		"settle": GrapplingArena.TRANSITION_BLEND_SEC if hold != null or not _landing.is_empty() else OriginalRoutes.blend_sec(float(_take["end_error_m"])),
	}


func block_clip(game_has: bool = false) -> String:
	## The bank's own answer to the move now playing, "" where it has none. In the gi a defence card
	## stops whatever is not the game's own clip with the game's own block (`game_has`).
	var own: String = oriented(str(_take.get("block", "")), _mirrored)
	if own != "" or _defence.is_empty() or (game_has and _take.is_empty()):
		return own
	return oriented(str(_defence["clip"]), _side * int(_defence["side"]) < 0)


func block_track(clip_track: String, blue_track: String) -> String:
	## Blue's track in block_clip(): the take's, or his own place in the position.
	return clip_track if str(_take.get("block", "")) != "" else blue_track


func blocked(own: bool) -> void:
	## The move was stopped and the pair stays: `own`, by the bank's block, else by the game's.
	_landing = _waiting(_from, "block_idle") if own else {}
	_take = {}
	hold = null


func cut_back() -> void:
	## Stopped with no block to play: straight back to how they were.
	_landing = _idle
	_take = {}
	hold = null


func settle(state: String) -> void:
	## The pair arrived in `state` (or was put there).
	waits.settle()
	if _in_flight:
		_idle = _landing
	_in_flight = false
	_take = {}
	if _idle.get("state", "") != state:
		_idle = {}
	if hold != null and hold.state != state:
		hold = null


func idle(default: String, state: String = "", side: int = 1) -> String:
	if hold != null:
		return hold.stage_clip()
	if _idle.is_empty() and gi and GiWaits.clip(state, side) != "":
		return GiWaits.clip(state, side)
	return str(_idle.get("clip", default))


func forget_landing() -> void:
	## From here on the pair waits as anybody does in this position.
	_idle = {}


func wait(arena: GrapplingArena, delta: float) -> void:
	## One frame between moves: in a gi bout the grips are fought for every few seconds.
	if gi and hold == null:
		waits.advance(arena, delta)


func seam_sec(fighters: Array[FighterRig], before: Array, planned: float) -> float:
	## Blend from the poses `before` into the ones the rigs were just put in. The measured ones hold from
	## the still wait; in the gi the pair may be anywhere in a fight for the grips.
	if not gi:
		return planned
	var sum: float = 0.0
	for index: int in fighters.size():
		var now: Array[Transform3D] = fighters[index].snapshot_world_pose()
		for bone_name: String in SEAM_BONES:
			var bone: int = fighters[index].skeleton.find_bone(bone_name)
			sum += now[bone].origin.distance_squared_to((before[index] as Array[Transform3D])[bone].origin)
	var off: float = sqrt(sum / (fighters.size() * SEAM_BONES.size()))
	return maxf(planned, minf(GrapplingArena.TRANSITION_BLEND_SEC * off / OriginalRoutes.SMOOTH_ERROR_M, MAX_SEAM_SEC))


func variant(entry: Dictionary) -> Dictionary:
	## One of the holds that share an input of the gi (GiSubmissions), never the same twice in a row; in a
	## lesson, the one it teaches.
	var holds: Array = entry.get("variants", [])
	if holds.is_empty():
		return entry
	for one: Dictionary in holds:
		if taught.has(str(one["clip"])):
			return one
	if not enabled:
		return holds[0]
	var fresh: Array = holds.filter(func(one: Dictionary) -> bool: return str(one["clip"]) != _last_variant)
	var drawn: Dictionary = fresh[rng.randi_range(0, fresh.size() - 1)]
	_last_variant = str(drawn["clip"])
	return drawn


static func camera_space(default: String, shown: String) -> Transform3D:
	## Where the clip space of the game's idle `default`, home of the original's ground cameras, sits
	## in that of the bank's idle `shown`. Mirrored, the same placement reflected in X.
	## Example: UfcGround.camera_space("HK000_00", "UG_IDLE_MOUNT_DOWN")
	var way: int = -1 if default.begins_with(MirrorBaker.PREFIX) else 1
	var mirrored: bool = shown.begins_with(MirrorBaker.PREFIX) != (way < 0)
	var key: String = "%s|%s" % [default.trim_prefix(MirrorBaker.PREFIX), oriented(shown.trim_prefix(MirrorBaker.PREFIX), mirrored)]
	var place: Array = data().get("cameras", {}).get(key, gi_data().get("cameras", {}).get(key, []))
	if place.is_empty():
		return Transform3D.IDENTITY
	return Transform3D(Basis(Vector3.UP, deg_to_rad(float(place[2])) * way), Vector3(float(place[0]) * way, 0.0, float(place[1])))


func blue_plays(blue_track: String) -> String:
	## The track Blue plays while waiting. In the game's holds the attacker is always A.
	return hold.blue_plays(blue_track) if hold != null else blue_track


func follow(progress: float) -> void:
	## advance_hold() with no pair to show it on (BoutSim).
	peak = maxf(peak, progress)
	if hold != null:
		hold.stage = StagedHold.stage_for(progress, hold.stage)


func advance_hold(arena: GrapplingArena, progress: float) -> void:
	## Follow the chase: `progress` is the meter, 0 to 1.
	peak = maxf(peak, progress)
	if hold != null:
		hold.advance(arena, progress)


func escape_entry(state: String, origin: String, side: int) -> Dictionary:
	## How the defender who won the chase gets out, {} for the game's own way.
	if hold != null:
		return hold.escape_entry(peak, side, rng)
	if not enabled or peak >= EARLY:
		return {}
	var clips: Array = (data().get("denied", {}).get(state, {}) as Dictionary).get(origin, [])
	if clips.is_empty():
		return {}
	var take: Dictionary = clips[rng.randi_range(0, clips.size() - 1)]
	return leave_entry(take, origin, str(take["blue"]), str(take["blue"]), false, int(take["side"]))


func release_entry(entry: Dictionary, side: int) -> Dictionary:
	## The attacker lets go: out of a staged hold, back to where it came from.
	return hold.release_entry(entry, side) if hold != null else entry


static func leave_entry(take: Dictionary, next: String, attacker: String, attacker_then: String, lets_go: bool, side_rel: int) -> Dictionary:
	## Route entry that leaves a hold with a clip of the bank; `attacker` is his track in it and
	## `attacker_then` the one he has in the position both go to.
	var actor: String = attacker if lets_go else GrapplingArena._other_track(attacker)
	var then: String = attacker_then if lets_go else GrapplingArena._other_track(attacker_then)
	var played: Dictionary = take.duplicate()
	played["blue"] = actor
	return {
		"clip": take["clip"], "next": next, "blue": actor, "then": "A" if next == "NEUTRAL" else then,
		"clip_side": take["clip_side"], "side_rel": side_rel, "label": "Escape -> %s" % OriginalRoutes.title(next), "take": played,
	}


func _choose(from: String, track: String, entry: Dictionary, clip: String) -> Dictionary:
	if entry.has("take"):
		return entry["take"]
	var takes: Array = _pool(from, track, clip)
	if takes.is_empty():
		return {}
	var own: bool = is_own(clip) or takes[0]["clip"].begins_with(GI_PREFIX)
	if not enabled:
		return _taught_of(takes, clip) if own else {}
	var drawn: int = rng.randi_range(0, takes.size() - (1 if own else 0))
	return takes[drawn] if drawn < takes.size() else {}


func _taught_of(takes: Array, clip: String) -> Dictionary:
	for take: Dictionary in takes:
		if str(take["clip"]).trim_suffix("_ATTEMPT_00") == str(taught.get(clip, "")):
			return take
	return takes[0]


func _pool(from: String, track: String, clip: String) -> Array:
	## The clips a move is drawn from: in the gi, most of the time, only the gi's.
	var cloth: Array = takes_for(from, track, clip, true) if gi else []
	var plain: Array = takes_for(from, track, clip)
	if cloth.is_empty() or (enabled and not clip.begins_with(GI_PREFIX) and rng.randf() >= GI_SHARE):
		return plain
	return cloth


func _drawn_defence(state: String, track: String) -> Dictionary:
	var answers: Array = GiWaits.defences(state, track)
	return {} if answers.is_empty() else answers[rng.randi_range(0, answers.size() - 1)]


func _waiting(state: String, field: String) -> Dictionary:
	if str(_take.get(field, "")) == "":
		return {}
	return {"state": state, "clip": oriented(str(_take[field]), _mirrored != (int(_take[field + "_side"]) < 0))}
