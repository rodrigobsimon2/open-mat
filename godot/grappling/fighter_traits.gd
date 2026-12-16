class_name FighterTraits
extends RefCounted
## Career traits (operator 01/12/2026, AGENTS.md): 27 traits in 5 groups,
## each tied to the existing actions (RouteTags). Level I is bought with skill
## points; levels II and III only rise by doing the trait's action in official
## career bouts (BoutStats counters), and each level needs the trait's rating
## (65 / 72 / 80). At most 5 equipped. Traits never change ratings: they add
## rating points inside one exchange, discount stamina or bend a rule.
## Level I gives 40% of the gold effect, II 70%, III 100%; the old 25% stamina
## discount of SCRAMBLER / FRAMER / FINISHER is the gold value.
## Example: FighterTraits.attack_bonus(attrs, "sweep", "GROUND_OPENGUARDCLINCH")

const LEVEL_SHARE: Array[float] = [0.0, 0.4, 0.7, 1.0]
const MAX_LEVEL: int = 3
## Rating needed to hold each level (index = level).
const REQUIREMENT: Array[int] = [0, 65, 72, 80]
const MAX_SLOTS: int = 5
const START_SLOTS: int = 2
## SP price of the next trait: BASE + STEP per trait already owned; a trait
## natural to the archetype costs NATURAL_SCALE of it.
const BASE_PRICE: int = 15
const PRICE_STEP: int = 5
const NATURAL_SCALE: float = 2.0 / 3.0
## Gold values.
const STAMINA_SAVING: float = 0.25
const RATING_BONUS: float = 10.0
const STABILIZE_CUT_SECONDS: float = 1.0
const STALL_EXTRA_SHARE: float = 0.25
const CHAIN_CARRY: float = 0.30
const CLUTCH_SECONDS: float = 60.0

const GROUPS: PackedStringArray = ["standing", "top", "guard", "submission", "physical"]
const GROUP_TITLES: Dictionary = {
	"standing": "STANDING",
	"top": "PASSING & TOP",
	"guard": "GUARD & DEFENSE",
	"submission": "SUBMISSIONS",
	"physical": "PHYSICAL & MENTAL",
}
## Requirement rating names on screen ("fight_iq" = mean of the ten skills).
const RATING_TITLES: Dictionary = {
	"clinch_offense": "CLINCH OFF", "clinch_defense": "CLINCH DEF",
	"takedown_offense": "TAKEDOWN OFF", "takedown_defense": "TAKEDOWN DEF",
	"top_offense": "TOP OFF", "top_defense": "TOP DEF",
	"bottom_offense": "BOTTOM OFF", "bottom_defense": "BOTTOM DEF",
	"submission_offense": "SUB OFF", "submission_defense": "SUB DEF",
	"cardio": "CARDIO", "fight_iq": "FIGHT IQ", "": "NONE",
}

