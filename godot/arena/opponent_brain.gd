class_name OpponentBrain
extends RefCounted
## Red fighter decisions modelled on the original CPU (AGENTS.md).
## Sources: DAT/ai/ai_script.pac GrdAction.lua (DifficultyWait, WaitAttack,
## ReactSway, TRB_Ctr, TRR_Ctr, StandardSubmittion, C1_BJJ standing loop) and
## default.xex via REA: 0x82d9a6d0 enables a tree node only when
## (1 << (5 - level)) & mask != 0; 0x82d938f0 rolls a weight-proportional roulette.
## Example: var slot: String = brain.choose_slot(routes, "GROUND_MOUNT", attrs, 0.8, 0.4)

## DifficultyWait extra frames per Player.GetSt(324) level 0..4.
const LEVEL_EXTRA_WAIT: Array[int] = [30, 12, 0, 0, 0]
## WaitAttack: GameSys.Random(60); skipped when the roll is <= level * 20.
const ATTACK_WAIT_FRAMES: int = 60
## Adaptation: the player always gets a first chance after each settle.
const MIN_THINK_FRAMES: int = 12
## TRB_Ctr has no per-level scale beyond its fast-reaction bonus (x1.5/x2 at
## level >= 3); the 0.30..1.0 scale used before made passes too easy (operator
## 30/11/2026) and was removed.
## Share of GrdAction's 764 weighted leaves enabled per level (150/266/489/673/647
## of 756 at level 5; analysis/ai/grd_action_tree.json): narrower repertoire when easy.
const LEVEL_REPERTOIRE: Array[float] = [0.20, 0.35, 0.65, 0.89, 0.86]
const TRANSITION_WEIGHT: float = 100.0  # most GrdAction leaves weigh 100
const SUB_SLOTS: Array[String] = ["sub", "sub_alt", "sub_third", "sub_fourth", "sub_page2", "sub_page2_alt", "sub_page2_third", "sub_page2_fourth"]  # = ControlScheme.SUB_SLOTS
## Top positions ranked by the IBJJF points of the rules module (mount and back
## 4, pass to side control/north-south/turtle top 3 + control, guard 0).
## Adaptation (operator 30/11/2026: "não estabiliza numa posição boa, não para
## de se mexer e gasta toda energia"): the original GrdAction tree's conditions
## are not decoded, so on top of a rank >= HOLD_RANK position the CPU only
## submits or advances; otherwise it holds and recovers.
const TOP_RANK: Dictionary = {
	"GROUND_OPENGUARD": 1,
	"GROUND_DELARIVAGUARD": 1,
	"GROUND_OPENGUARDCLINCH": 1,
	"GROUND_HALFGUARD": 2,
	"GROUND_DEEPHALFGUARD": 2,
	"GROUND_SPRAWLNORMAL": 2,
	"GROUND_BACKSIDECTRL": 3,
	"GROUND_SIDECTRL": 3,
	"GROUND_NORTHSOUTHNORMAL": 3,
	"GROUND_MOUNT": 4,
	"GROUND_BACKMOUNTNORMAL": 4,
}
const HOLD_RANK: int = 3
## Level (0 to 4) from which the CPU jumps on submissions and does the berimbolo, and how much less it
## backs away from a De La Riva than it plays it. Calibration, 29/12/2026.
const SPECIALS_LEVEL: int = 3
const BACK_OFF_SCALE: float = 0.3
## Fatigue (prototype, operator 27/11/2026: "even without energy he does
## everything"): a tired CPU rests instead of attacking, thinks slower and
## defends less. Stamina ratio where it stops acting / acts at full rate.
const REST_RATIO: float = 0.08
const FRESH_RATIO: float = 0.5
## Think time multiplier when empty (1.0 when fresh).
const TIRED_THINK_SCALE: float = 3.0
## Block chance multiplier at zero stamina (1.0 when fresh).
const TIRED_BLOCK_SCALE: float = 0.05
## Stamina share from which the CPU blocks at its full rate.
const TIRED_BLOCK_FULL: float = 0.35
## Stamina share the CPU keeps to block with (reserve), and when ahead late.
const RESERVE: float = 0.35
## Holding the position (PositionHold, operator 06/12/2026: "coloque o CPU
## para segurar, lembrando que isso gasta energia"). Prototype numbers: the
## CPU holds only above HOLD_MIN_RATIO of its stamina and lets go below
## HOLD_STOP_RATIO; underneath a bad position it holds on HOLD_CHANCE_BOTTOM
## of its turns (QI raises it), on top while banking a position or riding a lead.
const HOLD_MIN_RATIO: float = 0.4
const HOLD_STOP_RATIO: float = 0.25
const HOLD_CHANCE_BOTTOM: float = 0.25
const HOLD_SECONDS_MIN: float = 1.5
const HOLD_SECONDS_MAX: float = 4.0
const RESERVE_AHEAD: float = 0.45

