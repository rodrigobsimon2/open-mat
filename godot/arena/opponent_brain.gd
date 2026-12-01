class_name OpponentBrain
extends RefCounted
## Red fighter decisions modelled on the original CPU (docs/ia_oponente.md).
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
const SUB_SLOTS: Array[String] = ["sub", "sub_alt", "sub_third", "sub_fourth"]
## Top positions ranked by the IBJJF points of the rules module (mount and back
## 4, pass to side control/north-south/turtle top 3 + control, guard 0).
## Adaptation (operator 30/11/2026: "não estabiliza numa posição boa, não para
## de se mexer e gasta toda energia"): the original GrdAction tree's conditions
## are not decoded, so on top of a rank >= HOLD_RANK position the CPU only
## submits or advances; otherwise it holds and recovers.
const TOP_RANK: Dictionary = {
	"GROUND_OPENGUARD": 1,
	"GROUND_OPENGUARDCLINCH": 1,
	"GROUND_HALFGUARD": 2,
	"GROUND_SPRAWLNORMAL": 2,
	"GROUND_BACKSIDECTRL": 3,
	"GROUND_SIDECTRL": 3,
	"GROUND_NORTHSOUTHNORMAL": 3,
	"GROUND_MOUNT": 4,
	"GROUND_BACKMOUNTNORMAL": 4,
}
const HOLD_RANK: int = 3
## Fatigue (prototype, operator 27/11/2026: "even without energy he does
## everything"): a tired CPU rests instead of attacking, thinks slower and
## defends less. Stamina ratio where it stops acting / acts at full rate.
const REST_RATIO: float = 0.08
const FRESH_RATIO: float = 0.5
## Think time multiplier when empty (1.0 when fresh).
const TIRED_THINK_SCALE: float = 3.0
## Block chance multiplier at zero stamina (1.0 when fresh).
const TIRED_BLOCK_SCALE: float = 0.05

var level: int = 2
var rng: RandomNumberGenerator


func _init(com_level: int = 2, random: RandomNumberGenerator = null) -> void:
	level = clampi(com_level, 0, 4)
	rng = random if random != null else RandomNumberGenerator.new()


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
	return roundi(frames * lerpf(TIRED_THINK_SCALE, 1.0, fatigue))


static func act_chance(own_ratio: float) -> float:
	## Chance to act on a think tick: ~0 when spent (it rests to recover),
	## 1 from FRESH_RATIO up.
	return smoothstep(REST_RATIO, FRESH_RATIO, clampf(own_ratio, 0.0, 1.0))


func reaction_frames(defender: GrapplingAttributes) -> int:
	## ReactSway(4) stretched by low skill plus Sway_Waiting (5 - level).
	var sway: float = 4.0 * ((100.0 - defender.fight_iq) / 100.0 + 1.0)
	return roundi(sway) + rng.randi_range(0, 5 - level)


func block_chance(
	defender: GrapplingAttributes,
	attacker: GrapplingAttributes,
	defender_ratio: float,
	reaction: int
) -> float:
	## TRB_Ctr: contested roll keeps the full rate, otherwise 80%; fast reactions boost.
	var defense: float = defender.transition_defense_score() * 100.0
	var offense: float = attacker.transition_attack_score() * 100.0
	var rate: float = (
		defense if _contest(defense * 2.0 - offense, offense * 2.0 - defense) else defense * 0.8
	)
	if reaction <= 10:
		rate *= 1.5 if level >= 3 and reaction <= 4 else 1.2
	# Open Mat balance: a 40-point positional edge doubles the fresh block rate.
	rate = minf(100.0, rate * pow(2.0, (defense - offense) / 40.0))
	rate *= lerpf(TIRED_BLOCK_SCALE, 1.0, clampf(defender_ratio, 0.0, 1.0))
	return clampf(rate, 0.0, 100.0) / 100.0


func reversal_chance(defender: GrapplingAttributes, attacker: GrapplingAttributes) -> float:
	## TRR_Ctr: skill bonus d*d/250+10; winning the roll gives 30% (40% at level 4) of sweep.
	var defense: float = defender.transition_defense_score() * 100.0
	var offense: float = attacker.transition_attack_score() * 100.0
	var sweep: float = defender.grappling_offense
	var own: float = (defense * 2.0 - offense + defense * defense / 250.0 + 10.0) * sweep / 100.0
	if _contest(own, offense * 2.0 - defense):
		return sweep * (0.4 if level >= 4 else 0.3) / 100.0
	return sweep * 0.1 / 100.0 if level >= 4 else 0.0


func choose_slot(
	routes: Dictionary,
	state: String,
	own: GrapplingAttributes,
	own_ratio: float,
	target_ratio: float
) -> String:
	## Weighted roulette (0x82d938f0) over the slots the red role can play now.
	var slots: Array[String] = []
	var weights: Array[float] = []
	for slot: String in known_slots(routes, state):
		var weight: float = slot_weight(slot, state, own, own_ratio, target_ratio)
		if weight > 0.0:
			slots.append(slot)
			weights.append(weight)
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


func known_slots(routes: Dictionary, state: String) -> Array[String]:
	## Stable per-technique subset sized by LEVEL_REPERTOIRE; all when none is known.
	var known: Array[String] = []
	for slot: String in routes:
		if absi(hash(state + "/" + slot)) % 100 < roundi(LEVEL_REPERTOIRE[level] * 100.0):
			known.append(slot)
	if known.is_empty():
		known.assign(routes.keys())
	return known


func slot_weight(
	slot: String, state: String, own: GrapplingAttributes, own_ratio: float, target_ratio: float
) -> float:
	## Submissions follow StandardSubmittion's submit_cons; releases only when spent.
	if slot == "escape" and state.begins_with("SUBMIT_"):
		return TRANSITION_WEIGHT if own_ratio < 0.15 else 0.0
	if slot in SUB_SLOTS:
		return submission_weight(own, own_ratio, target_ratio)
	return TRANSITION_WEIGHT * lerpf(0.75, 1.25, own.grappling_offense / 100.0)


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