## id, name, group, rating (requirement), counter (BoutStats key), levels
## (counter totals for II and III), gold (effect at III, "%s" = value), act
## (what raises it), natural (archetypes that buy it cheaper).
const CATALOG: Array[Dictionary] = [
	{"id": "pummeler", "name": "PUMMELER", "group": "standing", "rating": "clinch_offense", "counter": "grip_won", "levels": [25, 80],
		"gold": "+%s in clinch grip exchanges, attacking and defending", "act": "grip exchanges won", "natural": ["clinch", "judoka"]},
	{"id": "shot_specialist", "name": "SHOT SPECIALIST", "group": "standing", "rating": "takedown_offense", "counter": "takedown_far", "levels": [6, 18],
		"gold": "+%s on takedowns shot from distance", "act": "takedowns from distance", "natural": ["wrestler"]},
	{"id": "clinch_thrower", "name": "CLINCH THROWER", "group": "standing", "rating": "clinch_offense", "counter": "takedown_clinch", "levels": [8, 25],
		"gold": "+%s on takedowns from the clinch and the body lock", "act": "takedowns from the clinch", "natural": ["clinch", "judoka"]},
	{"id": "sprawl_wall", "name": "SPRAWL WALL", "group": "standing", "rating": "takedown_defense", "counter": "takedown_stuffed", "levels": [6, 18],
		"gold": "+%s defending takedowns and a cheaper sprawl", "act": "takedowns stuffed", "natural": ["wrestler", "clinch"]},
	{"id": "guard_puller", "name": "GUARD PULLER", "group": "standing", "rating": "bottom_offense", "counter": "guard_pull", "levels": [8, 25],
		"gold": "+%s pulling guard, which also costs less stamina", "act": "guards pulled", "natural": ["guard_player", "leg_locker"]},
	{"id": "pressure_passer", "name": "PRESSURE PASSER", "group": "top", "rating": "top_offense", "counter": "pass_pressure", "levels": [12, 40],
		"gold": "+%s passing closed and half guard", "act": "passes from closed / half guard", "natural": ["pressure_passer"]},
	{"id": "speed_passer", "name": "SPEED PASSER", "group": "top", "rating": "top_offense", "counter": "pass_speed", "levels": [12, 40],
		"gold": "+%s passing open guard (knee slice, toreando)", "act": "passes from open guard", "natural": []},
	{"id": "heavy_top", "name": "HEAVY TOP", "group": "top", "rating": "top_defense", "counter": "escape_blocked", "levels": [10, 30],
		"gold": "+%s holding top; escapes and sweeps under you cost more", "act": "escapes and sweeps blocked on top", "natural": ["wrestler", "clinch", "pressure_passer"]},
	{"id": "back_taker", "name": "BACK TAKER", "group": "top", "rating": "top_offense", "counter": "back_take", "levels": [5, 15],
		"gold": "+%s taking the back", "act": "back takes", "natural": ["wrestler"]},
	{"id": "quick_stabilizer", "name": "QUICK STABILIZER", "group": "top", "rating": "top_offense", "counter": "positions_scored", "levels": [12, 40],
		"gold": "positions score after %s instead of 3 s", "act": "positions scored", "natural": ["judoka", "pressure_passer"]},
	{"id": "sweeper", "name": "SWEEPER", "group": "guard", "rating": "bottom_offense", "counter": "sweep", "levels": [8, 25],
		"gold": "+%s sweeping", "act": "sweeps", "natural": ["guard_player"]},
	{"id": "guard_retention", "name": "GUARD RETENTION", "group": "guard", "rating": "bottom_defense", "counter": "guard_retained", "levels": [12, 40],
		"gold": "+%s recovering guard and defending passes", "act": "guards recovered and passes stopped", "natural": ["guard_player"]},
	{"id": "framer", "name": "FRAMER", "group": "guard", "rating": "bottom_defense", "counter": "blocks", "levels": [20, 60],
		"gold": "%s less stamina blocking transitions", "act": "transitions blocked", "natural": []},
	{"id": "escape_artist", "name": "ESCAPE ARTIST", "group": "guard", "rating": "bottom_defense", "counter": "escape", "levels": [8, 25],
		"gold": "+%s escaping mount, back and side control", "act": "escapes", "natural": []},
	{"id": "iron_defense", "name": "IRON DEFENSE", "group": "guard", "rating": "submission_defense", "counter": "sub_escaped", "levels": [5, 15],
		"gold": "+%s defending the submission chase", "act": "submissions escaped", "natural": []},
	{"id": "finisher", "name": "FINISHER", "group": "submission", "rating": "submission_offense", "counter": "hold_seconds", "levels": [90, 300],
		"gold": "%s less stamina holding a submission", "act": "seconds holding submissions", "natural": []},
	{"id": "choke_artist", "name": "CHOKE ARTIST", "group": "submission", "rating": "submission_offense", "counter": "choke_scored", "levels": [6, 18],
		"gold": "+%s in the chase of chokes", "act": "real choke attacks (finish = 3)", "natural": ["guard_player"]},
	{"id": "arm_hunter", "name": "ARM HUNTER", "group": "submission", "rating": "submission_offense", "counter": "arm_scored", "levels": [6, 18],
		"gold": "+%s in the chase of arm locks", "act": "real arm lock attacks (finish = 3)", "natural": ["judoka", "pressure_passer"]},
	{"id": "leg_locker", "name": "LEG LOCKER", "group": "submission", "rating": "submission_offense", "counter": "leg_scored", "levels": [6, 18],
		"gold": "+%s in the chase of leg locks", "act": "real leg lock attacks (finish = 3)", "natural": ["leg_locker"]},
	{"id": "chain_attacker", "name": "CHAIN ATTACKER", "group": "submission", "rating": "submission_offense", "counter": "sub_chain", "levels": [5, 15],
		"gold": "switching submissions keeps %s of the meter and costs less", "act": "submission switches", "natural": ["guard_player", "leg_locker"]},
	{"id": "rolling_entry", "name": "ROLLING ENTRY", "group": "submission", "rating": "submission_offense", "counter": "entry", "levels": [4, 12],
		"gold": "+%s on flying and rolling submission entries", "act": "direct entries", "natural": ["leg_locker"]},
	{"id": "scrambler", "name": "SCRAMBLER", "group": "physical", "rating": "cardio", "counter": "transitions_done", "levels": [60, 200],
		"gold": "%s less stamina on transitions you start", "act": "transitions completed", "natural": ["wrestler"]},
	{"id": "second_wind", "name": "SECOND WIND", "group": "physical", "rating": "cardio", "counter": "full_time_bouts", "levels": [5, 15],
		"gold": "%s faster stamina recovery", "act": "bouts that go the distance", "natural": []},
	{"id": "clutch", "name": "CLUTCH", "group": "physical", "rating": "fight_iq", "counter": "comeback_wins", "levels": [2, 6],
		"gold": "+%s in every exchange when behind in the last minute", "act": "comeback wins", "natural": []},
	{"id": "point_fighter", "name": "POINT FIGHTER", "group": "physical", "rating": "fight_iq", "counter": "points_wins", "levels": [5, 15],
		"gold": "the referee takes %s longer to call you for stalling", "act": "wins on points or advantages", "natural": []},
	{"id": "tournament_grinder", "name": "TOURNAMENT GRINDER", "group": "physical", "rating": "cardio", "counter": "same_day_bouts", "levels": [5, 15],
		"gold": "%s less monthly fatigue per bout", "act": "second or later bouts of the day", "natural": []},
	{"id": "crowd_favorite", "name": "CROWD FAVORITE", "group": "physical", "rating": "", "counter": "sub_wins", "levels": [3, 10],
		"gold": "%s more followers per win", "act": "submission wins", "natural": []},
]