## Late in the bout (share of the clock left) the score changes the plan.
const LATE_SHARE: float = 0.25
## Bad bottom positions: escaping them comes first.
const BAD_BOTTOM: PackedStringArray = ["mount", "back", "side", "turtle", "front_headlock"]
## Each own attempt of a tag the opponent stopped (more than it worked)
## multiplies its weight by this, down to ADAPT_FLOOR (B5 adaptation).
const ADAPT_STEP: float = 0.75
const ADAPT_FLOOR: float = 0.3
## Position before submission: tagged holds weigh this share of the original
## StandardSubmittion weight (the MMA original went for one on half of its
## ground actions; submission_weight still doubles on a tired target).
const SUBMISSION_SHARE: float = 0.45
## Weight of an "escape" that ends underneath in the mount or the back.
const BLUNDER_SCALE: float = 0.05

## Reading time (operator 01/12/2026: "simular real"): the original CPU
## thinks again every 12 frames at level 3+ and burned its tank by mid-bout.
## Real grapplers set up each attempt; READ_PACE stretches the think time:
## 14 = ~2.8 s between decisions, about 7 s of the 2.5x IBJJF clock, the pace
## at which pro bouts end on close scores (tools/sim_matchups.gd calibration
## 01/12/2026, AGENTS.md).
static var read_pace: float = 14.0

var level: int = 2
var rng: RandomNumberGenerator
## Archetype game plan (GamePlan); neutral when the opponent has none.
var plan: GamePlan = GamePlan.for_archetype("")
var _review_at: float = 0.0
var _last_meter: float = 0.0
var _switched: bool = false
var _committed: bool = false
var _regroup: bool = false
var _scrambling: bool = false


class BoutView:
	## What the CPU reads from the bout (the arena or BoutSim fills it).
	extends RefCounted
	var own_track: String = "A"
	## Points rules: own score minus the opponent's (points x 10 + advantages).
	var score_diff: int = 0
	var points_rules: bool = false
	## Share of the bout clock left (1 at the bell, 0 at the end).
	var time_left_share: float = 1.0
	## Own scoring position still being stabilized (IbjjfMatch pending).
	var stabilizing: bool = false
	## Share of the stalling clock run while this fighter is the passive one.
	var stall_share: float = 0.0
	## Own BoutStats index and the bout's stats (adaptation), or null.
	var me: int = 1
	var stats: BoutStats = null

	func leading_late() -> bool:
		return points_rules and score_diff > 0 and time_left_share < OpponentBrain.LATE_SHARE

	func behind_late() -> bool:
		return points_rules and score_diff < 0 and time_left_share < OpponentBrain.LATE_SHARE


func _init(com_level: int = 2, random: RandomNumberGenerator = null, game_plan: GamePlan = null) -> void:
	level = clampi(com_level, 0, 4)
	rng = random if random != null else RandomNumberGenerator.new()
	if game_plan != null:
		plan = game_plan


static func level_enabled(mask: int, com_level: int) -> bool:
	## 0x82d9a6d0: bit 5 is level 0, bit 0 is level 5; e.g. mask 0x07 => levels 3..5.
	return ((1 << (5 - clampi(com_level, 0, 5))) & mask) != 0


