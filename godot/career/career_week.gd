class_name CareerWeek
extends RefCounted
## Weekly and monthly loop (spec v1.5 §2):
## - five camp blocks per week, training or recovery only (operator 16/12/2026); each
##   costs/gives Mat Coins, weekly energy, monthly fatigue and rating work
##   (CareerTraining);
## - fatigue follows the athlete and sets the energy of the next week
##   (CareerCondition); the planned blocks spend it as they are slotted
##   (planned_energy, shown in the header) and run_week deducts it before the refill
##   (operator, 30/11/2026: "a energy nunca é gasta");
## - the classes the athlete teaches are a switch outside the blocks (CareerTeaching);
## - a new week opens with the blocks of the last one (repeat_camp, operator
##   16/12/2026: "repetir o camp");
## - week 4 closes the month: living cost and the gym fee (the same at every academy)
##   are charged, and coaching paid (an instructional pays once, on the day: operator
##   18/12/2026). Cash remains at or above zero, accumulated fatigue carries over,
##   and month 12 pays the IBJJF ranking prizes.
## - fatigue lowers the fight's starting stamina ceiling: 50-79 -10%,
##   80+ -25% (+ camp injury risk).
## - rating work (operator 16/12/2026, Mat Coins): each training block is one block of
##   work for the ratings it trains; a camp run with monthly fatigue at 75+ gives half
##   (OVERTRAINED_SP_SCALE).
## Prototype: the injury roll.
## Example: CareerWeek.preview(state, CareerCatalog.action("drill")).energy -> -25

const HIGH_FATIGUE: int = 75
const INJURY_FATIGUE: int = 80
## Competing wears the athlete (operator 30/11/2026: "lutar um campeonato gasta
## energia também ... o atleta tem que escolher qual vai lutar"). Prototype
## sizes: in an event week a separate agenda entry holds the competition
## (weigh-in, bouts) and takes EVENT_ENERGY of the week; every bout
## fought adds BOUT_FATIGUE to the month (CareerResults.apply_bout), which cuts
## the starting stamina ceiling at 50+/80+ and the rating work at 75+.
const EVENT_ENERGY: int = 40
const BOUT_FATIGUE: int = 10
const OVERTRAINED_SP_SCALE: float = 0.5
## Full four-week coaching pay, with each worked week worth a quarter.
const WEEKS_PER_MONTH: int = 4
const COACHING_MONTHLY: int = 1050
const COACHING_LINE: String = "CLASSES YOU TEACH"


class Delta:
	var cash: int = 0
	var energy: int = 0
	var fatigue: int = 0
	## Blocks of rating work (CareerTraining); overtraining halves them.
	var training: float = 0.0


class MonthReport:
	var income: Dictionary = {}  # label -> amount
	var expenses: Dictionary = {}
	var balance: int = 0
	var fatigue_carried: int = 0
	var season_prize: int = 0
	var ranking_position: int = 0
	## What changed with the partners in the month ("KINGZ ENDED THE DEAL").
	var notes: PackedStringArray = PackedStringArray()


static func preview(state: CareerState, entry: Dictionary) -> Delta:
	## What a camp block or the week's classes cost and give.
	var delta: Delta = Delta.new()
	if entry.is_empty():
		return delta
	delta.cash = int(entry["cash"])
	delta.energy = int(entry["energy"])
	delta.fatigue = int(entry["fatigue"])
	var multiplier: float = OVERTRAINED_SP_SCALE if state.monthly_fatigue >= HIGH_FATIGUE else 1.0
	delta.training = float(entry.get("train", 0.0)) * multiplier
	return delta


static func week_event(state: CareerState) -> CareerCalendar.CareerEvent:
	## The registered, not yet fought event of the current week (null = none).
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in_week(state.year, state.month, state.week):
		if state.registrations.has(event.id) and not event.id in state.fought_events:
			return event
	return null


static func block_reason(state: CareerState, slot: int, entry: Dictionary) -> String:
	## Why `entry` cannot go in `slot` ("" = allowed).
	if camp_done(state):
		return "CAMP DONE THIS WEEK"
	if bool(entry.get("heals", false)) and state.cash < 150:
		return "NOT ENOUGH MAT COINS"
	if planned_energy(state, slot) + int(entry["energy"]) < 0:
		return "NOT ENOUGH ENERGY"
	return ""


static func reason_text(reason: String) -> String:
	## A block_reason() in the player's language.
	return LocalText.message(reason)


static func planned_energy(state: CareerState, skip_slot: int = -1) -> int:
	## Energy left after the blocks already planned this week (once the camp
	## ran, its blocks, the classes and the event are already spent).
	if camp_done(state):
		return state.weekly_energy
	var energy: int = _available_energy(state)
	for index: int in range(CareerState.SLOT_COUNT):
		if index != skip_slot and not state.slots[index].is_empty():
			energy += int(CareerCatalog.action(state.slots[index]).get("energy", 0))
	return clampi(energy, 0, CareerState.FULL_ENERGY)  # an event entered on low energy leaves 0


