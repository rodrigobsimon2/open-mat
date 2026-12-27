class_name BoutSim
extends RefCounted
## Headless AI vs AI bout (operator 01/12/2026, AGENTS.md): the same
## routes, tags, ratings, traits, stamina, defense window, CPU brain, submission
## chase and IBJJF scoreboard as the arena, without rigs, cameras or footwork.
## Transitions last their clip's length (assets/clip_lengths.json, written by
## tools/dump_clip_lengths.gd). Used to calibrate the archetypes
## (tools/sim_matchups.gd) and to decide the other bouts of a career bracket
## (CareerTournament). Standing range is not simulated: after every reset the
## fighters need ENGAGE_SECONDS to close the distance. Judges' rulesets are
## decided on the IBJJF card (no rounds), an approximation for brackets.
## Fighter 0 plays the arena's blue track (blue_track), fighter 1 the other.
## Example: var result := BoutSim.run(attrs_a, "wrestler", attrs_b, "guard_player", 7)

const FRAME: float = 1.0 / 60.0
const DEFAULT_CLIP_SECONDS: float = 1.4
const ENGAGE_SECONDS: float = 1.5
const OPENING_FRAMES: int = 90
const HOLD_SLOTS: PackedStringArray = TransitionDefense.HOLD_SLOTS
const SPRAWL_CLIP: String = "MC101_00"
## Two CPUs both steering the chase perfectly never meet: the defender's bar is
## faster (SubmissionOctagon), so every hold would be escaped untouched. Each
## stick here misses its ideal angle by a smooth random error whose size falls
## with the chase level and grows when tired, like a human reading the arc.
## aim_noise is the per-frame step (degrees) at Fight IQ 50 and full stamina:
## With voluntary releases, recalibrated against sim_matchups (21/12/2026).
static var aim_noise: float = 9.0
const AIM_DECAY: float = 0.96
const LEAD_FRAMES: float = 20.0
## Multiplier of both fighters' CPU block chance (OpponentBrain.block_chance,
## the original TRB_Ctr). Sim only: compensate for more rapid attacks and
## the lack of PositionHold in simulated matches.
static var block_scale: float = 1.08

static var _clip_seconds: Dictionary = {}

var attrs: Array[GrapplingAttributes] = []
var brains: Array[OpponentBrain] = []
var pools: Array[StaminaPool] = []
var rules: BoutRules
var rng: RandomNumberGenerator = RandomNumberGenerator.new()
var points: IbjjfMatch = IbjjfMatch.new()
var stats: BoutStats = BoutStats.new()
## Which holds are played in stages, and so how their defender gets out (the arena's own rule).
var ground: UfcGround = UfcGround.new()
var trailed: PackedInt32Array = PackedInt32Array([0, 0])
var state: String = "NEUTRAL"
## Track of fighter 0 on the ground ("A" = top), like GrapplingArena.blue_track.
var blue_track: String = "A"
var time_left: float = 0.0
var serial: int = 0
var over: bool = false
var winner: int = -1
var method: String = ""
# Running transition.
var moving: bool = false
var actor: int = 0
var slot: String = ""
var tag: String = ""
var from_state: String = ""
var _chase_from: String = ""  # the position the running hold was locked from
var next_state: String = ""
var then_track: String = "A"
var frames: int = 0
var length_frames: int = 0
var block_frame: int = -1
var _block_decided: bool = false
var _sprawl: bool = false
var _attack_clip: String = ""
# Submission chase.
## The sim keeps the 2.5x pace its realism calibration was tuned on (~45%
## finishes, AGENTS.md); the playable clock (BoutRules.GAME_CLOCK_SCALE)
## went to 4x on 01/12/2026.
const SIM_CLOCK_SCALE: float = 2.5
var octagon: SubmissionOctagon = SubmissionOctagon.new()
var sub_attacker: int = -1
var sub_kind: String = ""
var _angles: Array[Array] = [[], []]
## Aim error of each CPU stick in the chase, degrees (smooth random walk).
var _aim_error: PackedFloat32Array = PackedFloat32Array([0.0, 0.0])
## Calibration hook (tools): replaces AIM_NOISE when positive.
var _noise_override: float = 0.0
## Calibration counters for defenses, voluntary releases and quick follow-ups.
var debug: Dictionary = {}
var _landed_at: float = INF
var _think: PackedInt32Array = PackedInt32Array([OPENING_FRAMES, OPENING_FRAMES])
var _engage_left: float = ENGAGE_SECONDS