func think_frames(own_ratio: float = 1.0) -> int:
	## Frames before the next own action (WaitAttack + DifficultyWait), longer
	## when tired.
	var wait: int = rng.randi_range(0, ATTACK_WAIT_FRAMES - 1)
	if wait <= level * 20:
		wait = 0
	var fatigue: float = clampf(own_ratio / FRESH_RATIO, 0.0, 1.0)
	var frames: int = maxi(MIN_THINK_FRAMES, wait + LEVEL_EXTRA_WAIT[level])
	# Reading time is added once, the same at every level (multiplying the
	# easy levels' extra wait by it left a level 0 CPU idle for 10 s).
	var reading: float = MIN_THINK_FRAMES * maxf(read_pace - 1.0, 0.0)
	return maxi(
		MIN_THINK_FRAMES,
		roundi((frames + reading) * lerpf(TIRED_THINK_SCALE, 1.0, fatigue) * plan.pace)
	)


func start_hold(chained: bool) -> void:
	_regroup = false
	_committed = false
	_switched = chained
	_last_meter = 0.0
	_review_at = 1.3 - 0.15 * level


func review_due(chase: SubmissionOctagon) -> bool:
	return chase.active and chase.elapsed_seconds >= _review_at


## Open Mat calibration. Read the visible chase periodically, never the other stick.
func hold_choice(state: String, chase: SubmissionOctagon, own: GrapplingAttributes,
		view: BoutView, ruleset: String) -> String:
	if not review_due(chase):
		return ""
	_review_at = chase.elapsed_seconds + 0.7 - 0.08 * level
	var gain: float = chase.meter - _last_meter
	_last_meter = chase.meter
	if chase.meter >= 70.0 or gain >= 6.0:
		return ""
	var routes: Dictionary = GrapplingArena._routes_for_track(state, view.own_track, ruleset)
	if not routes.has("escape"):
		return ""
	var defender: String = "B" if view.own_track == "A" else "A"
	var counter: Dictionary = OriginalRoutes.counter(state, defender, ruleset)
	# 'then' belongs to the mover. A defender landing on A puts us underneath.
	var loss: float = 0.0
	if not counter.is_empty():
		loss = maxf(0.0, _control(routes["escape"]) + _control(counter))
	var urgency: float = loss * 6.0 + (chase.defender_stamina - chase.attacker_stamina) * 18.0
	urgency += (own.fight_iq - own.submission_offense) * 0.5
	urgency += 12.0 * (1.0 - plan.lean("risk"))
	if view.leading_late():
		urgency += 16.0 * plan.lean("lead")
	elif view.behind_late():
		urgency -= 26.0
	var spent: bool = chase.attacker_stamina < 0.15
	var losing: bool = chase.meter < clampf(urgency - 60.0, -95.0, -15.0)
	var stalled: bool = chase.elapsed_seconds >= 3.0 and gain <= 1.0 and chase.meter < 25.0
	if not spent and not losing and not stalled and chase.hold_seconds_left > 1.0:
		return ""
	# One switch per attack, so cyclic pairs cannot reset the chase indefinitely.
	if not _switched and chase.attacker_stamina > 0.32 and chase.meter > -65.0:
		for slot: String in known_slots(routes, state, view.own_track):
			if slot not in SUB_SLOTS:
				continue
			var target: String = routes[slot]["next"]
			if target == state or not target.begins_with("SUBMIT_"):
				continue
			var appetite: float = plan.weight(RouteTags.SUB_CHAIN) * plan.weight(RouteTags.sub_kind(target))
			if rng.randf() < clampf(0.22 * appetite - urgency * 0.004, 0.02, 0.85):
				return slot
	var danger: bool = losing or (stalled and urgency > 28.0) or chase.hold_seconds_left <= 1.0
	if not spent:
		if loss <= 0.0 or not danger:
			return ""
		# One read per threat. Redrawing every tick would make every CPU let go
		# before the defender could ever earn the counter.
		if not _committed and not view.leading_late() and chase.meter > -85.0:
			var insist: float = 0.30 * plan.lean("risk") - 0.05 * level
			insist += (own.submission_offense - own.fight_iq) * 0.01
			_committed = rng.randf() < clampf(insist, 0.04, 0.65)
		if _committed and not view.leading_late():
			return ""
	_regroup = true
	return "escape"


