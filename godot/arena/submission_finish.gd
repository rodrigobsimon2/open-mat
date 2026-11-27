class_name SubmissionFinish
extends RefCounted
## Native paired completion motions: defender taps, both remain in the terminal pose.

const LIBRARY_PATH: String = "res://assets/submission/submission_finish.res"
const COMPLETION_CLIPS: Dictionary[String, String] = {
	"SUBMIT_KIMURA_HALF": "LB020_00",
	"SUBMIT_KATAGATAME_MOUNT": "LC020_00",
	"SUBMIT_ARMBAR_MOUNT": "LD020_00",
	"SUBMIT_RNC": "LE020_00",
	"SUBMIT_KIMURA_SIDE": "LL020_00",
	"SUBMIT_CHOKENORTHSOUTH": "LN020_00",
	"SUBMIT_GUILLOTINE_SPRAWL": "LT020_00",
	# Leg lock completions live in assets/motion_extra/leg_locks.res.
	"SUBMIT_KNEEBAR": "LA020_00",
	"SUBMIT_HEELHOOK": "LP020_00",
	"SUBMIT_ACHILLES": "LQ020_00",
	"SUBMIT_TOEHOLD": "LR020_00",
	"SUBMIT_INSIDE_HEELHOOK": "KJ020_00",
	# Guard submissions live in assets/motion_extra/guard_pull.res.
	"SUBMIT_TRIANGLE_GUARD": "LF020_00",
	"SUBMIT_KIMURA_GUARD": "LK020_00",
	"SUBMIT_OMOPLATA": "LS020_00",
	# Armbar from guard (flying armbar CB800, open guard HA262): guard_attacks.res.
	"SUBMIT_ARMBAR_GUARD": "LH020_00",
}


static func install(rig: FighterRig) -> void:
	## Add original one-shots to the existing rig; e.g. install(arena.fighter_b).
	var source: AnimationLibrary = load(LIBRARY_PATH) as AnimationLibrary
	var destination: AnimationLibrary = rig.anim_player.get_animation_library("")
	for clip: StringName in source.get_animation_list():
		if not destination.has_animation(clip):
			destination.add_animation(clip, source.get_animation(clip))


static func clip_for_state(state: String) -> String:
	## Empty means unsupported, never substitute an escape motion for success.
	return COMPLETION_CLIPS.get(state, OriginalRoutes.finish(state))
