class_name StagedHold
extends RefCounted
## A submission of EA Sports UFC (mobile, 2014): the pair moves through five stages as the attacker's
## meter fills, and back as it empties (<hold>_ENTER_n leads to the loop <hold>_STAGE_n). The chase
## itself is the game's own; this only shows it. Clips in tools/ufc1_ground_table.gd (HOLDS).
## The gi's holds (tools/gi_ground_table.gd) are BeJJ's clips cut into the same stages. Out of the
## chokes only the gi has, both go back to where the hold came from; the other holds keep the game's
## own escapes and releases.
## Example: StagedHold.stage_for(0.5, 0) -> 3

const STAGES: int = 5
## The meter has to fall this far below a stage's start to leave it, or the pair would flutter.
const SLACK: float = 0.06
const STEP_BLEND_SEC: float = 0.12
## Blend added per stage skipped when a clip starts from another stage's pose.
const SKIPPED_STAGE_SEC: float = 0.08
## From this stage the hold is on: getting out of it is the bank's break.
const DEEP_STAGE: int = 3
## A pair more than one stage behind the meter hurries, this much per stage, up to twice the speed.
const HURRY: float = 0.5

var name: String
var state: String
var stage: int = 0
var _track: String
var _mirrored: bool
var _origin: String = ""
var _origin_side: int = 1
## The attacker's track in the position it came from (A on top), not the one he plays in the clips.
var _origin_track: String = "A"
## The last stage looks like the game's own hold: the game's escapes start from it too.
var _fits_game: bool = false
## How far the last stage is from the pose of the game's own hold.
var _off_game_m: float = 0.0
var _moving: bool = false


func _init(hold: String, attacker_track: String, mirrored: bool, hold_state: String) -> void:
	name = hold
	_track = attacker_track
	_mirrored = mirrored
	state = hold_state


func came_from(origin: String, track: String, side: int, end_error_m: float) -> void:
	_origin = origin
	_origin_track = track
	_origin_side = side
	_off_game_m = end_error_m
	# A hold of the gi says which way out it has; the others may take the game's where it looks alike.
	_fits_game = end_error_m > 0.0 and end_error_m <= OriginalRoutes.SMOOTH_ERROR_M and not _measured().has("games_escape")


static func stage_for(progress: float, now: int) -> int:
	## Stage of a meter at `progress` (0 to 1) for a pair that is in stage `now`.
	var up: int = clampi(floori(progress * (STAGES + 1)), 0, STAGES)
	if up >= now:
		return up
	return clampi(floori((progress + SLACK) * (STAGES + 1)), up, now)


func blue_plays(blue_track: String) -> String:
	return _track if blue_track == "A" else GrapplingArena._other_track(_track)


func stage_clip() -> String:
	return _clip("STAGE_%d" % stage)


func win_clip(rng: RandomNumberGenerator) -> String:
	## The tap. Two holds in three have a second one.
	return _clip("WIN_%d" % rng.randi_range(1, int(_measured()["wins"])))


func advance(arena: GrapplingArena, progress: float) -> void:
	if _moving and arena.fighter_a.animation_cycle.running(arena.fighter_a.anim_player):
		return
	var wanted: int = stage_for(progress, stage)
	if wanted == stage:
		if _moving:
			_moving = false
			_play(arena, stage_clip(), true, false)
		return
	_moving = true
	var deeper: bool = wanted > stage
	var crossed: int = stage + 1 if deeper else stage
	stage += 1 if deeper else -1
	_play(arena, _clip("ENTER_%d" % crossed), false, not deeper)
	_hurry(arena, absi(wanted - stage))


static func _hurry(arena: GrapplingArena, behind: int) -> void:
	if behind == 0:
		return
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		var player: AnimationPlayer = rig.anim_player
		player.play(player.current_animation, 0.0, signf(player.get_playing_speed()) * minf(1.0 + HURRY * behind, 2.0))


func skipped_blend(from_stage: int) -> float:
	## Blend into a clip that starts at `from_stage`.
	return GrapplingArena.TRANSITION_BLEND_SEC + SKIPPED_STAGE_SEC * absi(stage - from_stage)


func parting_sec() -> float:
	## Blend from this pair's pose into a clip that starts from the game's own hold.
	return OriginalRoutes.blend_sec(_off_game_m)


func escape_entry(peak: float, side: int, rng: RandomNumberGenerator) -> Dictionary:
	## The defender got out: at once, the attempt is denied; from deep in it, he breaks the hold and
	## both stand up; otherwise {} for the game's own escape, where its hold looks like this one.
	var measured: Dictionary = _measured()
	if measured.get("games_escape", false):
		return {}
	if stage >= DEEP_STAGE and not (_fits_game and rng.randf() < 0.5):
		return _leave("BREAK", _origin if measured.get("breaks_back", false) else "NEUTRAL", false, side, STAGES)
	if peak < UfcGround.EARLY or not _fits_game:
		return _leave("ATTEMPT_01", _origin, false, side, 0)
	return {}


func release_entry(entry: Dictionary, side: int) -> Dictionary:
	## The attacker lets go; `entry` is the game's own release.
	if _measured().get("games_escape", false):
		return entry
	return _leave("ATTEMPT_01", _origin, true, side, 0)


func _leave(clip: String, next: String, lets_go: bool, side: int, from_stage: int) -> Dictionary:
	var take: Dictionary = {"clip": "%s_%s" % [name, clip], "clip_side": side * (-1 if _mirrored else 1), "end_error_m": 0.0}
	take.merge(_measured().get("denied", {}) if next == _origin else {}, true)
	take["start_error_m"] = OriginalRoutes.SMOOTH_ERROR_M * skipped_blend(from_stage) / GrapplingArena.TRANSITION_BLEND_SEC
	return UfcGround.leave_entry(take, next, _track, _origin_track, lets_go, side * _origin_side)


func _measured() -> Dictionary:
	return UfcGround.hold_of(name)


func _clip(part: String) -> String:
	return UfcGround.oriented("%s_%s" % [name, part], _mirrored)


func _play(arena: GrapplingArena, clip: String, looped: bool, backwards: bool) -> void:
	arena._play_paired_aligned(clip, looped, backwards, blue_plays(arena.blue_track), STEP_BLEND_SEC)
