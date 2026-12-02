class_name CareerWeek
extends RefCounted
## Weekly and monthly loop (spec v1.5 §2):
## - three action blocks per week; each costs/gives cash, weekly energy,
##   monthly fatigue, skill points (to the CafProfile) and hype;
## - weekly energy refills every week; fatigue accumulates over the month;
##   the planned blocks spend it as they are slotted (planned_energy, shown in
##   the header) and run_week deducts it before the refill (operator,
##   30/11/2026: "a energy nunca é gasta");
## - week 4 closes the month: living cost + gym fee (none while teaching),
##   sponsors and instructional royalties credited; the classes the athlete
##   teaches pay the fixed costs plus COACHING_MARGIN, so money always grows
##   and never goes below zero (operator, 30/11/2026: "dinheiro não pode
##   ficar no negativo, e tem que aumentar"; before, a new fighter who only
##   trained fell $350 into debt in the first month); fatigue above 60 carries
##   over (overtraining); month 12 pays the IBJJF ranking prizes;
## - fatigue lowers the fight's starting stamina ceiling: 50-79 -10%,
##   80+ -25% (+ camp injury risk), budget travel another -15%.
## - skill points (operator, 30/11/2026: harder to raise the overall): drills
##   and sparring pay 1 SP at every gym (no gym bonus since 01/12/2026);
##   a camp run with monthly fatigue at 75+ pays half (OVERTRAINED_SP_SCALE),
##   the fraction kept in CareerState.sp_progress.
## Prototype: the injury roll, seminar fee scaling and Tier-1 perks' sizes.
## Example: CareerWeek.preview(state, CareerCatalog.action("drill")).energy -> -25

const FATIGUE_CARRY: int = 60
const HIGH_FATIGUE: int = 75
const INJURY_FATIGUE: int = 80
const TEACHING_MARK: String = "teaching"
## Competing wears the athlete (operator 30/11/2026: "lutar um campeonato gasta
## energia também ... o atleta tem que escolher qual vai lutar"). Prototype
## sizes: in an event week a fourth agenda entry holds the event
## (travel, weigh-in, bouts) and takes EVENT_ENERGY of the week; every bout
## fought adds BOUT_FATIGUE to the month (CareerResults.apply_bout), which cuts
## the starting stamina ceiling at 50+/80+ and the skill points at 75+.
const EVENT_ENERGY: int = 40
const BOUT_FATIGUE: int = 10
const OVERTRAINED_SP_SCALE: float = 0.5
## What a month of teaching classes leaves after living cost and gym fee.
const COACHING_MARGIN: int = 200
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
	## Sponsor breaches of the month ("VENUM: MISSED POST 1/2 · STRIKE 1/2").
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
	return slot == locked_slot(state)


static func block_reason(state: CareerState, slot: int, entry: Dictionary, profile: CafProfile = null) -> String:
	## Why `entry` cannot go in `slot` ("" = allowed).
	if camp_done(state):
		return "CAMP DONE THIS WEEK"
	if slot == locked_slot(state):
		return "SLOT LOCKED · TEACHING AT GYM"
	if entry.has("slot_only") and int(entry["slot_only"]) != slot:
		return "WEEKEND ONLY (SLOT 3)"
	var requirement: String = activity_requirement(state, entry, profile)
	if not requirement.is_empty():
		return requirement
	if bool(entry.get("heals", false)) and state.cash < 150:
		return "NOT ENOUGH CASH"
	if int(entry.get("slots", 1)) > 1 and locked_slot(state) >= 0:
		return "NEEDS ALL 3 BLOCKS"
	var remaining: int = planned_energy(state, slot)
	if int(entry.get("slots", 1)) > 1:
		remaining = state.weekly_energy - (EVENT_ENERGY if week_event(state) != null else 0)
	if remaining + int(entry["energy"]) < 0:
		return "NOT ENOUGH ENERGY"
	return ""


static func activity_requirement(state: CareerState, entry: Dictionary, profile: CafProfile) -> String:
	## Any listed career milestone unlocks the activity, e.g. 250 hype OR one win.
	var missing: PackedStringArray = []
	if entry.has("hype_min"):
		if state.hype >= int(entry["hype_min"]):
			return ""
		missing.append("%d HYPE" % entry["hype_min"])
	if entry.has("overall_min"):
		if profile != null and profile.overall() >= int(entry["overall_min"]):
			return ""
		missing.append("%d OVR" % entry["overall_min"])
	if entry.has("wins_min"):
		var wins: int = int(entry["wins_min"])
		if profile != null and profile.wins >= wins:
			return ""
		missing.append("%d WIN%s" % [wins, "" if wins == 1 else "S"])
	if entry.get("grand_slam_title", false):
		if state.has_grand_slam_title():
			return ""
		missing.append("1 GRAND SLAM TITLE")
	return "" if missing.is_empty() else "NEEDS " + " OR ".join(missing)


static func planned_energy(state: CareerState, skip_slot: int = -1) -> int:
	## Energy left after the blocks already planned this week (once the camp
	## ran, its blocks and the event are already spent).
	if camp_done(state):
		return state.weekly_energy
	var energy: int = state.weekly_energy - (EVENT_ENERGY if week_event(state) != null else 0)
	for index: int in range(CareerState.SLOT_COUNT):
		if index == skip_slot or state.slots[index].is_empty():
			continue
		var entry: Dictionary = CareerCatalog.action(state.slots[index])
		if int(entry.get("slots", 1)) > 1 and (index > 0 or skip_slot >= 0):
			continue
		energy += int(entry.get("energy", 0))
	return mini(energy, CareerState.FULL_ENERGY)