static var _by_id: Dictionary = {}


static func definition(id: String) -> Dictionary:
	if _by_id.is_empty():
		for entry: Dictionary in CATALOG:
			_by_id[entry["id"]] = entry
	return _by_id.get(id, {})


static func ids() -> PackedStringArray:
	var out: PackedStringArray = []
	for entry: Dictionary in CATALOG:
		out.append(entry["id"])
	return out


static func in_group(group: String) -> PackedStringArray:
	var out: PackedStringArray = []
	for entry: Dictionary in CATALOG:
		if entry["group"] == group:
			out.append(entry["id"])
	return out


static func display_name(id: String) -> String:
	return str(definition(id).get("name", id.to_upper()))


static func icon(id: String) -> String:
	## Icon file stem: assets/career/icons/trait_<id>.svg (tools/build_career_icons.py).
	return "trait_" + id


static func natural_to(id: String, archetype_id: String) -> bool:
	return archetype_id in (definition(id).get("natural", []) as Array)


static func naturals(archetype_id: String) -> PackedStringArray:
	var out: PackedStringArray = []
	for entry: Dictionary in CATALOG:
		if archetype_id in (entry["natural"] as Array):
			out.append(entry["id"])
	return out


static func share(level: int) -> float:
	return LEVEL_SHARE[clampi(level, 0, MAX_LEVEL)]


static func level(attributes: GrapplingAttributes, id: String) -> int:
	if attributes == null:
		return 0
	return int(attributes.traits.get(id, 0))


static func strength(attributes: GrapplingAttributes, id: String) -> float:
	## 0, .4, .7 or 1 of the gold effect.
	return share(level(attributes, id))


