class_name CareerCondition
extends RefCounted
## How the athlete's body answers to the week (operator 10/12/2026: "precisamos
## deixar as ações semanais mais estratégicas, como a fadiga é carregada e como
## as energias são gastas"). Prototype sizes:
## - fatigue follows the athlete from week to week and eases at the end of each
##   one: BASE_RECOVERY plus a point per ENERGY_PER_POINT of energy left unspent,
##   so holding back is also a choice;
## - a tired athlete starts the week with less energy: above TIRED_FATIGUE every
##   point of fatigue takes one of energy;
## - the order of the blocks counts: a TRAIN block right after another one costs
##   STREAK_FATIGUE more, a break between them saves it;
## - each kind of training prepares something: drills are the cheapest skill
##   points; sparring keeps the athlete sharp (without a bout or sparring for
##   RUST_WEEKS the fight starts RUST_CEILING short of stamina); strength work
##   this week or the last one makes each bout cost CONDITIONED_RELIEF less.
## Example: CareerCondition.week_energy(70) -> 70

const BASE_RECOVERY: int = 6
const ENERGY_PER_POINT: int = 10
const TIRED_FATIGUE: int = 40
const STREAK_FATIGUE: int = 5
const RUST_WEEKS: int = 3
const RUST_CEILING: float = 0.05
const CONDITIONED_WEEKS: int = 1
const CONDITIONED_RELIEF: int = 3


static func week_energy(fatigue: int) -> int:
	## Energy at the start of a week. Example: week_energy(100) -> 40
	return CareerState.FULL_ENERGY - maxi(0, fatigue - TIRED_FATIGUE)


static func recovery(energy_left: int) -> int:
	## Fatigue eased at the end of the week. Example: recovery(50) -> 11
	return BASE_RECOVERY + maxi(0, energy_left) / ENERGY_PER_POINT


static func next_fatigue(fatigue: int, energy_left: int) -> int:
	return clampi(fatigue - recovery(energy_left), CareerState.MIN_FATIGUE, CareerState.MAX_FATIGUE)


static func start_week(state: CareerState) -> void:
	## Ease the fatigue with the energy left over, then fill the new week.
	state.monthly_fatigue = next_fatigue(state.monthly_fatigue, state.weekly_energy)
	state.weekly_energy = week_energy(state.monthly_fatigue)


static func is_training(action_id: String) -> bool:
	return str(CareerCatalog.action(action_id).get("category", "")) == "TRAIN"


static func streak_fatigue(state: CareerState, slot: int, action_id: String) -> int:
	## Extra fatigue of training two blocks in a row (the second one pays).
	if slot <= 0 or not is_training(action_id):
		return 0
	return STREAK_FATIGUE if is_training(state.slots[slot - 1]) else 0


static func block_delta(state: CareerState, slot: int, entry: Dictionary) -> CareerWeek.Delta:
	## What an activity gives in this block, counting the one before it.
	var delta: CareerWeek.Delta = CareerWeek.preview(state, entry)
	delta.fatigue += streak_fatigue(state, slot, str(entry.get("id", "")))
	return delta


static func record_training(state: CareerState, action_id: String) -> void:
	var activity: String = action_id.get_slice(CareerTraining.CHOICE_MARK, 0)
	if activity == "sparring":
		state.last_sparring = state.stamp()
	elif activity == "weights":
		state.last_strength = state.stamp()


static func rusty(state: CareerState) -> bool:
	## No sparring and no bout for more than RUST_WEEKS.
	return state.stamp() - maxi(state.last_sparring, state.last_bout) > RUST_WEEKS


static func conditioned(state: CareerState) -> bool:
	## Strength work this week or the one before.
	return state.last_strength >= 0 and state.stamp() - state.last_strength <= CONDITIONED_WEEKS


static func bout_fatigue(state: CareerState) -> int:
	return CareerWeek.BOUT_FATIGUE - (CONDITIONED_RELIEF if conditioned(state) else 0)


static func projection(state: CareerState, planned: CareerWeek.Delta) -> Vector2i:
	## (fatigue, energy) the next week would start with under this plan.
	var left: int = clampi(CareerWeek.planned_energy(state), 0, CareerState.FULL_ENERGY)
	var after: int = state.monthly_fatigue if CareerWeek.camp_done(state) else state.monthly_fatigue + planned.fatigue
	var fatigue: int = next_fatigue(clampi(after, CareerState.MIN_FATIGUE, CareerState.MAX_FATIGUE), left)
	return Vector2i(fatigue, week_energy(fatigue))


static func purpose_text(action_id: String) -> String:
	## One line on what the training prepares ("" = nothing beyond its numbers).
	match action_id:
		"sparring":
			return LocalText.message("Keeps you sharp: no stamina lost to rust for %d weeks") % RUST_WEEKS
		"weights":
			return LocalText.message("Conditioning: -%d fatigue per bout this week and the next") % CONDITIONED_RELIEF
		"physio":
			return LocalText.message("Takes a week off an injury")
	return ""