static func run(
	a: GrapplingAttributes,
	a_archetype: String,
	b: GrapplingAttributes,
	b_archetype: String,
	seed_value: int,
	ruleset: String = "ibjjf_open",
	level: int = 3,
	ceilings: PackedFloat32Array = PackedFloat32Array(),
	weights_kg: PackedFloat32Array = PackedFloat32Array()
) -> BoutSim:
	## One whole bout; read winner, method, points and stats afterwards.
	## `ceilings`: starting stamina ceiling share of each fighter (career
	## fight day: camp fatigue, wear); empty = both fresh.
	var sim: BoutSim = BoutSim.new()
	sim.setup(a, a_archetype, b, b_archetype, seed_value, ruleset, level, ceilings, weights_kg)
	while not sim.over:
		sim.step()
	return sim


static func clip_seconds(clip: String) -> float:
	if _clip_seconds.is_empty():
		var text: String = FileAccess.get_file_as_string("res://assets/clip_lengths.json")
		var parsed: Variant = JSON.parse_string(text) if not text.is_empty() else null
		_clip_seconds = parsed if parsed is Dictionary else {"": DEFAULT_CLIP_SECONDS}
	return float(_clip_seconds.get(clip, DEFAULT_CLIP_SECONDS))


func setup(
	a: GrapplingAttributes,
	a_archetype: String,
	b: GrapplingAttributes,
	b_archetype: String,
	seed_value: int,
	ruleset: String = "ibjjf_open",
	level: int = 3,
	ceilings: PackedFloat32Array = PackedFloat32Array(),
	weights_kg: PackedFloat32Array = PackedFloat32Array()
) -> void:
	rng.seed = seed_value
	ground.rng.seed = seed_value
	if weights_kg.size() == 2:  # WeightEdge: before the pools are sized
		WeightEdge.apply(a, weights_kg[0], weights_kg[1])
		WeightEdge.apply(b, weights_kg[1], weights_kg[0])
	attrs = [a, b]
	for index: int in range(2):
		var brain_rng: RandomNumberGenerator = RandomNumberGenerator.new()
		brain_rng.seed = seed_value * 31 + index
		var archetype_id: String = a_archetype if index == 0 else b_archetype
		brains.append(OpponentBrain.new(level, brain_rng, GamePlan.for_archetype(archetype_id, attrs[index].traits, attrs[index].style)))
		var pool: StaminaPool = StaminaPool.new(attrs[index].stamina_capacity())
		if index < ceilings.size():
			pool.start_at_ceiling(ceilings[index])
		if weights_kg.size() == 2:
			pool.drain_scale = WeightEdge.stamina_scale(weights_kg[index], weights_kg[1 - index])
		pools.append(pool)
	rules = BoutRules.named(ruleset)
	ground.gi = BoutRules.is_gi(ruleset)
	time_left = rules.round_seconds
	points.reset("NEUTRAL", true, 0)
	IbjjfMatch.apply_traits(points, a, b)


func track_of(fighter: int) -> String:
	if state == "NEUTRAL":
		return "A"
	return blue_track if fighter == 0 else _other(blue_track)


func on_top(fighter: int) -> bool:
	return state.begins_with("GROUND_") and track_of(fighter) == "A"


