class_name CareerTournament
extends RefCounted
## Fight-day bracket of one event. Three entrants play two qualifiers and
## a final. In larger brackets ranking seeds determine the byes.
## The other bouts are simulated (BoutSim: both rivals' archetypes,
## ratings and traits, AI vs AI, 01/12/2026; before, a seeded roll on the
## overall). IBJJF
## gives two bronzes, so losing a semifinal is 3rd place; losing earlier
## places nobody. Multi-fight days wear the stamina ceiling down (-5% per
## won fight, proto). Opponents come from the roster (CareerRoster); the
## places left are generated generic fighters. Seeds derive from the event id, so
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
	"IBJJF": {"guard_player": 25, "pressure_passer": 22, "leg_locker": 18, "wrestler": 25, "judoka": 10},
	"UFC BJJ": {"leg_locker": 22, "wrestler": 32, "guard_player": 18, "pressure_passer": 18, "judoka": 10},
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
	## own camp fatigue, read with the player's rule
	## (CareerWeek.ceiling_for), then -5% per bout won on the day.
	var camp_fatigue: int = 0
	var stamina_ceiling: float = 1.0
	## Body weight (kg; 0 = unknown, no WeightEdge) and ranking points (the seeding).
	var weight_kg: float = 0.0
	var points: int = 0
	## His row in CareerRoster ("" = a generated rival of a small event).
	var roster_id: String = ""
	## His own way of fighting (FightStyle); empty for a generated rival.
	var style: Dictionary = {}
	## A brand's kit for the best of a division (CareerRoster.brand_kits); {} = the
	## academy's fabric.
	var kits: Dictionary = {}

	func ratings() -> Dictionary:
		## His ready build on a body of his weight, grown to this overall (13 ratings).
		var lbs: float = weight_kg / CafProfile.LBS_TO_KG if weight_kg > 0.0 else float(CafBuild.REFERENCE_LBS)
		return CafBuild.at_overall(CafBuild.fitted(archetype, lbs, CafBuild.even_height(lbs)), overall)

	func attributes() -> GrapplingAttributes:
		var attrs: GrapplingAttributes = CafArchetype.attributes_from(ratings())
		attrs.traits = traits.duplicate()
		attrs.style = style
		return attrs

	func style_name() -> String:
		return CafArchetype.named(archetype).display_name()


var event_id: String = ""
var entrants: Array[Entrant] = []
## With three entrants each row holds a pair, then the champion alone.
## Otherwise slots of each round, entrant indices; -1 = a bye (round 0) or a bout not yet
## decided. rounds[0] has the bracket's power-of-two size, so a field of 11 sits in
## 16 slots with 5 byes, given to the best seeds; rounds[k + 1] fills as round k is
## decided. The player stays entrant 0 and sits where his ranking seeds him.
var rounds: Array[PackedInt32Array] = []
var contested_bronze: bool = false
var bronze_rival: int = -1
var bronze_result: int = -1  # 0 = outside podium, 3 = bronze
var bronze_pair: PackedInt32Array = []
var bronze_winner: int = -1
var _first_winner: int = -1
var waiting: int = -1
var player_alive: bool = true
var stamina_ceiling: float = 1.0
var last_method: String = ""
## Bouts the player has fought today (byes are not bouts).
var bouts_played: int = 0
## A UFC BJJ fight night for the belt (CareerUfcBjj.title_bout).
var title_bout: bool = false
## Rounds the player skipped on a bye.
var byes_taken: int = 0
## Ruleset the other bouts are simulated under, and how each ended
## (entrant index of the winner -> method), for the bracket.
var ruleset: String = "ibjjf_open"
var npc_methods: Dictionary = {}
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()