static func _control(route: Dictionary) -> float:
	var state: String = route["next"]
	if RouteTags.is_standing(state):
		return 0.0
	var rank: float = float(TOP_RANK.get(state, 1 if RouteTags.is_guard(state) else 3))
	return rank if route.get("then", "A") == "A" else -rank


## Only the first decision in a loose position gets a shorter setup.
func settle_frames(state: String, tag: String, own: GrapplingAttributes, ratio: float, view: BoutView) -> int:
	var normal: int = think_frames(ratio)
	_scrambling = false
	_regroup = _regroup and tag == RouteTags.RELEASE
	if not state.begins_with("GROUND_") or ratio < reserve(view) or should_hold(state, view):
		return normal
	if tag not in RouteTags.DYNAMIC and tag not in [
		RouteTags.RELEASE, RouteTags.PASS, RouteTags.ADVANCE, TransitionDefense.REVERSAL_SLOT
	]:
		return normal
	var bottom: bool = view.own_track == "B"
	var skill: float = own.rating("bottom_defense" if bottom else "top_offense")
	var burst: float = (own.explosion() + skill + own.cardio) / 3.0
	var intent: float = plan.weight(RouteTags.GUARD_RECOVERY if bottom else RouteTags.BACK_TAKE)
	var chance: float = 0.35 + (burst - 60.0) * 0.009 + (intent - 1.0) * 0.08
	if bottom and RouteTags.position(state) in BAD_BOTTOM:
		chance += 0.25
	chance += (1.0 - plan.pace) + (0.15 if view.behind_late() else 0.0)
	if rng.randf() >= clampf(chance * minf(1.0, ratio / FRESH_RATIO), 0.08, 0.85):
		return normal
	var delay: float = (44.0 - level * 4.0 - (burst - 50.0) * 0.4) * plan.pace
	_scrambling = true
	return mini(normal, maxi(MIN_THINK_FRAMES, roundi(delay)))


static func act_chance(own_ratio: float, reserve: float = REST_RATIO) -> float:
	## Chance to act on a think tick: ~0 at the reserve (it rests to recover),
	## 1 from reserve + (FRESH_RATIO - REST_RATIO) up.
	return smoothstep(reserve, reserve + FRESH_RATIO - REST_RATIO, clampf(own_ratio, 0.0, 1.0))


func reserve(view: BoutView) -> float:
	## Stamina kept for defending (operator: the CPU "gasta toda energia" and
	## then cannot block anything): RESERVE normally, all in when behind late,
	## a bigger cushion when ahead late. Without a view: the original REST_RATIO.
	if view == null:
		return REST_RATIO
	if view.behind_late():
		return REST_RATIO
	if view.leading_late():
		return RESERVE_AHEAD
	return RESERVE


func reaction_frames(defender: GrapplingAttributes) -> int:
	## ReactSway(4) stretched by low skill plus Sway_Waiting (5 - level).
	var sway: float = 4.0 * ((100.0 - defender.fight_iq) / 100.0 + 1.0)
	return roundi(sway) + rng.randi_range(0, 5 - level)


func block_chance(
	defender: GrapplingAttributes,
	attacker: GrapplingAttributes,
	defender_ratio: float,
	reaction: int,
	tag: String = "",
	from_state: String = ""
) -> float:
	## TRB_Ctr: contested roll keeps the full rate, otherwise 80%; fast reactions boost.
	## With a tag, the exchange's own area ratings meet (a wrestler stuffs shots,
	## not necessarily sweeps).
	var defense: float = (
		defender.defense_score(tag, from_state) if tag != "" else defender.transition_defense_score()
	) * 100.0
	var offense: float = (
		attacker.attack_score(tag, from_state) if tag != "" else attacker.transition_attack_score()
	) * 100.0
	var rate: float = (
		defense if _contest(defense * 2.0 - offense, offense * 2.0 - defense) else defense * 0.8
	)
	if reaction <= 10:
		rate *= 1.5 if level >= 3 and reaction <= 4 else 1.2
	# Open Mat balance: a 40-point positional edge doubles the fresh block rate.
	rate = minf(100.0, rate * pow(2.0, (defense - offense) / 40.0))
	# Tired defenders block less, but only once really spent: the linear scale
	# halved the blocks at half a tank (01/12/2026 calibration, BoutSim).
	rate *= lerpf(TIRED_BLOCK_SCALE, 1.0, smoothstep(0.0, TIRED_BLOCK_FULL, clampf(defender_ratio, 0.0, 1.0)))
	return clampf(rate, 0.0, 100.0) / 100.0