static func _available_energy(state: CareerState) -> int:
	var event_cost: int = EVENT_ENERGY if week_event(state) != null else 0
	var classes: int = int(CareerCatalog.TEACHING["energy"]) if CareerTeaching.due(state) else 0
	return state.weekly_energy - event_cost + classes


static func assign(state: CareerState, slot: int, action_id: String) -> bool:
	## Plans `action_id` in a block ("" frees it).
	var entry: Dictionary = CareerCatalog.action(action_id)
	if slot < 0 or slot >= CareerState.SLOT_COUNT or camp_done(state):
		return false
	if not action_id.is_empty() and (entry.is_empty() or not block_reason(state, slot, entry).is_empty()):
		return false
	if state.slots[slot] != action_id:
		state.session_grades.erase(str(slot))  # another block: the session played is gone
	state.slots[slot] = action_id
	return true


static func repeat_camp(state: CareerState, plan: PackedStringArray) -> void:
	## Opens the week with last week's blocks, as far as the energy goes. Paid recovery
	## is never booked for the athlete.
	for index: int in range(mini(plan.size(), CareerState.SLOT_COUNT)):
		var entry: Dictionary = CareerCatalog.action(plan[index])
		if not entry.is_empty() and int(entry["cash"]) >= 0:
			assign(state, index, plan[index])


static func run_week(state: CareerState, profile: CafProfile) -> Delta:
	## Applies the planned blocks and the classes; returns the week's total.
	var total: Delta = Delta.new()
	for index: int in range(CareerState.SLOT_COUNT):
		var action_id: String = state.slots[index]
		var entry: Dictionary = CareerCatalog.action(action_id)
		if entry.is_empty():
			continue
		var block: Delta = CareerCondition.block_delta(state, index, entry)
		_add(total, block)
		if profile != null:
			CareerTraining.train(state, profile, CareerTraining.targets(action_id, profile), block.training * CareerTraining.block_worth(state, index))
		CareerCondition.record_training(state, action_id)
		if action_id == "physio":
			state.injured = false
	if CareerTeaching.due(state):
		_add(total, preview(state, CareerCatalog.TEACHING))
		_record_class(state)
	state.session_grades = {}
	state.cash = maxi(0, state.cash + total.cash)
	if week_event(state) != null:
		total.energy -= EVENT_ENERGY
	state.weekly_energy = clampi(state.weekly_energy + total.energy, 0, CareerState.FULL_ENERGY)
	var already_injured: bool = state.injured
	state.monthly_fatigue += total.fatigue
	if state.monthly_fatigue >= INJURY_FATIGUE + 10 and not already_injured:
		state.injured = true  # overtraining camp injury (proto threshold)
	return total


static func _record_class(state: CareerState) -> void:
	## A taught week earns its share even if the athlete stops later in the month.
	var gym_id: String = state.active_gym_id
	state.coaching_weeks_by_gym[gym_id] = int(state.coaching_weeks_by_gym.get(gym_id, 0)) + 1
	state.last_coaching_stamp = state.stamp()


static func _add(total: Delta, delta: Delta) -> void:
	total.cash += delta.cash
	total.energy += delta.energy
	total.fatigue += delta.fatigue
	total.training += delta.training


static func camp_done(state: CareerState) -> bool:
	## True once this week's camp ran (event weeks run it before FIGHT DAY).
	return state.camp_stamp == state.stamp()


static func run_camp(state: CareerState, profile: CafProfile) -> Delta:
	## Event week: apply the planned blocks now, without moving the date, so the
	## fighter trains before the bouts. Running it twice does nothing.
	if camp_done(state):
		return Delta.new()
	var total: Delta = run_week(state, profile)
	state.camp_stamp = state.stamp()
	return total


static func advance_week(state: CareerState, profile: CafProfile) -> MonthReport:
	## Runs the week (unless its camp already ran) and moves the date; returns the
	## month report on week 4, else null. The new week opens with the same camp.
	if not camp_done(state):
		run_week(state, profile)
	var plan: PackedStringArray = state.slots
	state.slots = CareerState.empty_slots()
	CareerCondition.start_week(state)
	CareerMedia.prune_invites(state, 1)
	var report: MonthReport = _next_date(state, profile)
	repeat_camp(state, plan)
	return report


static func _next_date(state: CareerState, profile: CafProfile) -> MonthReport:
	if state.week < WEEKS_PER_MONTH:
		state.week += 1
		return null
	var report: MonthReport = close_month(state, profile)
	state.week = 1
	state.month += 1
	if state.month > 12:
		state.month = 1
		state.year += 1
		FloRanking.new_year(state)
		CareerCircuit.new_year(state, profile)
		state.season_wins = 0
		state.season_subs = 0
		state.season_podiums = 0
	return report



static func month_forecast(state: CareerState, preview_teaching: bool = false) -> MonthReport:
	## Estimate the month close. The academy can quote opting in before the athlete chooses.
	var teaching: bool = state.teaching_at_gym or preview_teaching
	return _month_budget(state, _upcoming_classes(state, teaching))