static func create(event: CareerCalendar.CareerEvent, player_overall: int, player_gym: String, player_name: String = "YOU", player_kg: float = 0.0, player_points: int = -1, career: CareerState = null) -> CareerTournament:
	var cup: CareerTournament = CareerTournament.new()
	cup.event_id = event.id
	cup.ruleset = event.ruleset
	cup.contested_bronze = BoutRules.named(event.ruleset).is_adcc()
	cup._rng.seed = hash(event.id)
	var field: int = field_size(event)
	var player: Entrant = Entrant.new()
	player.name = player_name
	player.gym = player_gym
	player.overall = player_overall
	player.is_player = true
	player.weight_kg = player_kg
	player.points = player_points if player_points >= 0 else points_for(player_overall, 1.0)
	cup.entrants.append(player)
	var level: int = 58 + event.stars * 2 + (6 if event.invite_only else 0)
	var tier: int = 2 if event.invite_only else (1 if event.stars >= 4 else 0)
	var guests: Array[Dictionary] = attending(event, player_kg, career)
	for index: int in range(field - 1):
		var rival: Entrant = cup._make_rival(level, event.org, tier)
		rival.weight_kg = rival_kg(player_kg, event.absolute, cup._rng)
		if event.invite_only and career != null and player_kg > 0.0:  # a fight night: his UFC BJJ division
			cup.title_bout = CareerUfcBjj.title_bout(career, player_kg)
			cup._seat(rival, CareerUfcBjj.opponent(career, player_kg, player_overall), tier, career)
		elif event.superfight and player_kg > 0.0:
			cup._seat(rival, CareerGrandPrix.opponent(career, player_kg, player_overall), tier, career)
		elif index < guests.size():
			cup._seat(rival, guests[index], tier, career)
		else:
			cup._from_roster(rival, player_kg, event.absolute, tier, career)
		cup.entrants.append(rival)
	for index: int in range(1, cup.entrants.size()):
		arrive_worn(cup.entrants[index], hash("%s/arrival/%d" % [event.id, index]))
		cup.entrants[index].points = points_for(cup.entrants[index].overall, 0.8 + 0.4 * float(hash("%s/points/%d" % [event.id, index]) % 100) / 100.0)
	if field == 3:
		var order: Array[int] = cup._ranking_order()
		cup.waiting = order[1]
		cup.rounds.append(PackedInt32Array([order[0], order[2]]))
		if cup.waiting == 0:
			cup._advance_three(cup._simulate(order[0], order[2]))
		return cup
	cup.rounds.append(cup._seeded_slots())
	cup._advance_byes()
	return cup


## Share of a division's roster that comes to a Grand Slam or an ADCC major, to the Worlds,
## and of the whole roster that enters the Absolute of one of them. Open Mat's calibration.
const SLAM_SHOW: float = 0.8
const WORLDS_SHOW: float = 0.95
const ABSOLUTE_SHOW: float = 0.6
const MAJOR_ABSOLUTE_FIELD: Vector2i = Vector2i(8, 16)


static func attending(event: CareerCalendar.CareerEvent, player_kg: float, career: CareerState = null) -> Array[Dictionary]:
	## The roster athletes who come to a big event, best first (operator 19/12/2026: the
	## tops of the IBJJF and Flo rankings were not at the Pan, the Worlds, the Brasileiro
	## and the Europeans, "no abs desses eventos também está indo pouca gente"). The field
	## used to take only who was within ROSTER_REACH of a level drawn for the event, 62 to
	## 72 at a Grand Slam, so nobody rated above 75 ever came. Whoever the athlete accepted
	## a challenge from comes first. [] at a small event.
	## Example: attending(pan, 76.0, state)[0] is the division's best who came
	var big: bool = event.major or event.grand_slam_or_adcc()
	if not big or player_kg <= 0.0:
		return []
	var pool: Array[Dictionary] = CareerRoster.circuit(career) if event.absolute else CareerRoster.in_division(CareerRoster.division_for(player_kg), career)
	# The Grand Prix calls the best of the circuit, whatever they weigh.
	var share: float = 1.0 if event.by_invitation else ABSOLUTE_SHOW if event.absolute else (WORLDS_SHOW if event.stars >= 7 or event.ruleset == BoutRules.ADCC_WORLDS else SLAM_SHOW)
	var called: String = str(career.challenge.get("id", "")) if career != null else ""
	var came: Array[Dictionary] = []
	for athlete: Dictionary in pool:
		var id: String = str(athlete["id"])
		if event.absolute and not event.by_invitation and float(athlete["weight_kg"]) < ABSOLUTE_MIN_KG:
			continue
		# The athlete first: with the event first, neighbours in the ranking differ in the last
		# letter alone, their hashes are neighbours too, and the whole top five stayed home together.
		if id == called or float(hash("%s/comes/%s" % [id, event.id]) % 1000) / 1000.0 < share:
			came.append(athlete)
	came.sort_custom(func(a: Dictionary, b: Dictionary) -> bool:
		if (str(a["id"]) == called) != (str(b["id"]) == called):
			return str(a["id"]) == called
		return int(a["overall"]) > int(b["overall"]) if int(a["overall"]) != int(b["overall"]) else str(a["id"]) < str(b["id"]))
	return came