func reversal_chance(
	defender: GrapplingAttributes, attacker: GrapplingAttributes, tag: String = "", from_state: String = ""
) -> float:
	## TRR_Ctr: skill bonus d*d/250+10; winning the roll gives 30% (40% at level 4) of sweep.
	## The counter uses the defender's own attack in the reply: a sweep after a
	## stopped pass, a takedown after a stopped shot, a re-pass after a stopped sweep.
	var defense: float = (
		defender.defense_score(tag, from_state) if tag != "" else defender.transition_defense_score()
	) * 100.0
	var offense: float = (
		attacker.attack_score(tag, from_state) if tag != "" else attacker.transition_attack_score()
	) * 100.0
	var sweep: float = (
		defender.attack_score(counter_tag(tag), from_state) * 100.0 if tag != "" else defender.grappling_offense
	)
	var own: float = (defense * 2.0 - offense + defense * defense / 250.0 + 10.0) * sweep / 100.0
	if _contest(own, offense * 2.0 - defense):
		return sweep * (0.4 if level >= 4 else 0.3) / 100.0
	return sweep * 0.1 / 100.0 if level >= 4 else 0.0


static func counter_tag(tag: String) -> String:
	## The reply after blocking `tag`.
	match tag:
		RouteTags.PASS, RouteTags.ADVANCE, RouteTags.BACK_TAKE:
			return RouteTags.SWEEP
		RouteTags.SWEEP, RouteTags.ESCAPE, RouteTags.GUARD_RECOVERY:
			return RouteTags.PASS
	return RouteTags.TAKEDOWN


func should_hold(state: String, view: BoutView) -> bool:
	## Waits instead of acting: banks a scoring position for the 3 s (IBJJF),
	## or, ahead late on top, rides the lead until the referee is about to
	## call stalling.
	if view == null:
		return false
	var on_top: bool = view.own_track == "A" and state.begins_with("GROUND_")
	if view.stabilizing and on_top:
		return true
	# Who never sits on a lead (Tendencies "lead" under 30) keeps working.
	return view.leading_late() and on_top and view.stall_share < 0.5 and plan.lean("lead") > 0.75


func wants_position_hold(state: String, view: BoutView, own_ratio: float, fight_iq: float) -> bool:
	## Hold the position this turn (PositionHold) instead of moving or resting.
	## Never without the stamina to pay for it, nor where no hold clip exists.
	if view == null or own_ratio < HOLD_MIN_RATIO or not PositionHold.applies_to(state):
		return false
	var on_top: bool = view.own_track == "A"
	if PositionHold.hold_clip(state, on_top) == "":
		return false
	if on_top:
		return should_hold(state, view)
	var chance: float = HOLD_CHANCE_BOTTOM * lerpf(0.6, 1.4, clampf(fight_iq / 100.0, 0.0, 1.0)) * plan.lean("hold")
	return rng.randf() < chance


func hold_frames() -> int:
	## How long one hold lasts, in physics frames.
	return roundi(rng.randf_range(HOLD_SECONDS_MIN, HOLD_SECONDS_MAX) * 60.0)