func step() -> void:
	## One 60 Hz frame.
	if over:
		return
	if state.begins_with("SUBMIT_") and not moving and octagon.active:
		_advance_chase()
	elif moving:
		_advance_transition()
	else:
		_think_and_act()
	if over:
		return
	var engaged: bool = moving or octagon.active
	var contact: bool = state != "NEUTRAL"
	for index: int in range(2):
		pools[index].regenerate(FRAME, GrapplingEffort.regeneration_rate(attrs[index], engaged, contact))
	points.observe(_sample(), FRAME)
	if points.disqualified >= 0:
		_finish(1 - points.disqualified, "dq")
		return
	_update_clutch()
	time_left -= FRAME * SIM_CLOCK_SCALE
	stats.clock(FRAME * SIM_CLOCK_SCALE)
	if time_left <= 0.0:
		var verdict: Dictionary = points.decision()
		_finish(int(verdict["winner"]), str(verdict["kind"]))


# --- Acting -------------------------------------------------------------------


func _think_and_act() -> void:
	if state == "NEUTRAL" and _engage_left > 0.0:
		_engage_left -= FRAME
		return
	var first: int = 0 if rng.randf() < 0.5 else 1
	for fighter: int in [first, 1 - first]:
		_think[fighter] -= 1
		if _think[fighter] > 0 or moving:
			continue
		var ratio: float = pools[fighter].ratio()
		_think[fighter] = brains[fighter].think_frames(ratio)
		if rng.randf() >= OpponentBrain.act_chance(ratio, brains[fighter].reserve(_view(fighter))):
			continue
		_act(fighter)


func _act(fighter: int) -> void:
	var view: OpponentBrain.BoutView = _view(fighter)
	if brains[fighter].should_hold(state, view):
		return
	var routes: Dictionary = _routes(fighter)
	if state == "NEUTRAL":
		routes = _standing_reachable(routes)
	if on_top(fighter):
		routes = OpponentBrain.dominant_routes(routes, state)
		if routes.is_empty():
			return
	var choice: String = brains[fighter].choose_slot(
		routes, state, attrs[fighter], pools[fighter].ratio(), pools[1 - fighter].ratio(), view
	)
	if choice != "":
		if trigger(fighter, choice, routes[choice] as Dictionary) and _landed_at - time_left <= SIM_CLOCK_SCALE:
			debug["quick"] = int(debug.get("quick", 0)) + 1


func trigger(fighter: int, chosen: String, asked: Dictionary) -> bool:
	var entry: Dictionary = ground.variant(asked)
	if IbjjfScoring.prohibited(rules.id, entry):
		return false
	## Starts `entry` for `fighter` (same costs and checks as the arena).
	var route_tag: String = RouteTags.tag_of(state, entry, track_of(fighter))
	var cost: float = GrapplingEffort.transition_cost(attrs[fighter], 5.0, route_tag, attrs[1 - fighter])
	if state.begins_with("SUBMIT_") and chosen in ["escape", OriginalRoutes.COUNTER_SLOT]:
		cost = 0.0
	if pools[fighter].current < cost:
		return false
	var clip: String = str(entry.get("clip", ""))
	_attack_clip = clip
	pools[fighter].apply_drain(
		cost, GrapplingEffort.max_stamina_drain_ratio(attrs[fighter], StaminaErosion.ratio_for(clip, state))
	)
	stats.attempted(fighter, route_tag)
	var next: String = str(entry.get("next", state))
	if chosen.begins_with("sub") and next.begins_with("SUBMIT_"):
		var carry: float = 0.0
		if state.begins_with("SUBMIT_") and octagon.active:
			carry = maxf(octagon.meter, 0.0) * FighterTraits.chain_carry(attrs[fighter])
		if not state.begins_with("SUBMIT_"):
			_chase_from = state
		ground.begin(state, track_of(fighter), entry, clip, 1)
		brains[fighter].start_hold(state.begins_with("SUBMIT_"))
		_begin_chase(fighter, RouteTags.sub_kind(next), carry)
	elif state.begins_with("SUBMIT_"):
		octagon.active = false
		stats.chase_ended("cancelled")
	moving = true
	actor = fighter
	slot = chosen
	tag = route_tag
	from_state = state
	next_state = next
	then_track = str(entry.get("then", "A"))
	frames = 0
	length_frames = maxi(1, roundi(clip_seconds(clip) * 60.0))
	_block_decided = false
	_sprawl = false
	block_frame = maxi(4, brains[1 - fighter].reaction_frames(attrs[1 - fighter]))
	serial += 1
	return true