const ABSOLUTE_FIELD_MAX: int = 8
const ABSOLUTE_MIN_KG: float = 76.0
const ABSOLUTE_MEAN_KG: float = 97.0
## Tests pin the field of a variable event here (0 = drawn from the event).
static var force_field: int = 0


static func field_size(event: CareerCalendar.CareerEvent) -> int:
	## Athletes in the bracket. A fixed card keeps its size; the open events draw
	## theirs from the event (operator 13/12/2026: "são sempre quartas de final,
	## tem vezes que podem ser menos ou mais"): 3 to 16 at an Open, 6 to 16 at a
	## Grand Slam, 12 to 16 at the Worlds. A field that is no power of two gets byes.
	## The Absolute is small, 3 to ABSOLUTE_FIELD_MAX (operator 13/12/2026: "não pode ter
	## tantas pessoas assim no abs, os mais leves geralmente não vão").
	if force_field > 0:
		return force_field
	if not event.variable_field:
		return maxi(2, event.bracket_size if event.bracket_size > 1 else 2)
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = hash("%s/field" % event.id)
	var low: int = 3 if event.stars <= 2 else (12 if event.stars >= 7 else 6)
	var high: int = ABSOLUTE_FIELD_MAX if event.absolute else 16
	if event.absolute and event.major:
		low = MAJOR_ABSOLUTE_FIELD.x
		high = MAJOR_ABSOLUTE_FIELD.y
	low = mini(low, high)
	return clampi((rng.randi_range(low, high) + rng.randi_range(low, high) + 1) / 2, low, high)


static func points_for(overall: int, form: float) -> int:
	## Ranking points of an athlete of that overall, on the scale of the roster's ibjjf_base
	## (5 for a 50 up to ~200 for a 90), times how the season went (`form`).
	return maxi(1, roundi((5.0 + pow(maxf(float(overall) - 50.0, 0.0), 2.0) * 0.12) * form))


static func rival_kg(player_kg: float, absolute: bool, rng: RandomNumberGenerator) -> float:
	## A rival's weight: his division's, near the player's, or the heavier half of the
	## divisions at the Absolute, where the light athletes mostly stay out (it drew from
	## 58 kg up, around 86 kg). The numbers are Open Mat's own calibration.
	if player_kg <= 0.0:
		return 0.0
	if absolute:
		return clampf(rng.randfn(ABSOLUTE_MEAN_KG, 13.0), ABSOLUTE_MIN_KG, 135.0)
	return maxf(52.0, player_kg * rng.randf_range(0.94, 1.06))


const RIVAL_FATIGUE_MIN: int = 10
const RIVAL_FATIGUE_MAX: int = 90


static func arrive_worn(rival: Entrant, seed_value: int) -> void:
	## Camp fatigue of a rival, from his own seed (so the field's names and ratings
	## drawn before stay the same). Most arrive fresh enough; about a third carry a
	## heavy camp.
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = seed_value
	rival.camp_fatigue = rng.randi_range(RIVAL_FATIGUE_MIN, RIVAL_FATIGUE_MAX)
	rival.stamina_ceiling = CareerWeek.ceiling_for(rival.camp_fatigue, false)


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


