class_name StagedHold
extends RefCounted
## A submission of EA Sports UFC (mobile, 2014): the pair moves through five stages as the attacker's
## meter fills, and back as it empties (<hold>_ENTER_n leads to the loop <hold>_STAGE_n). The chase
## itself is the game's own; this only shows it. Clips in tools/ufc1_ground_table.gd (HOLDS).
## BeJJ's submissions (tools/bejj_table.gd) are cut into the same stages; out of them both go back to
## the position the hold came from.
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


class Step:
	## <hold>_ENTER_<crossed>, forwards when `deeper`; `under_way`: it is playing already.
	var crossed: int
	var deeper: bool
	var under_way: bool = false
	## What is left of it at its own speed.
	var seconds: float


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
## The way between stages last taken.
var _crossed: int = 0
var _deeper: bool = true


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
	_fits_game = end_error_m > 0.0 and end_error_m <= OriginalRoutes.SMOOTH_ERROR_M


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
	_deeper = wanted > stage
	_crossed = stage + 1 if _deeper else stage
	stage += 1 if _deeper else -1
	_play(arena, _clip("ENTER_%d" % _crossed), false, not _deeper)
	_hurry(arena, absi(wanted - stage))


static func _hurry(arena: GrapplingArena, behind: int) -> void:
	if behind == 0:
		return
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		var player: AnimationPlayer = rig.anim_player
		player.play(player.current_animation, 0.0, signf(player.get_playing_speed()) * minf(1.0 + HURRY * behind, 2.0))


func leaves_from(clip: String) -> int:
	## The stage to be in when `clip` ends the hold, from the one the pair is in now
	## (tools/hold_leaves.gd).
	## Example: at stage 4, leaves_from("UG_KNEEBAR_HALF_ATTEMPT_01") -> 1
	var part: String = clip.trim_prefix(MirrorBaker.PREFIX).trim_prefix(name + "_")
	var stages: Array = (_measured().get("leaves", {}) as Dictionary).get(part, [])
	return int(stages[stage]) if not stages.is_empty() else stage


func side_to_leave(clip: String) -> int:
	## -1 where `clip`, one of the game's, fits this hold only mirrored.
	return -1 if clip in (_measured().get("leaves", {}) as Dictionary).get("turned", []) else 1


func way_to(arena: GrapplingArena, goal: int) -> Array[Step]:
	## The ways between stages from the pose the pair is in now to the stage `goal`. One under way is
	## played to its end, or back where that is the way.
	var steps: Array[Step] = []
	var at: int = stage
	var player: AnimationPlayer = arena.fighter_a.anim_player
	if _moving and arena.fighter_a.animation_cycle.running(player):
		var step: Step = _step(arena, _crossed, _deeper if goal == stage else goal > stage)
		step.under_way = true
		var done: float = player.current_animation_position
		step.seconds = step.seconds - done if step.deeper else done
		steps.append(step)
		at = _crossed if step.deeper else _crossed - 1
	while at != goal:
		steps.append(_step(arena, at + 1 if goal > at else at, goal > at))
		at += 1 if goal > at else -1
	return steps


func _step(arena: GrapplingArena, crossed: int, deeper: bool) -> Step:
	var step: Step = Step.new()
	step.crossed = crossed
	step.deeper = deeper
	step.seconds = arena.fighter_a.anim_player.get_animation("%s_ENTER_%d_A" % [name, crossed]).length
	return step


func cross(arena: GrapplingArena, step: Step, pace: float) -> void:
	## Plays one way between stages at `pace` times its speed (HoldExit).
	if not step.under_way:
		_play(arena, _clip("ENTER_%d" % step.crossed), false, not step.deeper)
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		rig.anim_player.play(rig.anim_player.current_animation, 0.0, pace if step.deeper else -pace)


func skipped_blend(clip: String) -> float:
	## Blend into a clip that ends the hold, longer the further it starts from the stage it is played
	## from.
	var starts: int = 0 if clip.ends_with("_ATTEMPT_01") else STAGES
	return GrapplingArena.TRANSITION_BLEND_SEC + SKIPPED_STAGE_SEC * absi(leaves_from(clip) - starts)


func parting_sec() -> float:
	## Blend from this pair's pose into a clip that starts from the game's own hold.
	return OriginalRoutes.blend_sec(_off_game_m)


func escape_entry(peak: float, side: int, rng: RandomNumberGenerator) -> Dictionary:
	## The defender got out: at once, the attempt is denied; from deep in it, he breaks the hold and
	## both stand up; otherwise {} for the game's own escape, where its hold looks like this one.
	if stage >= DEEP_STAGE and not (_fits_game and rng.randf() < 0.5):
		return _leave("BREAK", _origin if _measured().get("breaks_back", false) else "NEUTRAL", false, side)
	if peak < UfcGround.EARLY or not _fits_game:
		return _leave("ATTEMPT_01", _origin, false, side)
	return {}


func release_entry(entry: Dictionary, side: int) -> Dictionary:
	## The attacker lets go; `entry` is the game's own release.
	return _leave("ATTEMPT_01", _origin, true, side)


func _leave(part: String, next: String, lets_go: bool, side: int) -> Dictionary:
	var clip: String = "%s_%s" % [name, part]
	var take: Dictionary = {"clip": clip, "clip_side": side * (-1 if _mirrored else 1), "end_error_m": 0.0}
	take.merge(_measured().get("denied", {}) if next == _origin else {}, true)
	if next == "NEUTRAL":
		take["end_error_m"] = float(_measured().get("break_error_m", 0.0))
	take["start_error_m"] = OriginalRoutes.SMOOTH_ERROR_M * skipped_blend(clip) / GrapplingArena.TRANSITION_BLEND_SEC
	return UfcGround.leave_entry(take, next, _track, _origin_track, lets_go, side * _origin_side)


func _measured() -> Dictionary:
	return UfcGround.hold_of(name)


func _clip(part: String) -> String:
	return UfcGround.oriented("%s_%s" % [name, part], _mirrored)


func _play(arena: GrapplingArena, clip: String, looped: bool, backwards: bool) -> void:
	arena._play_paired_aligned(clip, looped, backwards, blue_plays(arena.blue_track), STEP_BLEND_SEC)
