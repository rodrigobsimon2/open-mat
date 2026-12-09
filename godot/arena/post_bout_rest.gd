class_name PostBoutRest
extends RefCounted
## What a fighter does once the post-bout celebration is over (operator,
## 09/12/2026): he waits in Mixamo's Idle, the winner in Happy Idle, and
## sometimes, not always, sits down on the mat for a while (Male Sitting
## Pose) and gets up again (Standing Up). Standing Up played backwards sits
## him down. Example: var rest := PostBoutRest.begin(rig, false, true, rng)

enum Step { STANDING, SITTING_DOWN, SITTING, GETTING_UP }

const SIT_CLIP: String = "MX_FLOOR_SIT"
const STAND_UP_CLIP: String = "MX_STAND_UP"
## Standing Up rises between 1 s and 4 s; from 4 s backwards he sits down.
const SIT_DOWN_FROM_SEC: float = 4.0
const SIT_DELAY_SEC: float = 1.2
const SIT_SECONDS: Vector2 = Vector2(3.0, 6.0)
const BLEND_SEC: float = 0.4
## How often the one without the win sits down (a draw: each fighter).
const LOSER_SIT_CHANCE: float = 0.4
const DRAW_SIT_CHANCE: float = 0.25

var rig: FighterRig
var step: Step = Step.STANDING
var happy: bool = false
var sits: bool = false
var timer: float = 0.0
var _rng: RandomNumberGenerator


static func begin(fighter: FighterRig, won: bool, will_sit: bool, rng: RandomNumberGenerator) -> PostBoutRest:
	var rest: PostBoutRest = PostBoutRest.new()
	rest.rig = fighter
	rest.happy = won
	rest.sits = will_sit
	rest.timer = SIT_DELAY_SEC
	rest._rng = rng
	PostBoutClips.settle(fighter, not won)
	return rest


static func sit_chance(won: bool, draw: bool) -> float:
	## Example: sit_chance(false, false) -> 0.4; the winner never sits.
	if draw:
		return DRAW_SIT_CHANCE
	return 0.0 if won else LOSER_SIT_CHANCE


func advance(delta: float) -> void:
	timer -= delta
	match step:
		Step.STANDING:
			if sits and timer <= 0.0:
				sits = false
				_start(STAND_UP_CLIP, false, true, SIT_DOWN_FROM_SEC)
				step = Step.SITTING_DOWN
		Step.SITTING_DOWN:
			if rig.current_position() <= 0.05:
				_start(SIT_CLIP, true, false, 0.0)
				timer = _rng.randf_range(SIT_SECONDS.x, SIT_SECONDS.y)
				step = Step.SITTING
		Step.SITTING:
			if timer <= 0.0:
				_start(STAND_UP_CLIP, false, false, 0.0)
				step = Step.GETTING_UP
		Step.GETTING_UP:
			if rig.current_position() >= rig.anim_player.current_animation_length - 0.05:
				PostBoutClips.settle(rig, not happy)
				step = Step.STANDING


func _start(clip: String, looped: bool, backwards: bool, at_sec: float) -> void:
	## Start `clip` at `at_sec` blending from the pose on screen, keeping the
	## body where it stands on the mat.
	var visible: Array[Transform3D] = rig.snapshot_world_pose()
	var before: Vector3 = rig.get_bip_world_position()
	rig.crossfade_to(clip, looped, 0.0, backwards)
	rig.anim_player.seek(at_sec, true)
	var after: Vector3 = rig.get_bip_world_position()
	rig.global_position += Vector3(before.x - after.x, 0.0, before.z - after.z)
	rig.blend_from_world(visible, BLEND_SEC)