func _advance_transition() -> void:
	frames += 1
	var defender: int = 1 - actor
	if not _block_decided and not _sprawl and frames >= block_frame:
		_block_decided = true
		if not _window_open():
			debug["closed"] = int(debug.get("closed", 0)) + 1
		elif rng.randf() < _block_chance(defender):
			if pools[defender].current < GrapplingEffort.defense_cost(attrs[defender], 4.0, tag):
				debug["tired"] = int(debug.get("tired", 0)) + 1
			if _block(defender):
				return
		else:
			debug["missed"] = int(debug.get("missed", 0)) + 1
	if frames < length_frames:
		return
	moving = false
	if slot == TransitionDefense.BLOCK_SLOT:
		_settled(defender)
		return
	if _sprawl:
		state = "GROUND_SPRAWLNORMAL"
		blue_track = "A" if defender == 0 else "B"
		_settled()
		return
	stats.completed(actor, tag, from_state)
	state = next_state
	blue_track = then_track if actor == 0 else _other(then_track)
	if state == "NEUTRAL":
		blue_track = "A"
		_engage_left = ENGAGE_SECONDS
	_settled()


func _window_open() -> bool:
	if slot in HOLD_SLOTS:
		return false
	var window: int = TransitionDefense.window_for(
		attrs[actor], attrs[1 - actor], pools[actor].ratio(), pools[1 - actor].ratio(), tag, from_state
	)
	return frames >= 4 and frames <= window


func _block_chance(defender: int) -> float:
	return minf(1.0, block_scale * brains[defender].block_chance(
		attrs[defender], attrs[actor], pools[defender].ratio(), block_frame, tag, from_state
	))


func _block(defender: int) -> bool:
	## The defender pays and stops the transition; a stopped shot is sprawled
	## to the front headlock. Returns true when the transition is over.
	var cost: float = GrapplingEffort.defense_cost(attrs[defender], 4.0, tag)
	if pools[defender].current < cost:
		return false
	pools[defender].apply_drain(cost, GrapplingEffort.max_stamina_drain_ratio(attrs[defender]))
	stats.blocked(defender, tag, from_state, track_of(actor), slot)
	if tag == RouteTags.TAKEDOWN and RouteTags.is_standing(from_state):
		_sprawl = true
		frames = 0
		length_frames = roundi(clip_seconds(SPRAWL_CLIP) * 60.0)
		return false
	if brains[defender].rng.randf() < brains[defender].reversal_chance(attrs[defender], attrs[actor], tag, from_state):
		_think[defender] = OpponentBrain.MIN_THINK_FRAMES
	var answer: Dictionary = TransitionDefense.answer_for(from_state, track_of(actor), _attack_clip)
	if answer.has("block"):
		slot = TransitionDefense.BLOCK_SLOT
		frames = 0
		length_frames = maxi(1, roundi(clip_seconds(answer["block"]) * 60.0))
		return true
	moving = false
	_settled(defender)
	return true


func _settled(skip: int = -1) -> void:
	## New position: both think again (OpponentDriver._track_settle).
	stats.settled(state, blue_track)
	_landed_at = time_left if skip < 0 and state.begins_with("GROUND_") else INF
	for fighter: int in range(2):
		if fighter != skip:
			var completed: String = tag if skip < 0 else ""
			_think[fighter] = brains[fighter].settle_frames(state, completed, attrs[fighter],
				pools[fighter].ratio(), _view(fighter))


