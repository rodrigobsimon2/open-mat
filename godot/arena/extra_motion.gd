class_name ExtraMotion
extends RefCounted
## Installs paired original clips exported by tools/export_paired_motion_library.py
## onto a rig without re-exporting the fighter GLB.

const LEG_LOCKS_PATH: String = "res://assets/motion_extra/leg_locks.res"
const GUARD_PULL_PATH: String = "res://assets/motion_extra/guard_pull.res"
const GUARD_ATTACKS_PATH: String = "res://assets/motion_extra/guard_attacks.res"
const SINGLE_LEG_PATH: String = "res://assets/motion_extra/single_leg.res"
const NAVIGATION_PATH: String = "res://assets/motion_extra/navigation.res"
const ORIGINAL_GRAPH_PATH: String = "res://assets/motion_extra/original_graph.res"
const STANDING_ENTRIES_PATH: String = "res://assets/motion_extra/standing_entries.res"
## FC double legs and the clinch throws (preset standing_throws).
const STANDING_THROWS_PATH: String = "res://assets/motion_extra/standing_throws.res"
## Paired stepping clips of the six grips (preset clinch_walk).
const CLINCH_WALK_PATH: String = "res://assets/motion_extra/clinch_walk.res"
## Paired block (_01) and active reversal (_02) of transitions (TransitionDefense).
const TRANSITION_DEFENSE_PATH: String = "res://assets/motion_extra/transition_defense.res"
## Paired loops of holding a position (preset position_hold, PositionHold).
const POSITION_HOLD_PATH: String = "res://assets/motion_extra/position_hold.res"
## Ground pairs of EA Sports UFC mobile (tools/ant_bank, tools/build_ufc1_ground.gd, UfcGround).
const UFC1_GROUND_PATH: String = "res://assets/motion_extra/ufc1_ground.res"
## The techniques of the gi (tools/unity_clips, tools/build_gi_ground.gd), only for bouts in it.
const GI_GROUND_PATH: String = "res://assets/motion_extra/gi_ground.res"
const GI_LIBRARY_PATHS: Array[String] = [GI_GROUND_PATH]
const LIBRARY_PATHS: Array[String] = ["res://assets/motion_extra/double_leg.res", STANDING_ENTRIES_PATH, LEG_LOCKS_PATH, GUARD_PULL_PATH, GUARD_ATTACKS_PATH, SINGLE_LEG_PATH, ORIGINAL_GRAPH_PATH, STANDING_THROWS_PATH, CLINCH_WALK_PATH, TRANSITION_DEFENSE_PATH, POSITION_HOLD_PATH, UFC1_GROUND_PATH]


## Libraries already read, by path (operator 14/12/2026: the suites "demoram muito").
static var _libraries: Dictionary[String, AnimationLibrary] = {}


static func install(rig: FighterRig, library_path: String) -> void:
	## Example: ExtraMotion.install(arena.fighter_a, ExtraMotion.LEG_LOCKS_PATH).
	if not _libraries.has(library_path):
		_libraries[library_path] = load(library_path) as AnimationLibrary
	var source: AnimationLibrary = _libraries[library_path]
	if source == null:
		push_error("ExtraMotion: missing library %s; run tools/export_paired_motion_library.py" % library_path)
		return
	_merge(source, rig.anim_player.get_animation_library(""))
	AnimationCycle.register_events(_manifest_events(library_path))


static func _merge(source: AnimationLibrary, destination: AnimationLibrary) -> void:
	## Every clip that comes in makes each player on the library go through all of them again: with the
	## gi's 4300 over the 7100 already there, more than a minute and a half to open a bout (27/12/2026).
	## The players hear of it once, at the end.
	var news: Array[StringName] = []
	destination.set_block_signals(true)
	for clip: StringName in source.get_animation_list():
		var animation: Animation = source.get_animation(clip)
		# Every rig shares the fighter scene's library: a clip another rig already put
		# there stays (each change made every player rebuild its caches, 1.8 s a rig).
		if destination.has_animation(clip) and destination.get_animation(clip) == animation:
			continue
		# Libraries use the current YANM decoder, so they replace older GLB copies
		# (LH000: 0x0004 channel missing in the GLB).
		if destination.has_animation(clip):
			destination.remove_animation(clip)
		destination.add_animation(clip, animation)
		news.append(clip)
	destination.set_block_signals(false)
	if not news.is_empty():
		destination.animation_added.emit(news.back())


static func _manifest_events(library_path: String) -> Dictionary:
	var manifest_path: String = library_path.get_basename() + ".json"
	var manifest: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(manifest_path)) as Dictionary
	if manifest == null:
		push_error("ExtraMotion: unreadable manifest %s; expected JSON with 'events'" % manifest_path)
		return {}
	return manifest.get("events", {}) as Dictionary
