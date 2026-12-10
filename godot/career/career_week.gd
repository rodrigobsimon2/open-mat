class_name CareerWeek
extends RefCounted
## Weekly and monthly loop (spec v1.5 §2):
## - five action blocks per week; each costs/gives cash, weekly energy,
##   monthly fatigue, skill points (to the CafProfile) and hype;
## - fatigue follows the athlete and sets the energy of the next week
##   (CareerCondition); brand commitments take a block (CareerSponsorAgenda);
##   the planned blocks spend it as they are slotted (planned_energy, shown in
##   the header) and run_week deducts it before the refill (operator,
##   30/11/2026: "a energy nunca é gasta");
## - week 4 closes the month: living cost and gym fee are charged, and
##   optional coaching, sponsors and instructional royalties paid. Teaching
##   earns cash and a gym fee discount for each week actually worked.
##   Cash remains at or above zero, accumulated fatigue carries over, and
##   month 12 pays the IBJJF ranking prizes.
## - fatigue lowers the fight's starting stamina ceiling: 50-79 -10%,
##   80+ -25% (+ camp injury risk), budget travel another -15%.
## - skill points (operator, 30/11/2026: harder to raise the overall): drills
##   and sparring pay 1 SP at every gym (no gym bonus since 01/12/2026);
##   a camp run with monthly fatigue at 75+ pays half (OVERTRAINED_SP_SCALE),
##   the fraction kept in CareerState.sp_progress.
## Prototype: the injury roll, seminar fee scaling and Tier-1 perks' sizes.
## Example: CareerWeek.preview(state, CareerCatalog.action("drill")).energy -> -25

const HIGH_FATIGUE: int = 75
const INJURY_FATIGUE: int = 80
const TEACHING_MARK: String = "teaching"
## Competing wears the athlete (operator 30/11/2026: "lutar um campeonato gasta
## energia também ... o atleta tem que escolher qual vai lutar"). Prototype
## sizes: in an event week a separate agenda entry holds the competition
## (travel, weigh-in, bouts) and takes EVENT_ENERGY of the week; every bout
## fought adds BOUT_FATIGUE to the month (CareerResults.apply_bout), which cuts
## the starting stamina ceiling at 50+/80+ and the skill points at 75+.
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
	var sp: int = 0
	## Exact skill points (overtraining halves them); `sp` is it rounded for display.
	var sp_exact: float = 0.0
	var hype: int = 0


class MonthReport:
	var income: Dictionary = {}  # label -> amount
	var expenses: Dictionary = {}
	var balance: int = 0
	var fatigue_carried: int = 0
	var season_prize: int = 0
	var ranking_position: int = 0
	## Sponsor breaches of the month ("KINGZ: MISSED POST 1/2 · STRIKE 1/2").
	var notes: PackedStringArray = PackedStringArray()


static func preview(state: CareerState, entry: Dictionary) -> Delta:
	var delta: Delta = Delta.new()
	if entry.is_empty():
		return delta
	delta.cash = int(entry["cash"])
	if str(entry["id"]) == "seminar":
		delta.cash = mini(2500, 800 + state.hype / 4)
	delta.energy = int(entry["energy"])
	delta.fatigue = int(entry["fatigue"])
	var multiplier: float = 1.0
	if state.monthly_fatigue >= HIGH_FATIGUE:
		multiplier *= OVERTRAINED_SP_SCALE
	delta.sp_exact = mini(int(entry["sp"]), CafProfile.POINTS_PER_BOUT) * multiplier
	delta.sp = roundi(delta.sp_exact)
	delta.hype = int(entry["hype"])
	return delta


static func locked_slot(state: CareerState) -> int:
	## Teaching at the gym takes slot 1 every week (-1 = none).
	return 0 if state.teaching_at_gym else -1


static func week_event(state: CareerState) -> CareerCalendar.CareerEvent:
	## The registered, not yet fought event of the current week (null = none).
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in_week(state.year, state.month, state.week):
		if state.registrations.has(event.id) and not event.id in state.fought_events:
			return event
	return null


static func reserved(state: CareerState, slot: int) -> bool:
	## Blocks the camp cannot use: the classes and this week's brand commitments.
	return slot == locked_slot(state) or not CareerSponsorAgenda.block_call(state, slot).is_empty()


static func _full_week_open(state: CareerState) -> bool:
	for slot: int in range(CareerState.SLOT_COUNT):
		if reserved(state, slot):
			return false
	return true


