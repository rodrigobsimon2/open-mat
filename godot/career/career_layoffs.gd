class_name CareerLayoffs
extends RefCounted
## The injuries of the rivals (operator 30/12/2026): who is out this week. They miss the
## Grand Slams, the brackets and the fight nights, and a UFC BJJ champion out for
## VACATES_WEEKS or more leaves the belt to the best of the division who can fight.
## Nothing is saved: each week of each athlete is drawn from the career's athlete, so the
## same career always gives the same answer. The rate and the weeks are calibration.
## Example: CareerLayoffs.weeks_out(state, "middle_07") -> 6

## One new layoff for this many athletes, each week: about one in ten is out at a time.
const ONE_IN: int = 70
const SERIOUS_SHARE: float = 0.3
const VACATES_WEEKS: int = 16


static func layoff(state: CareerState, id: String) -> Dictionary:
	## {"part", "weeks" left, "since" (week stamp), "total"}, {} when he can fight.
	var now: int = state.stamp()
	for week: int in range(now, maxi(-1, now - CareerInjury.WEEKS[CareerInjury.SERIOUS].y), -1):
		var drawn: int = hash([state.athlete, id, week])
		if drawn % ONE_IN != 0:
			continue
		var total: int = _length(drawn / ONE_IN)
		if week + total > now:
			return {"part": _part(drawn / ONE_IN), "weeks": week + total - now, "since": week, "total": total}
	return {}


static func weeks_out(state: CareerState, id: String) -> int:
	return int(layoff(state, id).get("weeks", 0)) if state != null and id != "" else 0


static func able(state: CareerState, rows: Array[Dictionary]) -> Array[Dictionary]:
	## Those who can fight this week; everyone when there is no career.
	return rows.filter(func(row: Dictionary) -> bool: return weeks_out(state, str(row["id"])) == 0)


static func _length(drawn: int) -> int:
	var level: int = CareerInjury.SERIOUS if float(drawn % 1000) / 1000.0 < SERIOUS_SHARE else CareerInjury.MODERATE
	var span: Vector2i = CareerInjury.WEEKS[level]
	return span.x + (drawn / 1000) % (span.y - span.x + 1)


static func _part(drawn: int) -> String:
	return CareerInjury.CAN_BE_SERIOUS[(drawn / 100000) % CareerInjury.CAN_BE_SERIOUS.size()]


static func vacate_belts(state: CareerState) -> void:
	## Once a week: the champions who will not be back in time leave their belts.
	for division: String in CareerUfcBjj.names():
		# The belt as written: CareerUfcBjj.belt() lists the whole division to check it.
		var held: String = str(state.ufc_belts.get(division, CareerUfcBjj.CHAMPIONS[division]))
		var out: Dictionary = layoff(state, held) if held != CareerUfcBjj.PLAYER else {}
		if int(out.get("weeks", 0)) < VACATES_WEEKS:
			continue
		var pool: Array[Dictionary] = CareerUfcBjj.pool(state, division)
		var next: Array[Dictionary] = able(state, pool)
		if next.is_empty():
			continue
		state.ufc_belts[division] = str(next[0]["id"])
		state.post(CareerCatalog.news_outlet("UFC BJJ"), LocalText.message("%s is out for %s (%s) and leaves the UFC BJJ %s belt. The new champion is %s.") % [
			_name(pool, held), LocalText.weeks(int(out["weeks"])).to_lower(), LocalText.message(str(CareerInjury.NAMES[out["part"]])).to_lower(),
			LocalText.message(division), next[0]["name"]], 0)


static func _name(rows: Array[Dictionary], id: String) -> String:
	for row: Dictionary in rows:
		if str(row["id"]) == id:
			return str(row["name"])
	return id