static func assign(state: CareerState, slot: int, action_id: String, profile: CafProfile = null) -> bool:
	var entry: Dictionary = CareerCatalog.action(action_id)
	if slot < 0 or slot >= CareerState.SLOT_COUNT or (entry.is_empty() and not action_id.is_empty()):
		return false
	if action_id.is_empty() and (camp_done(state) or reserved(state, slot)):
		return false
	if not entry.is_empty() and not block_reason(state, slot, entry, profile).is_empty():
		return false
	if int(entry.get("slots", 1)) > 1:
		state.slots = PackedStringArray([action_id, action_id, action_id])
		return true
	for index: int in range(CareerState.SLOT_COUNT):
		if int(CareerCatalog.action(state.slots[index]).get("slots", 1)) > 1:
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
		if not activity_requirement(state, entry, profile).is_empty():
			continue
		recorded_instructional = recorded_instructional or action_id == "instructional"
		var delta: Delta = preview(state, entry)
		_add(total, delta)
		if action_id == "physio":
			state.injured = false
	if recorded_instructional:
		state.instructionals_owned.append(
			{
				"title": "No-Gi System Vol. %d" % (state.instructionals_owned.size() + 1),
				"monthly": clampi(300 + state.hype / 10, 300, 1500)
			}
		)
		state.post("bjj_fanatics", "New instructional out now on BJJ Fanatics.", total.hype)
	state.cash = maxi(0, state.cash + total.cash)
	if week_event(state) != null:
		total.energy -= EVENT_ENERGY
	state.weekly_energy = clampi(state.weekly_energy + total.energy, 0, CareerState.FULL_ENERGY)
	state.monthly_fatigue = clampi(state.monthly_fatigue + total.fatigue, 0, 100)
	state.hype = clampi(state.hype + total.hype, 0, 10000)
	if profile != null:
		state.sp_progress += total.sp_exact
		var whole: int = floori(state.sp_progress + 0.0001)
		profile.skill_points += whole
		state.sp_progress = maxf(state.sp_progress - whole, 0.0)
	if state.monthly_fatigue >= INJURY_FATIGUE + 10 and not state.injured:
		state.injured = true  # overtraining camp injury (proto threshold)
		state.post(
			"bjj_heroes", "Reports of a training injury after a brutal camp. Physio needed.", 0
		)
	return total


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
	state.slots = PackedStringArray(["", "", ""])
	if state.teaching_at_gym:
		state.slots[0] = TEACHING_MARK
	state.weekly_energy = CareerState.FULL_ENERGY
	_expire_invites(state)
	if state.week < 4:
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
	var kept: Array[Dictionary] = []
	for invite: Dictionary in state.invites:
		invite["weeks_left"] = int(invite.get("weeks_left", 2)) - 1
		if int(invite["weeks_left"]) > 0:
			kept.append(invite)
		elif str(invite.get("kind", "")) == "sponsor_call":
			CareerSponsorship.call_expired(state, invite)  # unanswered: a strike
	state.invites = kept


static func living_cost(state: CareerState) -> int:
	## Housing + food; a Tier 1 barter sponsor takes 25% off.
	var living: int = CareerCatalog.LIVING_COST
	if _has_perk(state, "-25% Living Cost"):
		living = roundi(living * 0.75)
	return living


static func fixed_cost(state: CareerState) -> int:
	return living_cost(state) + (0 if state.teaching_at_gym else int(state.gym()["cost"]))


static func month_forecast(state: CareerState) -> MonthReport:
	## Income and expense lines the next month closing will apply, state untouched.
	## Example: CareerWeek.month_forecast(state).expenses["LIVING COST"] -> 850
	var report: MonthReport = MonthReport.new()
	report.expenses["LIVING COST"] = living_cost(state)
	if not state.teaching_at_gym:
		report.expenses["GYM FEE"] = int(state.gym()["cost"])
	report.income[COACHING_LINE] = coaching_income(state)
	for slot: String in state.sponsors:
		var entry: Dictionary = CareerCatalog.sponsor(str(state.sponsors[slot]["id"]))
		if int(entry.get("monthly", 0)) > 0:
			report.income[str(entry["name"]).to_upper()] = int(state.sponsors[slot].get("monthly", entry["monthly"]))
	var royalties: int = 0
	for course: Dictionary in state.instructionals_owned:
		royalties += int(course["monthly"])
	if royalties > 0:
		report.income["INSTRUCTIONAL ROYALTIES"] = royalties
	return report


static func coaching_income(state: CareerState) -> int:
	## Fixed costs plus COACHING_MARGIN. Example: Checkmat -> 850 + 500 + 200.
	return fixed_cost(state) + CareerCatalog.LIVING_COST - living_cost(state) + COACHING_MARGIN


static func forecast_net(report: MonthReport) -> int:
	## Sum of the income lines minus the expense lines.
	var net: int = 0
	for line: String in report.income:
		net += int(report.income[line])
	for line: String in report.expenses:
		net -= int(report.expenses[line])
	return net


static func close_month(state: CareerState, profile: CafProfile) -> MonthReport:
	var report: MonthReport = month_forecast(state)
	if state.month == 12:
		_pay_season(state, profile, report)
	CareerSponsorship.close_month(state, report)
	_settle(state, report)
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
			"flo_news",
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
	report.fatigue_carried = maxi(0, fatigue - FATIGUE_CARRY)
	state.monthly_fatigue = report.fatigue_carried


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
	var ceiling: float = fatigue_factor(state.monthly_fatigue)
	if travel == "budget":
		ceiling -= 0.15
	if state.injured:
		ceiling -= 0.1
	return clampf(ceiling, 0.4, 1.0)