## How far a roster athlete's overall may be from the one drawn for the event's level.
const ROSTER_REACH: int = 3


func _from_roster(rival: Entrant, player_kg: float, absolute: bool, tier: int, career: CareerState = null) -> void:
	## The drawn rival becomes the roster athlete of the division nearest in overall, when
	## one is within ROSTER_REACH and not in the bracket yet (operator 19/12/2026): the
	## best of the world fill Grand Slams and Worlds and only a few come to an Open, where
	## the rest of the field stays generated.
	if player_kg <= 0.0:
		return
	var pool: Array[Dictionary] = CareerRoster.circuit(career) if absolute else CareerRoster.in_division(CareerRoster.division_for(player_kg), career)
	var used: Array = entrants.map(func(entrant: Entrant) -> String: return entrant.roster_id)
	var pick: Dictionary = {}
	# Whoever the player accepted a challenge from is in his next bracket of the division.
	var called: String = str(career.challenge.get("id", "")) if career != null else ""
	for athlete: Dictionary in pool:
		if str(athlete["id"]) == called and not called in used:
			pick = athlete
			break
	for athlete: Dictionary in pool if pick.is_empty() else []:
		if str(athlete["id"]) in used or (absolute and float(athlete["weight_kg"]) < ABSOLUTE_MIN_KG):
			continue
		var gap: int = absi(int(athlete["overall"]) - rival.overall)
		if gap <= ROSTER_REACH and (pick.is_empty() or gap < absi(int(pick["overall"]) - rival.overall)):
			pick = athlete
	_seat(rival, pick, tier, career)


func _seat(rival: Entrant, pick: Dictionary, tier: int, career: CareerState = null) -> void:
	## The drawn rival becomes this roster athlete ({} leaves him as drawn).
	if pick.is_empty():
		return
	rival.roster_id = str(pick["id"])
	rival.name = str(pick["name"])
	rival.gym = str(pick["gym"])
	rival.overall = int(pick["overall"])
	rival.country = str(pick["country"])
	rival.archetype = str(pick["archetype"])
	rival.weight_kg = float(pick["weight_kg"])
	rival.style = pick.get("style", {})
	rival.kits = CareerRoster.brand_kits(pick, career)
	rival.traits = rival_traits(rival, tier, _rng)


func bout_tally() -> Dictionary:
	## Entrant index -> Vector2i(bouts won, bouts lost) over the rounds already decided.
	var out: Dictionary = {}
	if entrants.size() == 3:
		for index: int in range(rounds.size() - 1):
			_add_bout(out, rounds[index], winner_of(index, 0))
		return out
	if bronze_winner >= 0:
		_add_bout(out, bronze_pair, bronze_winner)
	for index: int in range(rounds.size() - 1):
		var slots: PackedInt32Array = rounds[index]
		var next: PackedInt32Array = rounds[index + 1]
		for pair: int in range(mini(slots.size() / 2, next.size())):
			var a: int = slots[pair * 2]
			var b: int = slots[pair * 2 + 1]
			if a < 0 or b < 0 or next[pair] < 0:
				continue
			out[next[pair]] = out.get(next[pair], Vector2i.ZERO) + Vector2i(1, 0)
			var loser: int = b if next[pair] == a else a
			out[loser] = out.get(loser, Vector2i.ZERO) + Vector2i(0, 1)
	return out


