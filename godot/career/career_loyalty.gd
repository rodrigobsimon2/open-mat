class_name CareerLoyalty
extends RefCounted
## Gym switches and the "Creonte" tag (spec v1.5 §5):
## - a team only takes the athlete once the CafProfile overall reaches its
##   overall_min and the hype its hype_min (operator 01/12/2026: "não deixe
##   trocar de academia até atingir um certo overall e hype");
## - 1st switch: leaving the origin gym after 6+ months for a bigger team is
##   natural (no tag);
## - the tag triggers when leaving before 12 months at the current gym, or on
##   2+ switches within 24 months;
## - while tagged, traditional teams refuse entry (proto: the spec's
##   "refuse or double the demands" read as double the hype requirement),
##   Tier 2 sponsor offers drop 25% and losses drain extra hype; former
##   teammates get +1 AI level (CareerFightDay);
## - clearing it: 24 straight months under one flag and 2 Grand Slams or
##   1 ADCC fought for it.
## Example: CareerLoyalty.would_trigger_creonte(state, "atos_hq") -> true

const NATURAL_LEAVE_MONTHS: int = 6
const LOYAL_MONTHS: int = 12
const SWITCH_WINDOW_MONTHS: int = 24
const CLEAR_MONTHS: int = 24
const CLEAR_BIG_EVENTS: int = 2


static func would_trigger_creonte(state: CareerState, target_gym: String) -> bool:
	if target_gym == state.active_gym_id:
		return false
	var leaving_origin: bool = state.active_gym_id == state.origin_gym_id and state.team_switches == 0
	if leaving_origin and state.months_at_current_gym >= NATURAL_LEAVE_MONTHS:
		return false
	if state.months_at_current_gym < LOYAL_MONTHS:
		return true
	return recent_switches(state) + 1 >= 2


static func recent_switches(state: CareerState) -> int:
	var count: int = 0
	for months_ago: int in state.switch_months:
		if months_ago < SWITCH_WINDOW_MONTHS:
			count += 1
	return count


static func entry_hype(state: CareerState, target_gym: String) -> int:
	var gym: Dictionary = CareerCatalog.gym(target_gym)
	var needed: int = int(gym.get("hype_min", 0))
	var villain: bool = CareerImage.side(state) == CareerImage.TRASH
	if (state.creonte_flag or villain) and bool(gym.get("traditional", false)):
		needed *= 2
	return needed


static func entry_overall(target_gym: String) -> int:
	return int(CareerCatalog.gym(target_gym).get("overall_min", 0))


static func switch_block_reason(state: CareerState, target_gym: String, overall: int) -> String:
	## "" when the team takes the athlete. Example: overall 61, hype 150 ->
	## "NEEDS OVR 63 · 300 HYPE" for Gracie Barra.
	if target_gym == state.active_gym_id:
		return "CURRENT GYM"
	var missing: PackedStringArray = []
	if overall < entry_overall(target_gym):
		missing.append(LocalText.message("OVR %d") % entry_overall(target_gym))
	if state.hype < entry_hype(state, target_gym):
		missing.append("%d HYPE" % entry_hype(state, target_gym))
	return "" if missing.is_empty() else LocalText.message("NEEDS %s") % " · ".join(missing)


static func switch_gym(state: CareerState, target_gym: String, overall: int) -> bool:
	## Changes the flag; returns true when the move tags the athlete Creonte.
	if not switch_block_reason(state, target_gym, overall).is_empty():
		return false
	var tagged: bool = would_trigger_creonte(state, target_gym)
	state.active_gym_id = target_gym
	state.months_at_current_gym = 0
	state.team_switches += 1
	state.switch_months.append(0)
	state.teaching_at_gym = false
	if not CareerWeek.camp_done(state) and state.slots[0] == CareerWeek.TEACHING_MARK:
		state.slots[0] = ""
	if tagged:
		state.creonte_flag = true
		state.creonte_months = 0
		state.creonte_big_events = 0
		state.hype = maxi(0, state.hype - 150)
	return tagged


static func month_passed(state: CareerState) -> void:
	state.months_at_current_gym += 1
	for index: int in range(state.switch_months.size()):
		state.switch_months[index] += 1
	if not state.creonte_flag:
		return
	state.creonte_months += 1
	if state.creonte_months >= CLEAR_MONTHS and state.creonte_big_events >= CLEAR_BIG_EVENTS:
		state.creonte_flag = false


static func record_big_event(state: CareerState, weight: int) -> void:
	## A Grand Slam counts 1, an ADCC 2 toward clearing the tag.
	if state.creonte_flag:
		state.creonte_big_events += weight


static func tier2_factor(state: CareerState) -> float:
	return 0.75 if state.creonte_flag else 1.0


static func teaching_change_reason(state: CareerState, enabled: bool) -> String:
	## A new class uses block one and must fit around the rest of the confirmed week.
	if CareerWeek.camp_done(state):
		return "CAMP DONE THIS WEEK"
	if not enabled:
		return ""
	if CareerCatalog.action(state.slots[0]).get("full_week", false):
		return "CLEAR THE FULL-WEEK ACTIVITY FIRST"
	if CareerWeek.planned_energy(state, 0) + int(CareerCatalog.TEACHING["energy"]) < 0:
		return "NOT ENOUGH ENERGY"
	return ""


static func teach(state: CareerState, enabled: bool) -> bool:
	## Start or stop the weekly classes at the current academy.
	if state.teaching_at_gym == enabled:
		return true
	if not teaching_change_reason(state, enabled).is_empty():
		return false
	state.teaching_at_gym = enabled
	state.slots[0] = CareerWeek.TEACHING_MARK if enabled else ""
	return true
