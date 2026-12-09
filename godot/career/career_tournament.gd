class_name CareerTournament
extends RefCounted
## Fight-day bracket of one event (spec "composicao de telas" §4): 8 or 16 men
## in the weight division (1 for an invite-only card), the player seeded
## first; the other bouts are simulated (BoutSim: both rivals' archetypes,
## ratings and traits, AI vs AI, 01/12/2026; before, a seeded roll on the
## overall). IBJJF
## gives two bronzes, so losing a semifinal is 3rd place; losing earlier
## places nobody. Multi-fight days wear the stamina ceiling down (-5% per
## won fight, proto). Opponents are fictional generic fighters (no real
## athletes; models come from CAF parts). Seeds derive from the event id, so
## a reloaded save rebuilds the same bracket.
## Example: var cup := CareerTournament.create(event, 64, "BTT"); cup.next_opponent().name

const FIRST_NAMES: PackedStringArray = [
	"Marcos", "Ryan", "Kenji", "Dmitri", "Luca", "Theo", "Diego", "Jonas", "Malik", "Hugo",
	"Andre", "Caio", "Felipe", "Owen", "Nikolai", "Tariq", "Mateus", "Bruno", "Elias", "Sami",
]
const LAST_NAMES: PackedStringArray = [
	"Tavares", "Cole", "Sato", "Kowalski", "Costa", "Miller", "Ramos", "Lindqvist", "Okafor",
	"Duarte", "Brennan", "Moraes", "Petrov", "Haddad", "Ferreira", "Novak", "Rocha", "Ishii",
	"Vidal", "Marsh",
]
const COUNTRIES: PackedStringArray = ["br", "us", "ca", "gb", "jp"]
## Rival styles are the CAF archetypes (CafArchetype ids), drawn with a
## plausible no-gi mix: IBJJF brackets lean on guard players and passers, the
## UFC BJJ cards on leg lockers and wrestlers (Open Mat design weights).
const ARCHETYPE_MIX: Dictionary = {
	"IBJJF": {"guard_player": 25, "pressure_passer": 22, "leg_locker": 18, "wrestler": 15, "judoka": 10, "clinch": 10},
	"UFC BJJ": {"leg_locker": 22, "wrestler": 22, "guard_player": 18, "pressure_passer": 18, "judoka": 10, "clinch": 10},
}
const GYM_NAMES: PackedStringArray = [
	"BTT", "Atos HQ", "Checkmat", "10th Planet", "AOJ", "B-Team", "Unity", "Fight Sports",
	"Six Blades", "Gracie Barra", "Alliance", "New Wave",
]
const GYM_IDS: Dictionary = {
	"BTT": "btt", "Atos HQ": "atos_hq", "Checkmat": "checkmat",
	"10th Planet": "10th_planet", "AOJ": "aoj", "B-Team": "b_team",
	"Unity": "unity", "Fight Sports": "fight_sports", "Six Blades": "six_blades",
	"Gracie Barra": "gracie_barra", "Alliance": "cobrinha_alliance", "New Wave": "new_wave",
}
const WEAR_PER_WIN: float = 0.05


class Entrant:
	var name: String = ""
	var gym: String = ""
	var overall: int = 60
	var country: String = "us"
	var archetype: String = "wrestler"
	var is_player: bool = false
	## Rival traits: id -> level (natural to the archetype, more and higher at
	## bigger events; AGENTS.md).
	var traits: Dictionary = {}
	## How the rival arrives (operator 07/12/2026: rivals are tired too): his
	## own camp fatigue and trip, read with the player's rule
	## (CareerWeek.ceiling_for), then -5% per bout won on the day.
	var camp_fatigue: int = 0
	var travel: String = "local"
	var stamina_ceiling: float = 1.0

	func ratings() -> Dictionary:
		## The archetype's shape moved to this overall (13 CAF ratings).
		var out: Dictionary = CafArchetype.named(archetype).base_ratings(50.0)
		var shift: int = overall - roundi(CafArchetype.STARTING_OVERALL)
		for key: String in out:
			out[key] = clampi(int(out[key]) + shift, 1, CafArchetype.RATING_MAX)
		return out

	func attributes() -> GrapplingAttributes:
		var attrs: GrapplingAttributes = CafArchetype.attributes_from(ratings())
		attrs.traits = traits.duplicate()
		return attrs

	func style_name() -> String:
		return CafArchetype.named(archetype).display_name()


var event_id: String = ""
var entrants: Array[Entrant] = []
## Entrant indices alive at the start of each round; rounds[0] = full field.
var rounds: Array[PackedInt32Array] = []
var contested_bronze: bool = false
var bronze_rival: int = -1
var bronze_result: int = -1  # 0 = outside podium, 3 = bronze
var player_alive: bool = true
var stamina_ceiling: float = 1.0
var travel: String = "local"
var last_method: String = ""
## Ruleset the other bouts are simulated under, and how each ended
## (entrant index of the winner -> method), for the bracket.
var ruleset: String = "ibjjf_open"
var npc_methods: Dictionary = {}
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()


