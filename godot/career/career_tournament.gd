class_name CareerTournament
extends RefCounted
## Fight-day bracket of one event (spec "composicao de telas" §4): 8 or 16 men
## in the weight division (1 for an invite-only card), the player seeded
## first; the other bouts are decided by overall with a seeded roll. IBJJF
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
const ARCHETYPES: PackedStringArray = ["wrestler", "guard player", "leg locker", "pressure passer", "back taker"]
const GYM_NAMES: PackedStringArray = [
	"BTT", "Atos HQ", "Checkmat", "10th Planet", "AOJ", "B-Team", "Unity", "Fight Sports",
	"Six Blades", "Gracie Barra", "Alliance", "New Wave",
]
const WEAR_PER_WIN: float = 0.05


class Entrant:
	var name: String = ""
	var gym: String = ""
	var overall: int = 60
	var country: String = "us"
	var archetype: String = "wrestler"
	var is_player: bool = false


var event_id: String = ""
var entrants: Array[Entrant] = []
## Entrant indices alive at the start of each round; rounds[0] = full field.
var rounds: Array[PackedInt32Array] = []
var player_alive: bool = true
var stamina_ceiling: float = 1.0
var travel: String = "local"
var last_method: String = ""
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()


static func create(event: CareerCalendar.CareerEvent, player_overall: int, player_gym: String, player_name: String = "YOU") -> CareerTournament:
	var cup: CareerTournament = CareerTournament.new()
	cup.event_id = event.id
	cup._rng.seed = hash(event.id)
	var field: int = maxi(2, event.bracket_size if event.bracket_size > 1 else 2)
	var player: Entrant = Entrant.new()
	player.name = player_name
	player.gym = player_gym
	player.overall = player_overall
	player.is_player = true
	cup.entrants.append(player)
	var level: int = 58 + event.stars * 2 + (6 if event.invite_only else 0)
	for index: int in range(field - 1):
		cup.entrants.append(cup._make_rival(level))
	cup.rounds.append(PackedInt32Array(range(field)))
	return cup


func _make_rival(level: int) -> Entrant:
	var rival: Entrant = Entrant.new()
	rival.name = "%s %s" % [FIRST_NAMES[_rng.randi() % FIRST_NAMES.size()], LAST_NAMES[_rng.randi() % LAST_NAMES.size()]]
	rival.gym = GYM_NAMES[_rng.randi() % GYM_NAMES.size()]
	rival.overall = clampi(level + _rng.randi_range(-4, 6), 50, 92)
	rival.country = COUNTRIES[_rng.randi() % COUNTRIES.size()]
	rival.archetype = ARCHETYPES[_rng.randi() % ARCHETYPES.size()]
	return rival


func current_round() -> PackedInt32Array:
	return rounds[rounds.size() - 1]


func finished() -> bool:
	return not player_alive or current_round().size() <= 1


func next_opponent() -> Entrant:
	## Player is always the first slot of the current round (seed 1 path).
	var alive: PackedInt32Array = current_round()
	if finished() or alive.size() < 2:
		return null
	return entrants[alive[1]]


func round_title() -> String:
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
	var alive: PackedInt32Array = current_round()
	var next: PackedInt32Array = PackedInt32Array()
	next.append(alive[0] if won else alive[1])
	for pair: int in range(1, alive.size() / 2):
		next.append(_simulate(alive[pair * 2], alive[pair * 2 + 1]))
	rounds.append(next)
	player_alive = won
	if won:
		stamina_ceiling = maxf(0.4, stamina_ceiling - WEAR_PER_WIN)


func _simulate(a: int, b: int) -> int:
	var edge: float = float(entrants[a].overall - entrants[b].overall) / 20.0
	return a if _rng.randf() < clampf(0.5 + edge, 0.15, 0.85) else b


func placement() -> int:
	## 1 gold, 2 silver, 3 bronze (lost a semifinal), 0 = no podium / not finished.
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
