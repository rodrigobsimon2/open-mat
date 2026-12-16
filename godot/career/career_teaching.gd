class_name CareerTeaching
extends RefCounted
## Classes at the athlete's own academy, a weekly switch outside the camp blocks
## (operator 16/12/2026: "as aulas não consomem mais um bloco da semana que se mantém
## com 5 blocos", "consomem o mínimo de energia/fadiga mas também dão sp e dinheiro").
## A taught week costs CareerCatalog.TEACHING and counts toward the month's pay
## (CareerWeek.COACHING_MONTHLY, a quarter a week).
## Example: CareerTeaching.teach(state, true)


static func change_reason(state: CareerState, enabled: bool) -> String:
	## Why the switch cannot move now ("" = allowed).
	if CareerWeek.camp_done(state):
		return "CAMP DONE THIS WEEK"
	if enabled and CareerWeek.planned_energy(state) + int(CareerCatalog.TEACHING["energy"]) < 0:
		return "NOT ENOUGH ENERGY"
	return ""


static func teach(state: CareerState, enabled: bool) -> bool:
	## Start or stop the weekly classes.
	if state.teaching_at_gym == enabled:
		return true
	if not change_reason(state, enabled).is_empty():
		return false
	state.teaching_at_gym = enabled
	return true


static func due(state: CareerState) -> bool:
	## This week's class is still to be given.
	return state.teaching_at_gym and state.last_coaching_stamp != state.stamp()