# --- Submission chase ---------------------------------------------------------


func _begin_chase(attacker: int, kind: String, carry: float) -> void:
	sub_attacker = attacker
	sub_kind = kind
	stats.chase_started(attacker, kind)
	octagon.start(
		pools[attacker].ratio(), pools[1 - attacker].ratio(),
		attrs[attacker].contest_attack_level(kind), attrs[1 - attacker].contest_defense_level(kind)
	)
	if carry > 0.0:
		octagon.attack_total = carry
		octagon.meter = float(int(carry))
	_angles = [[], []]
	_aim_error = PackedFloat32Array([0.0, 0.0])


func _advance_chase() -> void:
	var attacker: int = sub_attacker
	var defender: int = 1 - attacker
	pools[attacker].apply_drain(
		GrapplingEffort.submission_drain_rate(attrs[attacker], true) * FRAME,
		GrapplingEffort.max_stamina_drain_ratio(attrs[attacker])
	)
	pools[defender].apply_drain(
		GrapplingEffort.submission_drain_rate(attrs[defender], false) * FRAME,
		GrapplingEffort.max_stamina_drain_ratio(attrs[defender])
	)
	octagon.update_factors(
		pools[attacker].ratio(), pools[defender].ratio(),
		attrs[attacker].contest_attack_level(sub_kind), attrs[defender].contest_defense_level(sub_kind)
	)
	# Each side sees the other's arc ReactSway frames late (SubmissionContest).
	var seen_by_attacker: float = _seen(attacker, octagon.defender_angle_deg)
	var seen_by_defender: float = _seen(defender, octagon.attacker_angle_deg)
	# The attacker leads the defender's bar by its last motion (a human cuts
	# the angle instead of chasing the tail), more so with skill.
	var history: Array = _angles[attacker]
	var drift: float = 0.0
	if history.size() >= 2:
		drift = angle_difference(deg_to_rad(float(history[history.size() - 2])), deg_to_rad(float(history[history.size() - 1])))
	var lead: float = LEAD_FRAMES * lerpf(0.5, 1.5, clampf(attrs[attacker].fight_iq / 100.0, 0.0, 1.0))
	var attack_aim: float = seen_by_attacker + rad_to_deg(drift) * lead + _aim(attacker)
	var defense_aim: float = seen_by_defender + 180.0 + _aim(defender)
	var result: String = octagon.step(
		Vector2.from_angle(deg_to_rad(attack_aim)),
		Vector2.from_angle(deg_to_rad(defense_aim)),
		FRAME
	)
	var progress: float = clampf(octagon.meter / SubmissionOctagon.METER_LIMIT, 0.0, 1.0)
	stats.chase_tick(progress, FRAME)
	ground.follow(progress)
	if result == "tapout":
		stats.chase_ended("tapout")
		_finish(attacker, "submission")
		return
	if result == "escape":
		stats.chase_ended("escape")
		var counter: Dictionary = ground.escape_entry(state, _chase_from, 1)
		if counter.is_empty():
			counter = OriginalRoutes.counter(state, track_of(defender), rules.id)
		if not counter.is_empty() and trigger(defender, OriginalRoutes.COUNTER_SLOT, counter):
			return
		_release(attacker)
		return
	if brains[attacker].review_due(octagon):
		var choice: String = brains[attacker].hold_choice(state, octagon, attrs[attacker],
			_view(attacker), rules.id)
		if choice != "":
			var chosen: Dictionary = _routes(attacker)[choice]
			if trigger(attacker, choice, ground.release_entry(chosen, 1) if choice == "escape" else chosen) and choice == "escape":
				debug["let_go"] = int(debug.get("let_go", 0)) + 1