static func _add_bout(tally: Dictionary, pair: PackedInt32Array, winner: int) -> void:
	for athlete: int in pair:
		var result := Vector2i(1, 0) if athlete == winner else Vector2i(0, 1)
		tally[athlete] = tally.get(athlete, Vector2i.ZERO) + result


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
	## like the player's (FighterTraits.REQUIREMENT). A roster athlete's come first from
	## what his fights say (FightStyle.signs), and he has at least one of them.
	var count: int = [rng.randi_range(0, 1), rng.randi_range(1, 2), rng.randi_range(2, 3)][clampi(tier, 0, 2)]
	var top_level: int = clampi(tier + 1, 1, FighterTraits.MAX_LEVEL)
	var pool: Array = Array(FighterTraits.naturals(rival.archetype))
	pool.sort_custom(func(a: String, b: String) -> bool: return hash(a + rival.name) < hash(b + rival.name))
	var told: Array = Array(FightStyle.signs(rival.style))
	pool = told + pool.filter(func(id: String) -> bool: return not id in told)
	count = maxi(count, mini(1, told.size()))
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


static func seed_positions(size: int) -> PackedInt32Array:
	## Seed (1 = best) standing in each slot of a bracket of `size` slots: 1 meets
	## `size`, 2 meets `size - 1`, and the two best only meet in the final.
	## Example: seed_positions(4) -> [1, 4, 2, 3]
	var seeds: PackedInt32Array = PackedInt32Array([1])
	while seeds.size() < size:
		var doubled: PackedInt32Array = PackedInt32Array()
		for seed_number: int in seeds:
			doubled.append(seed_number)
			doubled.append(seeds.size() * 2 + 1 - seed_number)
		seeds = doubled
	return seeds


func _ranking_order() -> Array[int]:
	var order: Array[int] = []
	for index: int in range(entrants.size()):
		order.append(index)
	order.sort_custom(func(a: int, b: int) -> bool:
		if entrants[a].points != entrants[b].points:
			return entrants[a].points > entrants[b].points
		return a < b
	)
	return order


func _seeded_slots() -> PackedInt32Array:
	var order: Array[int] = _ranking_order()
	var size: int = 2
	while size < entrants.size():
		size *= 2
	var slots: PackedInt32Array = PackedInt32Array()
	for seed_number: int in seed_positions(size):
		slots.append(order[seed_number - 1] if seed_number <= order.size() else -1)
	return slots


func seed_of(entrant: int) -> int:
	## 1 = top of the ranking among this bracket's athletes.
	var better: int = 1
	for other: int in range(entrants.size()):
		if other != entrant and (entrants[other].points > entrants[entrant].points or (entrants[other].points == entrants[entrant].points and other < entrant)):
			better += 1
	return better


func has_bye() -> bool:
	return byes_taken > 0


func current_round() -> PackedInt32Array:
	return rounds[rounds.size() - 1]


func player_slot() -> int:
	return current_round().find(0)


func finished() -> bool:
	if bronze_rival >= 0:
		return false
	return not player_alive or current_round().size() <= 1


func next_opponent() -> Entrant:
	if bronze_rival >= 0:
		return entrants[bronze_rival]
	var alive: PackedInt32Array = current_round()
	var slot: int = player_slot()
	if finished() or slot < 0:
		return null
	var other: int = alive[slot ^ 1]
	return entrants[other] if other >= 0 else null


func is_final() -> bool:
	if entrants.size() == 3:
		return rounds.size() == 3
	return not finished() and bronze_rival < 0 and entrants.size() > 2 and current_round().size() == 2


func round_title() -> String:
	if entrants.size() == 3 and rounds.size() < 3:
		return "FIRST BOUT" if rounds.size() == 1 else "SECOND BOUT"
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
	bouts_played += 1
	if bronze_rival >= 0:
		bronze_winner = 0 if won else bronze_rival
		bronze_rival = -1
		bronze_result = 3 if won else 0
		var finalists: PackedInt32Array = current_round()
		rounds.append(PackedInt32Array([_simulate(finalists[0], finalists[1])]))
		return
	if entrants.size() == 3 and not is_final():
		var rival: int = current_round()[player_slot() ^ 1]
		if not won:
			wear(entrants[rival])
		stamina_ceiling = maxf(0.4, stamina_ceiling - WEAR_PER_WIN)
		_advance_three(0 if won else rival)
		return
	var opponent: int = current_round()[player_slot() ^ 1]
	if not won:
		wear(entrants[opponent])
	_play_round(won)
	if won:
		stamina_ceiling = maxf(0.4, stamina_ceiling - WEAR_PER_WIN)
	_advance_byes()