static func create(event: CareerCalendar.CareerEvent, player_overall: int, player_gym: String, player_name: String = "YOU") -> CareerTournament:
	var cup: CareerTournament = CareerTournament.new()
	cup.event_id = event.id
	cup.ruleset = event.ruleset
	cup.contested_bronze = event.ruleset == BoutRules.ADCC_WORLDS
	cup._rng.seed = hash(event.id)
	var field: int = maxi(2, event.bracket_size if event.bracket_size > 1 else 2)
	var player: Entrant = Entrant.new()
	player.name = player_name
	player.gym = player_gym
	player.overall = player_overall
	player.is_player = true
	cup.entrants.append(player)
	var level: int = 58 + event.stars * 2 + (6 if event.invite_only else 0)
	var tier: int = 2 if event.invite_only else (1 if event.stars >= 4 else 0)
	for index: int in range(field - 1):
		cup.entrants.append(cup._make_rival(level, event.org, tier))
	for index: int in range(1, cup.entrants.size()):
		arrive_worn(cup.entrants[index], hash("%s/arrival/%d" % [event.id, index]))
	cup.rounds.append(PackedInt32Array(range(field)))
	return cup


const RIVAL_FATIGUE_MIN: int = 10
const RIVAL_FATIGUE_MAX: int = 90
const RIVAL_BUDGET_CHANCE: float = 0.25


static func arrive_worn(rival: Entrant, seed_value: int) -> void:
	## Camp fatigue and travel of a rival, from his own seed (so the field's
	## names and ratings drawn before stay the same). Most arrive fresh enough;
	## about a third carry a heavy camp, some came by bus.
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = seed_value
	rival.camp_fatigue = rng.randi_range(RIVAL_FATIGUE_MIN, RIVAL_FATIGUE_MAX)
	rival.travel = "budget" if rng.randf() < RIVAL_BUDGET_CHANCE else "local"
	rival.stamina_ceiling = CareerWeek.ceiling_for(rival.camp_fatigue, rival.travel, false)


static func wear(entrant: Entrant) -> void:
	## A won bout costs the winner 5% of the ceiling for the rest of the day.
	entrant.stamina_ceiling = maxf(0.4, entrant.stamina_ceiling - WEAR_PER_WIN)


func _make_rival(level: int, org: String = "IBJJF", tier: int = 0) -> Entrant:
	var rival: Entrant = Entrant.new()
	rival.name = "%s %s" % [FIRST_NAMES[_rng.randi() % FIRST_NAMES.size()], LAST_NAMES[_rng.randi() % LAST_NAMES.size()]]
	rival.gym = GYM_NAMES[_rng.randi() % GYM_NAMES.size()]
	rival.overall = clampi(level + _rng.randi_range(-4, 6), 50, 92)
	rival.country = COUNTRIES[_rng.randi() % COUNTRIES.size()]
	rival.archetype = draw_archetype(org, _rng)
	rival.traits = rival_traits(rival, tier, _rng)
	return rival


static func draw_archetype(org: String, rng: RandomNumberGenerator) -> String:
	var mix: Dictionary = ARCHETYPE_MIX.get(org, ARCHETYPE_MIX["IBJJF"])
	var ids: Array = mix.keys()
	var weights: PackedFloat32Array = PackedFloat32Array()
	for id: String in ids:
		weights.append(float(mix[id]))
	return str(ids[rng.rand_weighted(weights)])


static func rival_traits(rival: Entrant, tier: int, rng: RandomNumberGenerator) -> Dictionary:
	## Opens: 0-1 bronze; Grand Slams: 1-2 up to silver; invitation cards:
	## 2-3 up to gold. Natural traits first, held back by the rival's ratings
	## like the player's (FighterTraits.REQUIREMENT).
	var count: int = [rng.randi_range(0, 1), rng.randi_range(1, 2), rng.randi_range(2, 3)][clampi(tier, 0, 2)]
	var top_level: int = clampi(tier + 1, 1, FighterTraits.MAX_LEVEL)
	var pool: Array = Array(FighterTraits.naturals(rival.archetype))
	pool.sort_custom(func(a: String, b: String) -> bool: return hash(a + rival.name) < hash(b + rival.name))
	var ratings: Dictionary = rival.ratings()
	var out: Dictionary = {}
	for id: String in pool:
		if out.size() >= count:
			break
		var key: String = str(FighterTraits.definition(id)["rating"])
		var value: int = 100 if key.is_empty() else int(ratings.get(key, _skill_mean(ratings)))
		var wanted: int = rng.randi_range(1, top_level)
		var allowed: int = 0
		for candidate: int in range(1, wanted + 1):
			if value >= FighterTraits.REQUIREMENT[candidate]:
				allowed = candidate
		if allowed > 0:
			out[id] = allowed
	return out


static func _skill_mean(ratings: Dictionary) -> int:
	var total: float = 0.0
	for area: String in CafArchetype.SKILL_AREAS:
		total += float(ratings[area + "_offense"]) + float(ratings[area + "_defense"])
	return roundi(total / (CafArchetype.SKILL_AREAS.size() * 2))