func _aim(fighter: int) -> float:
	## Smooth aim error: reading the arc is fight IQ (Fight IQ 100 halves it,
	## 0 makes it 1.5x); an empty tank adds 30%. The submission ratings already
	## act through the chase itself (SubmissionOctagon arc width and speeds):
	## scaling the aim by them too made a rating gap count twice and every
	## submission specialist finish almost every hold (01/12/2026 balance).
	var skill: float = clampf(attrs[fighter].fight_iq / 100.0, 0.0, 1.0)
	var base: float = _noise_override if _noise_override > 0.0 else aim_noise
	var noise: float = base * lerpf(1.5, 0.5, skill) * lerpf(1.3, 1.0, pools[fighter].ratio())
	_aim_error[fighter] = _aim_error[fighter] * AIM_DECAY + rng.randfn(0.0, noise)
	return _aim_error[fighter]


func _seen(fighter: int, angle: float) -> float:
	var history: Array = _angles[fighter]
	history.append(angle)
	var delay: int = roundi(4.0 * ((100.0 - attrs[fighter].fight_iq) / 100.0 + 1.0))
	while history.size() > delay + 1:
		history.remove_at(0)
	return float(history[0])


func _release(attacker: int) -> void:
	## The hold ends: the attacker plays its release route.
	octagon.active = false
	var routes: Dictionary = _routes(attacker)
	if routes.has("escape"):
		trigger(attacker, "escape", ground.release_entry(routes["escape"], 1))
	else:
		state = "GROUND_OPENGUARD"
		_settled()


# --- Bout view, scoreboard -----------------------------------------------------


func _routes(fighter: int) -> Dictionary:
	return GrapplingArena._routes_for_track(state, track_of(fighter), rules.id)


static func _standing_reachable(routes: Dictionary) -> Dictionary:
	## Once engaged every standing entry is in reach: the CPU stands at
	## 1.0-1.2 m (OpponentBrain.standing_plan), inside the shot and the
	## kani basami's 1.2-1.9 m.
	return routes


func _view(fighter: int) -> OpponentBrain.BoutView:
	var view: OpponentBrain.BoutView = OpponentBrain.BoutView.new()
	view.own_track = track_of(fighter)
	view.me = fighter
	view.stats = stats
	view.points_rules = true
	view.time_left_share = clampf(time_left / rules.round_seconds, 0.0, 1.0)
	var mine: IbjjfScoring.Card = points.cards[fighter]
	var theirs: IbjjfScoring.Card = points.cards[1 - fighter]
	view.score_diff = (mine.points - theirs.points) * 10 + (mine.advantages - theirs.advantages)
	view.stabilizing = points.pending_fighter == fighter
	view.stall_share = points.stall_share()
	return view


func _sample() -> IbjjfMatch.Sample:
	var sample: IbjjfMatch.Sample = IbjjfMatch.Sample.new()
	sample.state = state
	sample.blue_top = blue_track == "A"
	sample.transitioning = moving
	sample.initiator = actor
	sample.serial = serial
	if state.begins_with("SUBMIT_") and octagon.active:
		sample.attacker = sub_attacker
		sample.progress = clampf(octagon.meter / SubmissionOctagon.METER_LIMIT, 0.0, 1.0)
	return sample


func _update_clutch() -> void:
	for fighter: int in range(2):
		attrs[fighter].clutch_active = false
		if IbjjfScoring.behind(points.cards[fighter], points.cards[1 - fighter]):
			trailed[fighter] = 1
			attrs[fighter].clutch_active = time_left <= FighterTraits.CLUTCH_SECONDS


func _finish(who: int, kind: String) -> void:
	over = true
	winner = who
	method = kind
	moving = false
	octagon.active = false
	for fighter: int in range(2):
		attrs[fighter].clutch_active = false
		stats.add(fighter, "positions_scored", points.banked[fighter])
	stats.finish(who, kind, kind not in ["submission", "dq"], trailed)


static func _other(track: String) -> String:
	return "B" if track == "A" else "A"
