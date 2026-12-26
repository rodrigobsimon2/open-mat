class_name OpponentDriver
extends RefCounted
## Runs OpponentBrain for the red fighter (Fighter B) once per physics frame:
## footwork and attacks while standing, own transitions on the ground, and
## TRB/TRR-style defense of the blue fighter's transitions.
## Example: driver.tick(delta)  # after the player's controls were polled

var arena: GrapplingArena
var brain: OpponentBrain
var _think_left: int = 0
## Round start: square up before the first action (operator 28/11/2026: the CPU shot a
## single leg the instant the round restarted).
const OPENING_FRAMES: int = 90
var hold_frames: int = 0
## Footwork dead band: range error ignored, and the smallest push walked (the
## player's stick dead zone is StandingLocomotion.DEADZONE = 0.2).
const RANGE_DEADBAND_M: float = 0.12
const MIN_STEER: float = 0.25
var _last_state: String = ""
var settled_tag: String = ""
var _watched_serial: int = -1
var _reaction: int = 0
var _watched_tag: String = ""
var _watched_from: String = ""
var _decided: bool = true
## Standing plan from OpponentBrain.standing_plan(): range_m, lateral, frames left.
var _plan: Vector3 = Vector3.ZERO
## Frames left of a position hold (PositionHold): Red's own loop, stamina
## spent, Blue's moves blocked as the window opens.
var holding_frames: int = 0
## The drill partner of the academy (operator 20/12/2026: "o CPU ataca, ele tem somente
## que tentar defender"): he still blocks transitions and defends submissions.
var defend_only: bool = false


func _init(host: GrapplingArena, opponent_brain: OpponentBrain) -> void:
	arena = host
	brain = opponent_brain
	reset()


func reset() -> void:
	## New bout: wait a full think time before the first action.
	_think_left = brain.think_frames(_own_ratio())
	hold_frames = OPENING_FRAMES
	_last_state = ""
	settled_tag = ""
	_watched_serial = -1
	_decided = true
	_plan = Vector3.ZERO
	holding_frames = 0


func tick(delta: float) -> void:
	if arena.bout_finished:
		return
	if arena.is_transitioning:
		_watch_transition()
		return
	if arena.state_machine.current_state.begins_with("SUBMIT_"):
		if not defend_only and arena.submission_by_red and arena.contest != null \
				and not arena.contest.guided and brain.review_due(arena.submission_minigame):
			var slot: String = brain.hold_choice(arena.state_machine.current_state,
				arena.submission_minigame, arena.attributes_b, view(), arena.ruleset)
			if slot != "":
				arena.trigger_red_action(slot)
		return
	if defend_only:
		return  # the academy's drill partner: blocks and defends, starts nothing
	_track_settle()
	if holding_frames > 0:
		_keep_holding(delta)
		return
	if arena.state_machine.current_state == "NEUTRAL":
		_steer(delta)
	if hold_frames > 0:
		hold_frames -= 1  # squares up (footwork only) before the first action
		return
	_think_left -= 1
	if _think_left <= 0:
		_think_left = brain.think_frames(_own_ratio())
		if brain.rng.randf() < OpponentBrain.act_chance(_own_ratio(), brain.reserve(view())):
			_act()  # otherwise it rests this tick to recover stamina


func _own_ratio() -> float:
	if arena == null or arena.state_machine == null or arena.state_machine.stamina_b == null:
		return 1.0
	return arena.state_machine.stamina_b.ratio()


func _track_settle() -> void:
	var state: String = arena.state_machine.current_state
	if state != _last_state or settled_tag != "":
		_last_state = state
		holding_frames = 0  # the position it held is gone
		_think_left = brain.settle_frames(state, settled_tag, arena.attributes_b, _own_ratio(), view())
		settled_tag = ""


func view() -> OpponentBrain.BoutView:
	## The bout as the red CPU reads it: role, score, clock, stalling, stats.
	var out: OpponentBrain.BoutView = OpponentBrain.BoutView.new()
	out.own_track = arena.actor_track(true)
	out.me = 1
	out.stats = arena.bout_stats
	var director: BoutDirector = arena.bout
	if director == null:
		return out
	if director.rules != null and director.rules.round_seconds > 0.0:
		out.time_left_share = clampf(director.time_left / director.rules.round_seconds, 0.0, 1.0)
	var adcc: AdccMatch = director.adcc
	if adcc != null:
		if adcc.stage == AdccMatch.Stage.OVERTIME:
			out.time_left_share = clampf(director.time_left / director.rules.championship_seconds, 0.0, 1.0)
		out.points_rules = adcc.stage >= AdccMatch.Stage.POINTS
		out.score_diff = (adcc.cards[1].net() - adcc.cards[0].net()) * 10
		out.stabilizing = out.points_rules and adcc.pending_fighter == 1
		out.stall_share = adcc.cards[1].idle_seconds / AdccMatch.STALL_INTERVAL
		return out
	var points: IbjjfMatch = director.points
	if points != null:
		out.points_rules = true
		var red: IbjjfScoring.Card = points.cards[1]
		var blue: IbjjfScoring.Card = points.cards[0]
		out.score_diff = (red.points - blue.points) * 10 + (red.advantages - blue.advantages)
		out.stabilizing = points.pending_fighter == 1
		out.stall_share = points.stall_share()
	return out