func choose_slot(
	routes: Dictionary,
	state: String,
	own: GrapplingAttributes,
	own_ratio: float,
	target_ratio: float,
	view: BoutView = null
) -> String:
	## Weighted roulette (0x82d938f0) over the slots the red role can play now.
	var slots: Array[String] = []
	var weights: Array[float] = []
	var track: String = view.own_track if view != null else "A"
	for slot: String in known_slots(routes, state, track):
		var weight: float = slot_weight(
			slot, state, own, own_ratio, target_ratio, routes[slot] as Dictionary, view
		)
		if weight > 0.0:
			# A recent block makes an alternative more attractive, but never
			# removes the only available move or changes the player's inputs.
			if view != null and view.stats != null and view.stats.just_denied(view.me, state, track, slot):
				weight *= lerpf(0.9, 0.55, clampf(own.fight_iq / 100.0, 0.0, 1.0))
			slots.append(slot)
			weights.append(weight)
	_scrambling = false
	_regroup = false
	if slots.is_empty():
		return ""
	return slots[rng.rand_weighted(PackedFloat32Array(weights))]


static func dominant_routes(routes: Dictionary, state: String) -> Dictionary:
	## On top of a dominant position keep only submissions and moves to a better
	## top position. Example: side control keeps "sub" and the mount route.
	var rank: int = int(TOP_RANK.get(state, 0))
	if rank < HOLD_RANK:
		return routes
	var kept: Dictionary = {}
	for slot: String in routes:
		var route: Dictionary = routes[slot] as Dictionary
		var advances: bool = (
			int(TOP_RANK.get(str(route.get("next", "")), 0)) > rank
			and str(route.get("then", "A")) != "B"
		)
		if slot in SUB_SLOTS or advances:
			kept[slot] = route
	return kept


func _knows_there(state: String, track: String, clip: String) -> bool:
	## In the De La Riva and the deep half guard; what is a special for the player, only from
	## SPECIALS_LEVEL on.
	return level >= SPECIALS_LEVEL or MoveCatalog._special_of(state, track, clip).is_empty()


func known_slots(routes: Dictionary, state: String, own_track: String = "A") -> Array[String]:
	## Stable per-technique subset sized by LEVEL_REPERTOIRE, plus every move of
	## the archetype's core tags (GamePlan.is_core); all when none is known.
	## In a position the game did not have the moves are few and everyone knows them (_knows_there), and
	## so is standing up into it.
	var known: Array[String] = []
	for slot: String in routes:
		var clip: String = str((routes[slot] as Dictionary).get("clip", ""))
		if BejjMoves.has_place(state) or clip in BejjMoves.RIVAL_CLIPS:
			if _knows_there(state, own_track, clip):
				known.append(slot)
			continue
		var tag: String = RouteTags.tag_of(state, routes[slot] as Dictionary, own_track)
		if plan.is_core(tag) or absi(hash(state + "/" + slot)) % 100 < roundi(LEVEL_REPERTOIRE[level] * 100.0):
			known.append(slot)
	if known.is_empty():
		known.assign(routes.keys())
	return known


func slot_weight(
	slot: String,
	state: String,
	own: GrapplingAttributes,
	own_ratio: float,
	target_ratio: float,
	route: Dictionary = {},
	view: BoutView = null
) -> float:
	## Fallback when selecting without a live chase. In a contest hold_choice takes over.
	## The archetype plan, what already failed in this bout and the score scale it.
	if slot == "escape" and state.begins_with("SUBMIT_"):
		return TRANSITION_WEIGHT if own_ratio < 0.15 else 0.0
	var tag: String = ""
	if not route.is_empty():
		tag = RouteTags.tag_of(state, route, view.own_track if view != null else "A")
	if slot in SUB_SLOTS and (tag == "" or tag.begins_with("sub_") or tag == RouteTags.ENTRY):
		var sub_share: float = SUBMISSION_SHARE if tag != "" else 1.0
		return submission_weight(own, own_ratio, target_ratio) * sub_share * _situation(tag, state, view)
	if tag == "":
		return TRANSITION_WEIGHT * lerpf(0.75, 1.25, own.grappling_offense / 100.0)
	var skill: float = lerpf(0.75, 1.25, clampf(own.attack_score(tag, state), 0.0, 1.0))
	return TRANSITION_WEIGHT * skill * _situation(tag, state, view) * destination_factor(state, route, view)


