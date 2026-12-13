extends SceneTree
## Plays a whole bout CPU against CPU and saves the frames worth looking at
## (operator 10/12/2026: "rode uma partida inteira, identifique os quadros e
## veja se ficam boas"): the middle of each move, each position once settled,
## a frame every few seconds and the end of the bout. The picture is only
## drawn for those frames, so a software renderer gets through it.
## A bout.txt beside them lists each frame's clock, position and clips, and
## how deep the simulated bodies sink into each other.
## Usage (Linux, software Vulkan):
##   VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json xvfb-run -a godot
##     --fixed-fps 60 --path godot --resolution 1280x720 -s tools/capture_bout.gd
##     -- <out_dir> [ruleset] [seed] [max_shots]
## STUDIO=1 in the environment draws on a plain mat (PlainStudio), ~25x faster.

const THINK_FRAMES: Vector2i = Vector2i(40, 110)
## Physics frames after a change of position or the start of a move.
const SETTLED_AT: int = 45
const MOVE_AT: int = 24
const EVERY: int = 420
const AFTER_END: PackedInt32Array = [40, 160, 330, 520, 760]
const GIVE_UP_AT: int = 40000

var arena: GrapplingArena
var out_dir: String
var max_shots: int = 60
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()
var _blue: OpponentBrain
var _log: FileAccess
var _shots: int = 0
var _think: int = 90


func _initialize() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	out_dir = args[0]
	DirAccess.make_dir_recursive_absolute(out_dir)
	_log = FileAccess.open(out_dir.path_join("bout.txt"), FileAccess.WRITE)
	seed(int(args[2]) if args.size() > 2 else 1)
	_rng.seed = int(args[2]) if args.size() > 2 else 1
	max_shots = int(args[3]) if args.size() > 3 else max_shots
	arena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	arena.ruleset = args[1] if args.size() > 1 else "ufc_bjj"
	arena.play_pre_fight_intro = false
	arena.caf_profile = _fighter()
	root.add_child(arena)
	current_scene = arena
	_run()


static func _fighter() -> CafProfile:
	var profile: CafProfile = CafProfile.new()
	profile.face = 3
	profile.weight_lbs = 185
	profile.rashguard_kit = "kingz_brasil"
	profile.trunks_kit = "kingz"
	return profile


func _run() -> void:
	await process_frame
	arena.get_node("RenderBudget").process_mode = Node.PROCESS_MODE_DISABLED
	if OS.has_environment("STUDIO"):  # a shot in ~2 s instead of ~50 s: no venue, no HUD
		PlainStudio.install(root, arena)
	root.scaling_3d_scale = 0.75
	_blue = OpponentBrain.new(2, _rng)
	RenderingServer.render_loop_enabled = false
	var last: String = ""
	var since: int = 0
	var since_shot: int = 0
	var ended: int = -1
	for frame: int in GIVE_UP_AT:
		await physics_frame
		_play_blue()
		var now: String = "%s%d" % [arena.state_machine.current_state, arena.transition_serial if arena.is_transitioning else -1]
		since = since + 1 if now == last else 0
		last = now
		since_shot += 1
		if arena.bout.phase == BoutDirector.Phase.OVER:
			ended += 1
			if ended in AFTER_END:
				await _shot("fim_%03d" % ended)
			if ended > AFTER_END[-1]:
				break
		elif since == (MOVE_AT if arena.is_transitioning else SETTLED_AT) or since_shot > EVERY:
			since_shot = 0
			await _shot(("golpe_" if arena.is_transitioning else "pos_") + arena.state_machine.current_state)
	_log.store_line("end: %s" % [arena.bout.result])
	_log.close()
	quit()


func _play_blue() -> void:
	## The player's side: OpponentBrain picks among Blue's own routes.
	if arena.bout_finished or arena.interval or arena.is_transitioning or arena.state_machine.current_state.begins_with("SUBMIT_"):
		return
	_think -= 1
	if _think > 0:
		return
	_think = _rng.randi_range(THINK_FRAMES.x, THINK_FRAMES.y)
	var state: String = arena.state_machine.current_state
	var routes: Dictionary = arena.routes_for(state)
	if state == "NEUTRAL":
		for slot: String in routes.keys():
			if not arena.entry_in_range(slot, routes[slot] as Dictionary):
				routes.erase(slot)
	var view: OpponentBrain.BoutView = OpponentBrain.BoutView.new()
	view.own_track = arena.actor_track(false)
	view.me = 0
	view.stats = arena.bout_stats
	var slot: String = _blue.choose_slot(
		routes, state, arena.attributes_a, arena.state_machine.stamina_a.ratio(), arena.state_machine.stamina_b.ratio(), view
	)
	if not slot.is_empty():
		arena._trigger_action(slot)


func _shot(label: String) -> void:
	if _shots >= max_shots:
		return
	RenderingServer.render_loop_enabled = true
	for drawn: int in 2:
		await process_frame
	await RenderingServer.frame_post_draw
	var file: String = "%03d_%s.png" % [_shots, label]
	root.get_texture().get_image().save_png(out_dir.path_join(file))
	RenderingServer.render_loop_enabled = false
	_shots += 1
	var sink: float = RagdollShapes.overlap_m(
		RagdollShapes.world_capsules(arena.fighter_a), RagdollShapes.world_capsules(arena.fighter_b),
		ContactPairs.free_parts(arena.fighter_a, arena.fighter_b)
	)
	_log.store_line("%s\t%s\t%s\t%s\t%s\tsink %.2f m" % [
		file, arena.bout.clock_text(), arena.state_machine.current_state, arena.fighter_a.current_clip(), arena.fighter_b.current_clip(), sink
	])
	_log.flush()