static func block_reason(state: CareerState, slot: int, entry: Dictionary, profile: CafProfile = null) -> String:
	## Why `entry` cannot go in `slot` ("" = allowed).
	if camp_done(state):
		return "CAMP DONE THIS WEEK"
	if entry.get("id") == TEACHING_MARK:
		return "MANAGE TEACHING AT YOUR ACADEMY"
	if slot == locked_slot(state):
		return "SLOT LOCKED · TEACHING AT GYM"
	if reserved(state, slot):
		return "SLOT TAKEN · BRAND COMMITMENT"
	if entry.get("weekend_only", false) and slot != CareerState.WEEKEND_SLOT:
		return "WEEKEND ONLY (SLOT 5)"
	var requirement: String = activity_requirement(state, entry, profile)
	if not requirement.is_empty():
		return requirement
	if bool(entry.get("heals", false)) and state.cash < 150:
		return "NOT ENOUGH CASH"
	if entry.get("full_week", false) and not _full_week_open(state):
		return "NEEDS ALL 5 BLOCKS"
	var remaining: int = planned_energy(state, slot)
	if entry.get("full_week", false):
		remaining = _available_energy(state)
	if remaining + int(entry["energy"]) < 0:
		return "NOT ENOUGH ENERGY"
	return ""


static func reason_text(reason: String) -> String:
	## A block_reason() in the player's language: "NEEDS 600 HYPE + 70 OVR"
	## -> "PRECISA DE 600 DE HYPE + 70 OVR"; fixed reasons are msgids.
	if not reason.begins_with("NEEDS "):
		return LocalText.message(reason)
	var parts: PackedStringArray = []
	for part: String in reason.trim_prefix("NEEDS ").split(" + "):
		var number: String = part.get_slice(" ", 0)
		parts.append(LocalText.message("%s " + part.trim_prefix(number + " ")) % number if part.contains(" ") else part)
	return LocalText.message("NEEDS %s") % " + ".join(parts)


static func activity_requirement(state: CareerState, entry: Dictionary, profile: CafProfile) -> String:
	## List every outstanding qualification for the selected activity.
	if entry.get("invite_only", false) and not state.booked(str(entry["id"])):
		return "BY INVITATION ONLY"
	var missing: PackedStringArray = []
	if entry.has("hype_min") and state.hype < int(entry["hype_min"]):
		missing.append("%d HYPE" % entry["hype_min"])
	if entry.has("overall_min") and (profile == null or profile.overall() < int(entry["overall_min"])):
		missing.append("%d OVR" % entry["overall_min"])
	if entry.has("wins_min") and (profile == null or profile.wins < int(entry["wins_min"])):
		missing.append("%d WINS" % entry["wins_min"])
	if entry.get("grand_slam_title", false) and not state.has_grand_slam_title():
		missing.append("1 GRAND SLAM TITLE")
	return "" if missing.is_empty() else "NEEDS " + " + ".join(missing)


static func planned_energy(state: CareerState, skip_slot: int = -1) -> int:
	## Energy left after the blocks already planned this week (once the camp
	## ran, its blocks and the event are already spent).
	if camp_done(state):
		return state.weekly_energy
	var energy: int = _available_energy(state)
	for index: int in range(CareerState.SLOT_COUNT):
		if index == skip_slot or state.slots[index].is_empty():
			continue
		var entry: Dictionary = CareerCatalog.action(state.slots[index])
		if entry.get("full_week", false) and (index > 0 or skip_slot >= 0):
			continue
		energy += int(entry.get("energy", 0))
	return mini(energy, CareerState.FULL_ENERGY)


static func _available_energy(state: CareerState) -> int:
	var event_cost: int = EVENT_ENERGY if week_event(state) != null else 0
	return state.weekly_energy - event_cost - CareerSponsorship.pending_energy(state)


static func assign(state: CareerState, slot: int, action_id: String, profile: CafProfile = null) -> bool:
	var entry: Dictionary = CareerCatalog.action(action_id)
	if slot < 0 or slot >= CareerState.SLOT_COUNT or (entry.is_empty() and not action_id.is_empty()):
		return false
	if action_id.is_empty() and (camp_done(state) or reserved(state, slot)):
		return false
	if not entry.is_empty() and not block_reason(state, slot, entry, profile).is_empty():
		return false
	if entry.get("full_week", false):
		state.slots.fill(action_id)
		return true
	for index: int in range(CareerState.SLOT_COUNT):
		if CareerCatalog.action(state.slots[index]).get("full_week", false):
			state.slots[index] = ""
	state.slots[slot] = action_id
	return true