static func _month_budget(state: CareerState, upcoming_classes: int) -> MonthReport:
	var report: MonthReport = MonthReport.new()
	var pay: int = _coaching_pay(state, upcoming_classes)
	if pay > 0:
		report.income[COACHING_LINE] = pay
	return report


static func _upcoming_classes(state: CareerState, teaching: bool) -> int:
	if not teaching:
		return 0
	var current_done: bool = camp_done(state) or state.last_coaching_stamp == state.stamp()
	return WEEKS_PER_MONTH - state.week + int(not current_done)


static func _coaching_pay(state: CareerState, upcoming_classes: int) -> int:
	var weeks: int = upcoming_classes
	for worked: int in state.coaching_weeks_by_gym.values():
		weeks += worked
	return roundi(float(COACHING_MONTHLY) * weeks / WEEKS_PER_MONTH)


static func forecast_net(report: MonthReport) -> int:
	## Sum of the income lines minus the expense lines.
	var net: int = 0
	for line: String in report.income:
		net += int(report.income[line])
	for line: String in report.expenses:
		net -= int(report.expenses[line])
	return net


static func close_month(state: CareerState, profile: CafProfile) -> MonthReport:
	var report: MonthReport = _month_budget(state, 0)
	if state.month == 12:
		_pay_season(state, profile, report)
	CareerSponsorship.close_month(state, report)
	CareerMedia.contract_month_passed(state)
	_settle(state, report)
	state.coaching_weeks_by_gym.clear()
	expire_adcc_qualification(state)
	return report


static func expire_adcc_qualification(state: CareerState) -> void:
	## A Trials win qualifies for the next Worlds only: the spot lapses when that
	## Worlds month closes, fought or skipped (fighting it already clears the flag).
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, state.month):
		if event.ruleset == BoutRules.ADCC_WORLDS:
			state.adcc_qualified = false


static func _pay_season(state: CareerState, profile: CafProfile, report: MonthReport) -> void:
	var athlete: String = profile.display_name() if profile != null else "YOU"
	FloAward.close_season(state, athlete, profile.overall() if profile != null else FloRanking.OVERALL_FROM, report)
	var division: String = profile.division_name() if profile != null else IbjjfRanking.DEFAULT_DIVISION
	for gi: bool in [false, true]:
		_pay_ranking(state, athlete, division, gi, report)


static func _pay_ranking(state: CareerState, athlete: String, division: String, gi: bool, report: MonthReport) -> void:
	## The season prize of one IBJJF ranking: the no-gi and the gi one pay each its own
	## (operator 27/12/2026: "tem para gi e nogi").
	var rows: Array[Dictionary] = IbjjfRanking.leaderboard(
		athlete, str(state.gym()["name"]), state.ibjjf_results, state.year, 13, 1, division, state, true, gi)
	var position: int = IbjjfRanking.player_position(rows)
	var prize: int = IbjjfRanking.season_prize(position)
	report.ranking_position = position if report.ranking_position == 0 else mini(report.ranking_position, position)
	report.season_prize += prize
	if prize == 0:
		return
	report.income[("IBJJF GI RANKING #%d PRIZE" if gi else "IBJJF NO-GI RANKING #%d PRIZE") % position] = prize
	var news: String = "Season closes: IBJJF Gi ranking #%d for %s." if gi else "Season closes: IBJJF No-Gi ranking #%d for %s."
	state.post(CareerCatalog.news_outlet("IBJJF"), LocalText.message(news) % [position, state.athlete_label()], 300)


static func _settle(state: CareerState, report: MonthReport) -> void:
	var income: int = 0
	var expenses: int = 0
	for amount: int in report.income.values():
		income += amount
	for amount: int in report.expenses.values():
		expenses += amount
	state.cash = maxi(0, state.cash + income - expenses)
	state.debt = 0
	report.balance = state.cash
	report.fatigue_carried = state.monthly_fatigue


static func in_debt(state: CareerState) -> bool:
	## Always false now that cash cannot go below zero (kept for old saves).
	return state.cash < 0 or state.debt > 0


static func fatigue_factor(fatigue: int) -> float:
	if fatigue >= INJURY_FATIGUE:
		return 0.75
	if fatigue >= 50:
		return 0.9
	return 1.0


static func stamina_ceiling(state: CareerState) -> float:
	## Starting stamina ceiling share for a fight (1.0 = full).
	var ceiling: float = ceiling_for(state.monthly_fatigue, state.injured)
	if CareerCondition.rusty(state):
		ceiling -= CareerCondition.RUST_CEILING
	return maxf(ceiling, 0.4)


static func ceiling_for(fatigue: int, injured: bool) -> float:
	## The same rule for the player and for every rival (operator 07/12/2026:
	## "os outros lutadores também precisam estar cansados quando chegarem").
	## Example: ceiling_for(85, false) -> 0.75
	var ceiling: float = fatigue_factor(fatigue)
	if injured:
		ceiling -= 0.1
	return clampf(ceiling, 0.4, 1.0)