static func gold_value(id: String) -> String:
	match id:
		"quick_stabilizer":
			return "2 s"
		"point_fighter":
			return "%d%%" % roundi(STALL_EXTRA_SHARE * 100.0)
		"chain_attacker":
			return "%d%%" % roundi(CHAIN_CARRY * 100.0)
		"framer", "finisher", "scrambler", "second_wind", "tournament_grinder", "crowd_favorite":
			return "%d%%" % roundi(STAMINA_SAVING * 100.0)
	return "%d" % roundi(RATING_BONUS)


static func value_text(id: String, at_level: int) -> String:
	## The effect at one level. Example: value_text("sweeper", 1) -> "+4"
	var part: float = share(at_level)
	match id:
		"quick_stabilizer":
			return "%.1f s" % (IbjjfScoring.STABILIZE_SECONDS - STABILIZE_CUT_SECONDS * part)
		"point_fighter":
			return "%d%%" % roundi(STALL_EXTRA_SHARE * part * 100.0)
		"chain_attacker":
			return "%d%%" % roundi(CHAIN_CARRY * part * 100.0)
		"framer", "finisher", "scrambler", "second_wind", "tournament_grinder", "crowd_favorite":
			return "%d%%" % roundi(STAMINA_SAVING * part * 100.0)
	return "+%d" % roundi(RATING_BONUS * part)


static func effect_text(id: String, at_level: int) -> String:
	## Example: effect_text("sweeper", 3) -> "+10 sweeping"
	var gold: String = str(definition(id).get("gold", ""))
	var value: String = value_text(id, maxi(at_level, 1))
	return LocalText.message(gold) % value.trim_prefix("+")


# --- Exchange effects --------------------------------------------------------


static func attack_bonus(attributes: GrapplingAttributes, tag: String, from_state: String) -> float:
	## Rating points the actor's traits add to one tagged exchange.
	if attributes == null or (attributes.traits.is_empty() and not attributes.clutch_active):
		return 0.0
	var bonus: float = 0.0
	match tag:
		RouteTags.GRIP:
			bonus += strength(attributes, "pummeler")
		RouteTags.TAKEDOWN:
			if from_state == "NEUTRAL":
				bonus += strength(attributes, "shot_specialist")
			else:
				bonus += strength(attributes, "clinch_thrower")
		RouteTags.GUARD_PULL:
			bonus += strength(attributes, "guard_puller")
		RouteTags.PASS:
			var style: String = RouteTags.pass_style(from_state)
			bonus += strength(attributes, "speed_passer" if style == "speed" else "pressure_passer")
		RouteTags.BACK_TAKE:
			bonus += strength(attributes, "back_taker")
		RouteTags.SWEEP:
			bonus += strength(attributes, "sweeper")
		RouteTags.GUARD_RECOVERY:
			bonus += strength(attributes, "guard_retention")
		RouteTags.ESCAPE:
			bonus += strength(attributes, "escape_artist")
		RouteTags.SUB_CHOKE:
			bonus += strength(attributes, "choke_artist")
		RouteTags.SUB_ARM:
			bonus += strength(attributes, "arm_hunter")
		RouteTags.SUB_LEG:
			bonus += strength(attributes, "leg_locker")
		RouteTags.ENTRY:
			bonus += strength(attributes, "rolling_entry")
	if attributes.clutch_active:
		bonus += strength(attributes, "clutch")
	return bonus * RATING_BONUS


static func defense_bonus(attributes: GrapplingAttributes, tag: String, _from_state: String) -> float:
	## Rating points the defender's traits add against one tagged exchange.
	if attributes == null or (attributes.traits.is_empty() and not attributes.clutch_active):
		return 0.0
	var bonus: float = 0.0
	match tag:
		RouteTags.GRIP:
			bonus += strength(attributes, "pummeler")
		RouteTags.TAKEDOWN, RouteTags.ENTRY:
			bonus += strength(attributes, "sprawl_wall")
		RouteTags.PASS:
			bonus += strength(attributes, "guard_retention")
		RouteTags.SWEEP, RouteTags.ESCAPE, RouteTags.GUARD_RECOVERY:
			bonus += strength(attributes, "heavy_top")
		RouteTags.SUB_ARM, RouteTags.SUB_CHOKE, RouteTags.SUB_LEG:
			bonus += strength(attributes, "iron_defense")
	if attributes.clutch_active:
		bonus += strength(attributes, "clutch")
	return bonus * RATING_BONUS