static func destination_factor(state: String, route: Dictionary, view: BoutView) -> float:
	## A pro never "escapes" into giving the back or the mount (4 points for
	## the opponent): from underneath, routes that end still underneath in the
	## mount or with the back taken weigh BLUNDER_SCALE (01/12/2026 balance:
	## those turns gave away most of the points in BoutSim).
	if state == BejjMoves.DE_LA_RIVA and str(route.get("next", state)) == "NEUTRAL":
		return BACK_OFF_SCALE
	if view == null or view.own_track != "B" or route.is_empty():
		return 1.0
	var next: String = str(route.get("next", state))
	var still_under: bool = str(route.get("then", "A")) == "B"
	var where: String = RouteTags.position(next)
	if still_under and where in ["back", "mount"] and RouteTags.position(state) != where:
		return BLUNDER_SCALE
	return 1.0


func _situation(tag: String, state: String, view: BoutView) -> float:
	## Plan weight x adaptation x score: escapes first from a bad bottom, risk
	## when behind late, safety when ahead late.
	if tag == "":
		return 1.0
	var factor: float = plan.weight(tag)
	if _regroup and tag in RouteTags.SUBMISSIONS:
		factor *= 0.15
	if _scrambling and tag in [RouteTags.GUARD_RECOVERY, RouteTags.SWEEP, RouteTags.ESCAPE, RouteTags.BACK_TAKE, RouteTags.PASS]:
		factor *= 1.8
	if view == null:
		return factor
	if view.stats != null:
		var stopped: int = int(view.stats.stopped[1 - view.me].get(tag, 0))
		var worked: int = int(view.stats.done[view.me].get(tag, 0))
		factor *= maxf(ADAPT_FLOOR, pow(ADAPT_STEP, maxi(0, stopped - worked)))
	var bottom: bool = view.own_track == "B" and state.begins_with("GROUND_")
	if bottom and RouteTags.position(state) in BAD_BOTTOM and tag in [RouteTags.ESCAPE, RouteTags.GUARD_RECOVERY, RouteTags.SWEEP]:
		factor *= 2.5
	if view.behind_late():
		if tag.begins_with("sub_") or tag in [RouteTags.ENTRY, RouteTags.SWEEP, RouteTags.BACK_TAKE]:
			factor *= 2.0 * plan.lean("risk")
	elif view.leading_late():
		if tag in [RouteTags.ENTRY, RouteTags.SUB_LEG, RouteTags.GUARD_PULL]:
			factor *= 0.3 / plan.lean("lead")
	elif view.points_rules and view.score_diff > 0 and tag.begins_with("sub_"):
		factor *= plan.lean("risk")  # ahead on points: the careful stop hunting
	return factor


func submission_weight(own: GrapplingAttributes, own_ratio: float, target_ratio: float) -> float:
	## submit_cons = skill + own stamina - target stamina; tired targets (<30%) draw twice.
	var cons: float = own.submission_offense + (own_ratio - target_ratio) * 50.0
	var weight: float = maxf(10.0, cons) * (0.5 + 0.125 * level)
	return weight * (2.0 if target_ratio < 0.30 else 1.0)


func standing_plan() -> Vector3:
	## C1_BJJ: range Random(20)+100 cm, Act 210/211 for 30..120 frames.
	## Returns (range_m, lateral sign: 0 press / ±1 circle, frames).
	var frames: int = [30, 60, 90, 120][rng.randi_range(0, 3)]
	var lateral: float = (
		0.0 if rng.randi_range(0, 1) == 0 else (1.0 if rng.randi_range(0, 1) == 0 else -1.0)
	)
	return Vector3((rng.randi_range(0, 19) + 100) / 100.0, lateral, frames)


func _contest(own: float, other: float) -> bool:
	## GameSys.Random(own) >= GameSys.Random(other); non-positive ranges roll 0.
	return _roll(own) >= _roll(other)


func _roll(limit: float) -> float:
	return rng.randf() * limit if limit > 0.0 else 0.0