func _act() -> void:
	var state: String = arena.state_machine.current_state
	var bout_view: OpponentBrain.BoutView = view()
	if brain.wants_position_hold(state, bout_view, _own_ratio(), arena.attributes_b.fight_iq):
		holding_frames = brain.hold_frames()
		return
	if brain.should_hold(state, bout_view):
		return  # banks the position / rides the lead, recovering in contact
	var routes: Dictionary = arena.routes_for_red(state)
	if state == "NEUTRAL":
		routes = _reachable(routes)
	if red_on_top():
		routes = OpponentBrain.dominant_routes(routes, state)
		if routes.is_empty():
			return  # holds the position and recovers (stamina contact rate)
	var stamina: StaminaPool = arena.state_machine.stamina_b
	var slot: String = brain.choose_slot(
		routes, state, arena.attributes_b, stamina.ratio(), arena.state_machine.stamina_a.ratio(),
		bout_view
	)
	if slot != "":
		arena.trigger_red_action(slot)


func _keep_holding(delta: float) -> void:
	## One frame of Red's hold; it lets go when the time is up, the position
	## changed or the stamina ran low.
	holding_frames -= 1
	var spent: bool = _own_ratio() < OpponentBrain.HOLD_STOP_RATIO
	if holding_frames <= 0 or spent or not PositionHold.applies_to(arena.state_machine.current_state):
		holding_frames = 0
		PositionHold.release(arena, true)
		return
	PositionHold.hold(arena, true, delta)


func red_on_top() -> bool:
	## Blue underneath (track B) on the ground means Red holds the top.
	return arena.blue_track == "B" and arena.state_machine.current_state.begins_with("GROUND_")


func _reachable(routes: Dictionary) -> Dictionary:
	var reachable: Dictionary = {}
	for slot: String in routes:
		if arena.entry_in_range(slot, routes[slot] as Dictionary):
			reachable[slot] = routes[slot]
	return reachable


func _watch_transition() -> void:
	## Decide once per blue transition, after the brain's reaction delay.
	if arena.transition_by_red:
		return
	if arena.transition_serial != _watched_serial:
		_watched_serial = arena.transition_serial
		_watched_tag = arena.pending_tag
		_watched_from = arena.pending_from
		_reaction = maxi(4, brain.reaction_frames(arena.attributes_b))
		_decided = false
	if holding_frames > 0 and PositionHold.applies_to(arena.pending_from) and arena.defense_window_open():
		_decided = true
		TransitionDefense.defend(arena)  # held: blocked as the window opens
		return
	if _decided or arena.transition_frames < _reaction:
		return
	_decided = true
	if arena.defense_window_open() and brain.rng.randf() < _block_chance():
		var counter: bool = (
			brain.rng.randf()
			< brain.reversal_chance(
				arena.attributes_b, arena.attributes_a, _watched_tag, _watched_from
			)
		)
		TransitionDefense.defend(arena, counter)  # a counter reverses when it can (_02)
		_think_left = 1 if counter else brain.think_frames(_own_ratio())


func _block_chance() -> float:
	return brain.block_chance(
		arena.attributes_b,
		arena.attributes_a,
		arena.state_machine.stamina_b.ratio(),
		_reaction,
		_watched_tag,
		_watched_from
	)


func _steer(delta: float) -> void:
	## Hold the planned range, pressing straight in or circling (Act 210/211).
	_plan.z -= 1.0
	if _plan.z <= 0.0:
		_plan = brain.standing_plan()
	var red: Vector3 = arena.fighter_b.get_bip_world_position()
	var blue: Vector3 = arena.fighter_a.get_bip_world_position()
	var to_blue: Vector3 = Vector3(blue.x - red.x, 0.0, blue.z - red.z)
	var distance: float = to_blue.length()
	if distance < 0.01:
		return
	var forward: Vector3 = to_blue / distance
	var desired: Vector3 = (
		forward * steer_radial(distance, _plan.x) + forward.cross(Vector3.UP) * _plan.y * 0.6
	)
	if desired.length() < MIN_STEER:
		desired = Vector3.ZERO  # at range: stand in the stance instead of shuffling
	arena.locomotion.advance_second(desired.limit_length(1.0), delta)


static func steer_radial(distance_m: float, range_m: float) -> float:
	## Stick push towards (+) or away from (-) the opponent to hold `range_m`.
	## Within RANGE_DEADBAND_M it is zero: the push used to be proportional all
	## the way down, so a 2-3 cm error became a tiny step every frame and the
	## CPU never stood still (operator 29/11/2026: "os lutadores não ficam
	## parados em idle"). Example: steer_radial(1.05, 1.0) -> 0.0
	var error: float = distance_m - range_m
	if absf(error) < RANGE_DEADBAND_M:
		return 0.0
	return clampf((error - signf(error) * RANGE_DEADBAND_M) * 2.0, -0.7, 1.0)