static func start_cost_factor(
	attributes: GrapplingAttributes, tag: String, opponent: GrapplingAttributes = null
) -> float:
	## Stamina multiplier of a transition the actor starts.
	var factor: float = 1.0 - STAMINA_SAVING * strength(attributes, "scrambler")
	match tag:
		RouteTags.GUARD_PULL:
			factor *= 1.0 - STAMINA_SAVING * strength(attributes, "guard_puller")
		RouteTags.SUB_CHAIN:
			factor *= 1.0 - STAMINA_SAVING * strength(attributes, "chain_attacker")
		RouteTags.ENTRY:
			factor *= 1.0 - STAMINA_SAVING * strength(attributes, "rolling_entry")
		RouteTags.SWEEP, RouteTags.ESCAPE, RouteTags.GUARD_RECOVERY:
			factor *= 1.0 + STAMINA_SAVING * strength(opponent, "heavy_top")
	return factor


static func block_cost_factor(attributes: GrapplingAttributes, tag: String) -> float:
	## Stamina multiplier of blocking a transition (FRAMER; SPRAWL WALL on takedowns).
	var factor: float = 1.0 - STAMINA_SAVING * strength(attributes, "framer")
	if tag == RouteTags.TAKEDOWN:
		factor *= 1.0 - STAMINA_SAVING * strength(attributes, "sprawl_wall")
	return factor


static func hold_drain_factor(attributes: GrapplingAttributes) -> float:
	return 1.0 - STAMINA_SAVING * strength(attributes, "finisher")


static func recovery_factor(attributes: GrapplingAttributes) -> float:
	return 1.0 + STAMINA_SAVING * strength(attributes, "second_wind")


static func chain_carry(attributes: GrapplingAttributes) -> float:
	## Share of the submission meter kept when switching holds.
	return CHAIN_CARRY * strength(attributes, "chain_attacker")


static func stabilize_seconds(attributes: GrapplingAttributes) -> float:
	return IbjjfScoring.STABILIZE_SECONDS - STABILIZE_CUT_SECONDS * strength(attributes, "quick_stabilizer")


static func stall_scale(attributes: GrapplingAttributes) -> float:
	## Multiplier of the stalling warning / penalty clock for this fighter.
	return 1.0 + STALL_EXTRA_SHARE * strength(attributes, "point_fighter")


static func bout_fatigue(base: int, trait_level: int) -> int:
	## Monthly fatigue of one bout with TOURNAMENT GRINDER. Example: (10, 3) -> 7
	return int(base * (1.0 - STAMINA_SAVING * share(trait_level)))


static func followers_factor(trait_level: int) -> float:
	return 1.0 + STAMINA_SAVING * share(trait_level)


# --- Progression ------------------------------------------------------------


static func level_for(id: String, progress: int, rating_value: int) -> int:
	## Level reached by `progress` actions, held back by the rating requirement.
	var entry: Dictionary = definition(id)
	if entry.is_empty():
		return 0
	var steps: Array = entry["levels"]
	var earned: int = 1
	if progress >= int(steps[1]):
		earned = 3
	elif progress >= int(steps[0]):
		earned = 2
	var allowed: int = 0
	for candidate: int in range(1, MAX_LEVEL + 1):
		if str(entry["rating"]).is_empty() or rating_value >= REQUIREMENT[candidate]:
			allowed = candidate
	return mini(earned, maxi(allowed, 1))


static func next_goal(id: String, current_level: int) -> int:
	## Counter total for the next level (0 at gold).
	if current_level >= MAX_LEVEL:
		return 0
	var steps: Array = definition(id).get("levels", [0, 0])
	return int(steps[clampi(current_level - 1, 0, 1)])