func current_round() -> PackedInt32Array:
	return rounds[rounds.size() - 1]


func finished() -> bool:
	if bronze_rival >= 0:
		return false
	return not player_alive or current_round().size() <= 1


func next_opponent() -> Entrant:
	## Player is always the first slot of the current round (seed 1 path).
	if bronze_rival >= 0:
		return entrants[bronze_rival]
	var alive: PackedInt32Array = current_round()
	if finished() or alive.size() < 2:
		return null
	return entrants[alive[1]]


func round_title() -> String:
	if bronze_rival >= 0:
		return "THIRD PLACE"
	match current_round().size():
		2:
			return "FINAL" if entrants.size() > 2 else "MAIN CARD BOUT"
		4:
			return "SEMIFINAL"
		8:
			return "QUARTERFINAL"
	return "ROUND OF %d" % current_round().size()


func record_player(won: bool, method: String) -> void:
	## Result of the player's bout; the rest of the round is simulated.
	if finished():
		return
	last_method = method
	if bronze_rival >= 0:
		bronze_rival = -1
		bronze_result = 3 if won else 0
		var finalists: PackedInt32Array = current_round()
		rounds.append(PackedInt32Array([_simulate(finalists[0], finalists[1])]))
		return
	var alive: PackedInt32Array = current_round()
	var next: PackedInt32Array = PackedInt32Array()
	next.append(alive[0] if won else alive[1])
	if not won:
		wear(entrants[alive[1]])
	for pair: int in range(1, alive.size() / 2):
		next.append(_simulate(alive[pair * 2], alive[pair * 2 + 1]))
	if contested_bronze and not won and alive.size() == 4:
		bronze_rival = alive[2] if next[1] == alive[3] else alive[3]
	rounds.append(next)
	player_alive = won
	if won:
		stamina_ceiling = maxf(0.4, stamina_ceiling - WEAR_PER_WIN)


func _simulate(a: int, b: int) -> int:
	## The rivals fight it out headless (BoutSim); the seed comes from the
	## event and the pair, so a reloaded bracket repeats the same results.
	var sim: BoutSim = _simulate_result(a, b)
	var winner: int = a if sim.winner != 1 else b
	wear(entrants[winner])
	npc_methods[winner] = sim.method
	return winner


func _simulate_result(a: int, b: int) -> BoutSim:
	var seed_value: int = hash("%s/%d/%d" % [event_id, a, b])
	return BoutSim.run(
		entrants[a].attributes(), entrants[a].archetype,
		entrants[b].attributes(), entrants[b].archetype,
		seed_value, ruleset if BoutRules.named(ruleset).uses_points() else "ibjjf_open",
		3, PackedFloat32Array([entrants[a].stamina_ceiling, entrants[b].stamina_ceiling])
	)


func podium_entrants() -> Dictionary:
	## Resolve the rest of the bracket for the ceremony without applying wear or
	## mutating the player's result. IBJJF puts both semifinal losers on bronze.
	var out: Dictionary = {}
	var finalists: PackedInt32Array
	var semifinals: PackedInt32Array
	var champion: int = -1
	for index: int in range(rounds.size()):
		match rounds[index].size():
			4: semifinals = rounds[index]
			2: finalists = rounds[index]
			1: champion = rounds[index][0]
	if finalists.size() != 2:
		return out
	if champion < 0:
		champion = finalists[1] if _simulate_result(finalists[0], finalists[1]).winner == 1 else finalists[0]
	out[1] = [champion]
	out[2] = [finalists[0] if champion == finalists[1] else finalists[1]]
	var bronze: Array[int] = []
	for entrant: int in semifinals:
		if not entrant in finalists:
			bronze.append(entrant)
	if bronze.size() == 2 and not ruleset.begins_with("ibjjf"):
		var first: int = bronze[0]
		var second: int = bronze[1]
		if placement() == 3:
			bronze = [0]
		else:
			bronze = [second if _simulate_result(first, second).winner == 1 else first]
	out[3] = bronze
	return out


func placement() -> int:
	## 1 gold, 2 silver, 3 bronze (lost a semifinal), 0 = no podium / not finished.
	if bronze_result >= 0:
		return bronze_result
	if bronze_rival >= 0:
		return 0
	var reached: int = rounds.size() - 1  # rounds the player completed
	var field: int = rounds[0].size()
	var final_round: int = int(round(log(float(field)) / log(2.0)))
	if field <= 2:
		return 1 if player_alive and reached >= 1 else 0
	if player_alive and reached >= final_round:
		return 1
	if not player_alive and reached == final_round:
		return 2
	if not player_alive and reached == final_round - 1:
		return 3
	return 0


func winner_of(round_index: int, slot: int) -> int:
	## Entrant index who came out of `slot` in round `round_index` (-1 = not played).
	if round_index + 1 >= rounds.size():
		return -1
	var next: PackedInt32Array = rounds[round_index + 1]
	return next[slot / 2] if slot / 2 < next.size() else -1
