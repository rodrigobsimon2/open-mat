class_name UfcGround
extends RefCounted
## Ground clips of EA Sports UFC (mobile, 2014) as further takes of the moves the game already has,
## and the few trades it did not have (operator 26/12/2026: "implementar tudo de chão do ufc
## mobile 1"). Input, cost and rules are those of the move a take stands in for; only the clip
## changes. Fits measured by tools/measure_ufc1_ground.gd.
## Example: arena.ground.begin("GROUND_HALFGUARD", "A", entry, "HD201_00", 1) -> {clip, blue, …}

const DATA_PATH: String = "res://assets/ufc1_ground.json"
const PREFIX: String = "UG_"
## Share of a clip after which it only settles, so the next technique may take over (ChainWindow).
const CHAIN_FROM: float = 0.85
## A hold that never got this far is an attempt denied: both go back to where it came from.
const EARLY: float = 0.25
static var _data: Dictionary = {}

## Off, the game keeps its own clip wherever it has one (lessons, tests that name a clip).
var enabled: bool = true
## The ragdoll moves the bank's clips too (tools/measure_ufc1_crossing.gd compares both).
var simulate: bool = false
var rng: RandomNumberGenerator = RandomNumberGenerator.new()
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
var _in_flight: bool = false


static func data() -> Dictionary:
	if _data.is_empty() and FileAccess.file_exists(DATA_PATH):
		_data = JSON.parse_string(FileAccess.get_file_as_string(DATA_PATH)) as Dictionary
	return _data


static func routes() -> Array:
	## Trades only this bank has, in the format of OriginalRoutes, and the moves of the places only
	## BeJJ's clips lead to.
	return data().get("routes", []) + BejjMoves.shared_routes()


static func state_clip(state: String, field: String) -> String:
	## Clip of a position only this bank has. state_clip("SUBMIT_INVERTED_TRIANGLE_SIDE", "idle")
	var states: Dictionary = data().get("states", {})
	return str((states[state] as Dictionary).get(field, "")) if states.has(state) else BejjMoves.state_clip(state, field)


static func hold_of(name: String) -> Dictionary:
	## What was measured of a staged hold, of either bank.
	return data()["holds"].get(name, BejjMoves.data().get("holds", {}).get(name, {}))


static func takes_for(state: String, track: String, clip: String) -> Array:
	if BejjMoves.is_own(clip):
		return BejjMoves.takes_for(state, track, clip)
	return data().get("takes", {}).get(TransitionDefense.key(state, track, clip), [])


static func ways_out() -> PackedStringArray:
	## Every clip that ends a hold in favour of the defender, or lets go of it.
	var clips: PackedStringArray = []
	for hold: String in data().get("holds", {}).keys() + BejjMoves.data().get("holds", {}).keys():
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
	## Whether the clip is of this bank or of BeJJ. Example: is_own("UG_IDLE_MOUNT_DOWN") -> true
	return clip.begins_with(PREFIX) or BejjMoves.is_own(clip)


func begin(from: String, track: String, entry: Dictionary, clip: String, side: int) -> Dictionary:
	## A move starts from `from`, by the fighter on `track`, with the pair on `side`. Returns what is
	## shown in place of `clip`: {clip, blue (the actor's track), blend, settle}, {} for `clip` itself.
	parting_sec = hold.parting_sec() if hold != null else 0.0
	hold = null
	peak = 0.0
	_from = from
	_landing = {}
	_in_flight = true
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


func block_clip() -> String:
	## The bank's own answer to the move now playing, "" where it has none.
	return oriented(str(_take.get("block", "")), _mirrored)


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
	if _in_flight:
		_idle = _landing
	_in_flight = false
	_take = {}
	if _idle.get("state", "") != state:
		_idle = {}
	if hold != null and hold.state != state:
		hold = null


func leave_bank_idle() -> bool:
	## A solo PositionHold needs both rigs in the original idle space.
	## Example: after UG_IDLE_GUARD_DOWN, leave_bank_idle() returns true once.
	if _idle.is_empty() or _in_flight or hold != null:
		return false
	_idle = {}
	return true


func idle(default: String) -> String:
	return hold.stage_clip() if hold != null else str(_idle.get("clip", default))


static func camera_space(default: String, shown: String) -> Transform3D:
	## Where the clip space of the game's idle `default`, home of the original's ground cameras, sits
	## in that of the bank's idle `shown`. Mirrored, the same placement reflected in X.
	## Example: UfcGround.camera_space("HK000_00", "UG_IDLE_MOUNT_DOWN")
	var way: int = -1 if default.begins_with(MirrorBaker.PREFIX) else 1
	var mirrored: bool = shown.begins_with(MirrorBaker.PREFIX) != (way < 0)
	var key: String = "%s|%s" % [default.trim_prefix(MirrorBaker.PREFIX), oriented(shown.trim_prefix(MirrorBaker.PREFIX), mirrored)]
	var place: Array = data().get("cameras", {}).get(key, BejjMoves.data().get("cameras", {}).get(key, []))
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


func side_to_leave(entry: Dictionary) -> int:
	## -1 where the pair has to change sides for `entry`, a clip of the game, to fit the staged hold
	## it leaves. Only the picture: mirrored, the position is the same.
	return hold.side_to_leave(str(entry.get("clip", ""))) if hold != null else 1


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
	var takes: Array = takes_for(from, track, clip)
	if takes.is_empty():
		return {}
	var own: bool = is_own(clip)
	if not enabled:
		return takes[0] if own else {}
	var drawn: int = rng.randi_range(0, takes.size() - (1 if own else 0))
	return takes[drawn] if drawn < takes.size() else {}


func _waiting(state: String, field: String) -> Dictionary:
	if str(_take.get(field, "")) == "":
		return {}
	return {"state": state, "clip": oriented(str(_take[field]), _mirrored != (int(_take[field + "_side"]) < 0))}