func _advance_three(winner: int) -> void:
	# A beats B. Only B faces C for the remaining spot against A.
	var pair: PackedInt32Array = current_round()
	var loser: int = pair[1] if pair[0] == winner else pair[0]
	if rounds.size() == 1:
		_first_winner = winner
		rounds.append(PackedInt32Array([loser, waiting]))
		if loser != 0:
			wear(entrants[loser])
		if winner == 0:
			_advance_three(_simulate(loser, waiting))
		elif last_method == "forfeit":
			_advance_three(waiting)
		return
	bronze_winner = loser
	rounds.append(PackedInt32Array([_first_winner, winner]))
	if loser == 0:
		player_alive = false
		rounds.append(PackedInt32Array([_simulate(_first_winner, winner)]))


func _play_round(player_won: bool) -> void:
	## Decides the current round: the player's pair by `player_won`, every other pair
	## by a bye or a simulated bout. Appends the next round.
	var alive: PackedInt32Array = current_round()
	var mine: int = player_slot() / 2
	var next: PackedInt32Array = PackedInt32Array()
	var other_losers: Array[int] = []
	for pair: int in range(alive.size() / 2):
		var a: int = alive[pair * 2]
		var b: int = alive[pair * 2 + 1]
		var winner: int = -1
		if pair == mine:
			winner = 0 if player_won else (b if a == 0 else a)
		elif a < 0 or b < 0:
			winner = maxi(a, b)
		else:
			winner = _simulate(a, b)
			other_losers.append(b if winner == a else a)
		next.append(winner)
	if contested_bronze and alive.size() == 4 and other_losers.size() == 1:
		bronze_pair = PackedInt32Array([alive[player_slot() ^ 1] if player_won else 0, other_losers[0]])
		if player_won:
			bronze_winner = _simulate(bronze_pair[0], bronze_pair[1])
		elif last_method == "forfeit":
			bronze_winner = other_losers[0]
			bronze_result = 0
		else:
			bronze_rival = other_losers[0]
	rounds.append(next)
	player_alive = player_won


func _advance_byes() -> void:
	## While the player's next round has no opponent (a bye), he walks through it.
	while player_alive and bronze_rival < 0 and current_round().size() > 1 and current_round()[player_slot() ^ 1] < 0:
		byes_taken += 1
		_play_round(true)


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
		3, PackedFloat32Array([entrants[a].stamina_ceiling, entrants[b].stamina_ceiling]),
		PackedFloat32Array([entrants[a].weight_kg, entrants[b].weight_kg])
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
	if bronze_winner >= 0:
		out[3] = [bronze_winner]
		return out
	for entrant: int in semifinals:
		if entrant >= 0 and not entrant in finalists:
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
	if entrants.size() == 3:
		if not finished():
			return 0
		return 3 if bronze_winner == 0 else (1 if player_alive else 2)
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
	if entrants.size() == 3:
		if round_index == 0:
			return _first_winner
		if round_index == 1:
			return rounds[2][1] if rounds.size() >= 3 else -1
	## Entrant index who came out of `slot` in round `round_index` (-1 = not played).
	if round_index + 1 >= rounds.size():
		return -1
	var next: PackedInt32Array = rounds[round_index + 1]
	return next[slot / 2] if slot / 2 < next.size() else -1


func mat_label(_round_index: int = -1) -> String:
	## The Absolute has its own event id. Reopening the bracket never rerolls the mat.
	var labels := BoutRules.mat_labels(BoutRules.named(ruleset).venue)
	if labels.is_empty():
		return ""
	var draw := RandomNumberGenerator.new()
	draw.seed = hash(event_id)
	return labels[draw.randi_range(0, labels.size() - 1)]