static func slots_full(state: CareerState) -> bool:
	for index: int in range(CareerState.SLOT_COUNT):
		if state.slots[index].is_empty() and not reserved(state, index):
			return false
	return true


static func run_week(state: CareerState, profile: CafProfile) -> Delta:
	## Applies the planned blocks; returns the week's total.
	var total: Delta = Delta.new()
	var recorded_instructional: bool = false
	for index: int in range(CareerState.SLOT_COUNT):
		var action_id: String = state.slots[index]
		if action_id.is_empty() or (action_id == "instructional" and recorded_instructional):
			continue
		var entry: Dictionary = CareerCatalog.action(action_id)
		if action_id == TEACHING_MARK and not _record_class(state, index):
			continue
		if not activity_requirement(state, entry, profile).is_empty():
			continue
		recorded_instructional = recorded_instructional or action_id == "instructional"
		state.bookings.erase(action_id)  # an invite is good for one booking
		_add(total, CareerCondition.block_delta(state, index, entry))
		CareerCondition.record_training(state, action_id)
		if action_id == "physio":
			state.injured = false
	_deliver_calls(state, total)
	if recorded_instructional:
		state.instructionals_owned.append(
			{
				"title": "No-Gi System Vol. %d" % (state.instructionals_owned.size() + 1),
				"monthly": clampi(300 + state.hype / 10, 300, 1500)
			}
		)
	state.cash = maxi(0, state.cash + total.cash)
	if week_event(state) != null:
		total.energy -= EVENT_ENERGY
	state.weekly_energy = clampi(state.weekly_energy + total.energy, 0, CareerState.FULL_ENERGY)
	var already_injured: bool = state.injured
	state.monthly_fatigue += total.fatigue
	state.hype = clampi(state.hype + total.hype, 0, 10000)
	if profile != null:
		state.sp_progress += total.sp_exact
		var whole: int = floori(state.sp_progress + 0.0001)
		profile.skill_points += whole
		state.sp_progress = maxf(state.sp_progress - whole, 0.0)
	if state.monthly_fatigue >= INJURY_FATIGUE + 10 and not already_injured:
		state.injured = true  # overtraining camp injury (proto threshold)
	return total


static func _deliver_calls(state: CareerState, total: Delta) -> void:
	## The brand commitments confirmed for this week are done with the camp.
	for call: Dictionary in CareerSponsorAgenda.week_calls(state, "CONFIRMED"):
		call["status"] = "COMPLETED"
		_add(total, CareerSponsorship.deliver(state, call))


static func _record_class(state: CareerState, slot: int) -> bool:
	## A completed class earns its share even if the athlete later quits or switches gyms.
	if not reserved(state, slot) or state.last_coaching_stamp == state.stamp():
		return false
	var gym_id: String = state.active_gym_id
	state.coaching_weeks_by_gym[gym_id] = int(state.coaching_weeks_by_gym.get(gym_id, 0)) + 1
	state.last_coaching_stamp = state.stamp()
	return true


static func _add(total: Delta, delta: Delta) -> void:
	total.cash += delta.cash
	total.energy += delta.energy
	total.fatigue += delta.fatigue
	total.sp += delta.sp
	total.sp_exact += delta.sp_exact
	total.hype += delta.hype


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
	## month report on week 4, else null.
	if not camp_done(state):
		run_week(state, profile)
	state.slots = CareerState.empty_slots()
	if state.teaching_at_gym:
		state.slots[0] = TEACHING_MARK
	CareerCondition.start_week(state)
	_expire_invites(state)
	if state.week < WEEKS_PER_MONTH:
		state.week += 1
		return null
	var report: MonthReport = close_month(state, profile)
	state.week = 1
	state.month += 1
	if state.month > 12:
		state.month = 1
		state.year += 1
		state.season_wins = 0
		state.season_subs = 0
		state.season_podiums = 0
	return report


static func _expire_invites(state: CareerState) -> void:
	CareerMedia.prune_invites(state, 1)


static func living_cost(state: CareerState) -> int:
	## Housing + food; a Tier 1 barter sponsor takes 25% off.
	var living: int = CareerCatalog.LIVING_COST
	if _has_perk(state, "-25% Living Cost"):
		living = roundi(living * 0.75)
	return living


