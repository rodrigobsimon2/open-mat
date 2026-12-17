extends SceneTree
## Simulated career seasons, to size the Mat Coins (operator 16/12/2026: with money and SP
## apart "ficamos ricos, compramos todos os kits e aí, o que tem depois disso?"). The
## athlete plans the same camp every week (as far as the energy goes), enters up to
## EVENTS_PER_MONTH events he may and can pay, fights by BoutSim and buys nothing. Per season: MC in and out, the free rating points the camp
## gave, and what the balance would buy.
## Example: godot --headless --path godot -s tools/sim_career_economy.gd -- 3 2
## (seasons, events a month; the save goes to user://sim_economy_*.json)

const CAMP: PackedStringArray = ["drill", "sparring", "rest", "weights", "rest"]
const WEEKS_PER_SEASON: int = 48
const KIT_PRICE: int = 1500

var events_per_month: int = 2


func _init() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	var seasons: int = int(args[0]) if args.size() > 0 else 3
	events_per_month = int(args[1]) if args.size() > 1 else 2
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = "user://sim_economy_career.json"
	session.profile_path = "user://sim_economy_fighter.json"
	for season: int in seasons:
		_print_season(season + 1, session, _run_season(session))
	quit()


func _run_season(session: CareerSession) -> Dictionary:
	var tally: Dictionary = {"in": 0, "out": 0, "bouts": 0, "wins": 0, "events": 0, "cash": session.state.cash, "points": _free_points(session)}
	for week: int in WEEKS_PER_SEASON:
		_enter_events(session)
		CareerWeek.repeat_camp(session.state, CAMP)  # a tired week must not shrink the next one
		if session.fight_event() == null:
			_count(tally, session.advance_week())
			continue
		session.run_camp()
		_fight_day(session, tally)
		_count(tally, session.finish_event_week())
	return tally


func _enter_events(session: CareerSession) -> void:
	## Every event of the next two months he may enter, cheapest batch first come.
	var state: CareerState = session.state
	for ahead: int in 2:
		var month: int = (state.month - 1 + ahead) % 12 + 1
		var year: int = state.year + (1 if state.month + ahead > 12 else 0)
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(year, month):
			if _entered(state, year, month) < events_per_month and session.register_block_reason(event).is_empty():
				session.register(event)


func _entered(state: CareerState, year: int, month: int) -> int:
	var count: int = 0
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(year, month):
		count += 1 if state.registrations.has(event.id) or event.id in state.fought_events else 0
	return count


func _fight_day(session: CareerSession, tally: Dictionary) -> void:
	var cup: CareerTournament = session.begin_fight_day()
	tally["events"] += 1
	while cup != null and not cup.finished() and cup.next_opponent() != null:
		var rival: int = cup.entrants.find(cup.next_opponent())
		var bout: BoutSim = cup._simulate_result(0, rival)
		var won: bool = bout.winner == 0
		var bonus: int = session.profile.award_bout(1 if won else -1, won and bout.method == "submission")
		var summary: CareerResults.Summary = session.record_bout(won, bout.method, bonus)
		tally["bouts"] += 1
		tally["wins"] += 1 if won else 0
		if summary.event_over:
			return


func _count(tally: Dictionary, report: CareerWeek.MonthReport) -> void:
	if report == null:
		return
	for amount: int in report.income.values():
		tally["in"] += amount
	for amount: int in report.expenses.values():
		tally["out"] += amount


func _free_points(session: CareerSession) -> int:
	var total: int = 0
	for amount: int in session.profile.upgrades.values():
		total += amount
	return total


func _print_season(number: int, session: CareerSession, tally: Dictionary) -> void:
	var net: int = session.state.cash - int(tally["cash"])
	print("SEASON %d  overall %d  followers %d" % [number, session.overall(), session.state.followers])
	print("  events %d, bouts %d, wins %d" % [tally["events"], tally["bouts"], tally["wins"]])
	print("  month closes: +%d MC, -%d MC; wallet %d MC (%+d in the season, entries and purses included)" % [tally["in"], tally["out"], session.state.cash, net])
	print("  free rating points from the camp: %d" % (_free_points(session) - int(tally["points"])))
	print("  the season's balance buys: %d points of a 60 rating, or %d of an 80, or %d traits, or %d kits" % [
		net / CafProfile.upgrade_cost(60), net / CafProfile.upgrade_cost(80), net / (15 * CafProfile.MC_PER_POINT), net / KIT_PRICE,
	])