static func fixed_cost(state: CareerState) -> int:
	return living_cost(state) + _gym_fee(state, _upcoming_classes(state, state.teaching_at_gym))


static func month_forecast(state: CareerState, preview_teaching: bool = false) -> MonthReport:
	## Estimate the month close. The academy can quote opting in before the athlete chooses.
	var teaching: bool = state.teaching_at_gym or preview_teaching
	return _month_budget(state, _upcoming_classes(state, teaching))


static func _month_budget(state: CareerState, upcoming_classes: int) -> MonthReport:
	var report: MonthReport = MonthReport.new()
	report.expenses["LIVING COST"] = living_cost(state)
	var gym_fee: int = _gym_fee(state, upcoming_classes)
	if gym_fee > 0:
		report.expenses["GYM FEE"] = gym_fee
	var pay: int = _coaching_pay(state, upcoming_classes)
	if pay > 0:
		report.income[COACHING_LINE] = pay
	for slot: String in state.sponsors:
		var entry: Dictionary = CareerCatalog.sponsor(str(state.sponsors[slot]["id"]))
		if int(entry.get("monthly", 0)) > 0:
			report.income[str(entry["name"]).to_upper()] = roundi(int(state.sponsors[slot].get("monthly", entry["monthly"])) * CareerImage.pay_factor(state.sponsors[slot]))
	var royalties: int = 0
	for course: Dictionary in state.instructionals_owned:
		royalties += int(course["monthly"])
	if royalties > 0:
		report.income["INSTRUCTIONAL ROYALTIES"] = royalties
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


static func _gym_fee(state: CareerState, upcoming_classes: int) -> int:
	var teaching_weeks: int = int(state.coaching_weeks_by_gym.get(state.active_gym_id, 0)) + upcoming_classes
	var paid_weeks: int = maxi(0, WEEKS_PER_MONTH - teaching_weeks)
	return roundi(float(state.gym()["cost"]) * paid_weeks / WEEKS_PER_MONTH)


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
	_settle(state, report)
	state.coaching_weeks_by_gym.clear()
	CareerLoyalty.month_passed(state)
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
	var rows: Array[Dictionary] = IbjjfRanking.leaderboard(
		athlete, str(state.gym()["name"]), state.ibjjf_results, state.year
	)
	report.ranking_position = IbjjfRanking.player_position(rows)
	report.season_prize = IbjjfRanking.season_prize(report.ranking_position)
	if report.season_prize > 0:
		report.income["IBJJF RANKING #%d PRIZE" % report.ranking_position] = report.season_prize
		state.post(
			CareerCatalog.news_outlet("IBJJF"),
			"Season closes: IBJJF No-Gi ranking #%d for %s." % [report.ranking_position, state.athlete_label()],
			300
		)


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
	var fatigue: int = (
		state.monthly_fatigue - 10
		if _has_perk(state, "-10 Fatigue / month")
		else state.monthly_fatigue
	)
	state.monthly_fatigue = fatigue
	report.fatigue_carried = state.monthly_fatigue


static func _has_perk(state: CareerState, perk: String) -> bool:
	for slot: String in state.sponsors:
		if str(CareerCatalog.sponsor(str(state.sponsors[slot]["id"])).get("perk", "")) == perk:
			return true
	return false


static func in_debt(state: CareerState) -> bool:
	## Always false now that cash cannot go below zero (kept for old saves).
	return state.cash < 0 or state.debt > 0


static func fatigue_factor(fatigue: int) -> float:
	if fatigue >= INJURY_FATIGUE:
		return 0.75
	if fatigue >= 50:
		return 0.9
	return 1.0


static func stamina_ceiling(state: CareerState, travel: String) -> float:
	## Starting stamina ceiling share for a fight (1.0 = full).
	var ceiling: float = ceiling_for(state.monthly_fatigue, travel, state.injured)
	if CareerCondition.rusty(state):
		ceiling -= CareerCondition.RUST_CEILING
	return maxf(ceiling, 0.4)


static func ceiling_for(fatigue: int, travel: String, injured: bool) -> float:
	## The same rule for the player and for every rival (operator 07/12/2026:
	## "os outros lutadores também precisam estar cansados quando chegarem").
	## Example: ceiling_for(85, "budget", false) -> 0.6
	var ceiling: float = fatigue_factor(fatigue)
	if travel == "budget":
		ceiling -= 0.15
	if injured:
		ceiling -= 0.1
	return clampf(ceiling, 0.4, 1.0)
