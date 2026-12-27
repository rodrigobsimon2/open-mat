class_name CareerCalendar
extends RefCounted
## Event calendar of a career year (spec v1.5 §3), weight division only:
## - every month: an ADCC Open and either an IBJJF Grand Slam or two weekends of
##   IBJJF Opens in different cities (operator 30/11/2026: "até 3 ou 4 ...
##   opens em diversos lugares, adcc"), so a month has 3–6 events and some
##   weeks offer two: one event per week, the athlete picks (CareerSession);
## - half the season in the gi, half without (operator 27/12/2026: "meia temporada de
##   kimono e meia temporada sem kimono"; "os opens tem com e sem kimono acontecendo em
##   dias diferentes um seguido do outro, os slams são os mesmos terminando em junho"):
##   the gi Grand Slams are Euros (M1), Pan (M3), Brasileiro (M5) and the Worlds (M6,
##   7 stars), the no-gi ones the same four in M7, M9, M10 and M11. An Open weekend is
##   the gi on Saturday and the no-gi on Sunday, and the athlete may fight both. The
##   months are Open Mat's own, except June;
## - UFC BJJ main cards (even months): under contract, or by invitation
##   (CareerUfcInvite: submission wins, events fought and followers);
## - UFC BJJ Opens (odd months, AGENTS.md): open entry on
##   the arena floor, points with negatives, submission-only final;
## ADCC Trials use the existing career cycle. Dates, cities and entry fees are
## simulated, and the calendar only displays playable events.
## Example: CareerCalendar.events_in(2026, 2)[0].name -> "IBJJF LAS VEGAS GI OPEN"

const OPEN_CITIES: PackedStringArray = [
	"Rio", "Atlanta", "Orlando", "Dallas", "Las Vegas", "San Diego", "New York", "Boston",
	"Miami", "Houston", "Chicago", "Los Angeles",
]
const UFC_OPEN_CITIES: PackedStringArray = ["Las Vegas", "Austin", "Miami", "Nashville"]
const GRAND_SLAMS: Dictionary = {
	1: ["IBJJF EUROPEAN GI", "Lisbon"],
	3: ["IBJJF PAN GI", "Kissimmee"],
	5: ["IBJJF BRASILEIRO GI", "Barueri"],
	6: ["IBJJF WORLD GI", "Long Beach"],
	7: ["IBJJF EUROPEAN NO-GI", "Lisbon"],
	9: ["IBJJF PAN NO-GI", "Kissimmee"],
	10: ["IBJJF BRASILEIRO NO-GI", "Barueri"],
	11: ["IBJJF WORLD NO-GI", "Anaheim"],
}
## Operator 25/12/2026: "o grand prix pode ficar após o mundial, não deixe o mundial em
## dezembro". The Worlds was in month 12; the Grand Prix now closes the season there.
const WORLDS_MONTH: int = 11
const GI_WORLDS_MONTH: int = 6
const ADCC_TRIAL_MONTHS: PackedInt32Array = [3, 6, 9, 11]
const ADCC_WORLDS_MONTH: int = 8
const PLAYABLE_ORGS: PackedStringArray = ["IBJJF", "UFC BJJ", "ADCC"]
const ENABLED_ORGS: PackedStringArray = ["IBJJF", "UFC BJJ", "ADCC"]
## Artwork of the IBJJF events (operator's banners, assets/career/events).
const EVENT_ART_DIR: String = "res://assets/career/events/"
const GRAND_SLAM_ART: Dictionary = {
	1: "ibjjf_euros_gi", 3: "ibjjf_pans_gi", 5: "ibjjf_brasileiros_gi", 6: "ibjjf_worlds_gi",
	7: "ibjjf_euros", 9: "ibjjf_pans", 10: "ibjjf_brasileiros", 11: "ibjjf_worlds",
}


static func entry_fee(_event: CareerEvent, _weeks_ahead: int) -> int:
	## Keep the historical fee on events for refunds from older saves only.
	return 0


class CareerEvent:
	var id: String = ""
	var org: String = "IBJJF"
	var name: String = ""
	var city: String = ""
	var year: int = 2026
	var month: int = 1
	var week: int = 1
	var ruleset: String = "ibjjf_open"
	var stream: String = "youtube"
	## Legacy price for refunds on registrations saved without an amount.
	var fee: int = 150
	## IBJJF ranking weight: Open 1, Grand Slam 4, Worlds 7 (0 = no ranking).
	var stars: int = 0
	var bracket_size: int = 8
	## The field is drawn from the event (CareerTournament.field_size), with byes for
	## the best seeds when it is no power of two; fixed brackets keep bracket_size.
	var variable_field: bool = false
	## Open weight: every division fights in one bracket (WeightEdge).
	var absolute: bool = false
	## The Absolute of a Grand Slam, the Worlds or an ADCC major (its own stars are an Open's).
	var major: bool = false
	var invite_only: bool = false
	var needs_qualification: bool = false
	## The IBJJF Absolute Grand Prix and its superfights: entry by CareerGrandPrix.invited.
	var by_invitation: bool = false
	## One bout on a card, with no bracket, medal or ranking points.
	var superfight: bool = false
	var rules_text: String = ""

	func playable() -> bool:
		return org in PLAYABLE_ORGS

	func is_gi() -> bool:
		## Fought in the gi (GiWear, CareerCalendar's first half of the season).
		return BoutRules.is_gi(ruleset)

	func division(profile: CafProfile) -> String:
		if absolute:
			return "ABSOLUTE"
		if org == "ADCC":
			return AdccScoring.division(profile.weight_lbs, ruleset != BoutRules.ADCC_OPEN)
		return profile.division_name()

	func absolute_kind() -> String:
		## How the Absolute of this event's day is entered (operator 13/12/2026): "arena" =
		## after the division, free, with the IBJJF staff at the warm-up; "signup" =
		## with the event's registration (ADCC Open, ADCC Worlds even after losing the
		## division); "" = none (ADCC Trials, UFC BJJ).
		if org == "IBJJF" and stars > 0 and not absolute:
			return "arena"
		if ruleset in [BoutRules.ADCC_OPEN, BoutRules.ADCC_WORLDS] and not absolute:
			return "signup"
		return ""

	func grand_slam_or_adcc() -> bool:
		return stars >= 4 or ruleset in [BoutRules.ADCC_TRIALS, BoutRules.ADCC_WORLDS]


static func events_in(year: int, month: int) -> Array[CareerEvent]:
	## In the order of the calendar; an Open weekend has its gi day first.
	var events: Array[CareerEvent] = []
	# Operator 25/12/2026: "para os eventos da IBJJF não se baterem", "o grand prix pode
	# ficar após o mundial". IBJJF dates always have a free week between them: a Grand
	# Slam is alone in its month (week 2), the other months have Open weekends in weeks 1
	# and 3, and in December the Grand Prix takes the place of the second one.
	if GRAND_SLAMS.has(month):
		events.append(_grand_slam(year, month))
	elif month == CareerGrandPrix.MONTH:
		events.append_array(_open_weekend(year, month, 1))
		events.append(_grand_prix(year, month))
		events.append(_superfight(year, month))
	else:
		events.append_array(_open_weekend(year, month, 1))
		events.append_array(_open_weekend(year, month, 3))
	events.append(_adcc_open(year, month))
	var adcc: CareerEvent = _adcc(year, month)
	if adcc != null and adcc.playable():
		events.append(adcc)
	if month % 2 == 0:
		events.append(_card(year, month))  # UFC BJJ fight night, even months
	else:
		events.append(_ufc_open(year, month))  # UFC BJJ Opens, odd months
	var ordered: Array[CareerEvent] = []
	for week: int in range(1, 5):
		ordered.append_array(events.filter(func(event: CareerEvent) -> bool: return event.week == week and event.org in ENABLED_ORGS))
	return ordered


static func art_path(event: CareerEvent) -> String:
	## Banner of an IBJJF event ("" for the other organizations).
	if event.org != "IBJJF":
		return ""
	if event.by_invitation:
		return EVENT_ART_DIR + "ibjjf_grand_prix.png"
	if event.stars >= 4:
		return EVENT_ART_DIR + str(GRAND_SLAM_ART.get(event.month, "ibjjf_open")) + ".png"
	return EVENT_ART_DIR + ("ibjjf_open_gi.png" if event.is_gi() else "ibjjf_open.png")


static func same_weekend(one: CareerEvent, other: CareerEvent) -> bool:
	## The gi day and the no-gi day of one Open: the athlete may enter both.
	## Example: same_weekend(events_in(2026, 2)[0], events_in(2026, 2)[1]) -> true
	var opens: bool = one.org == "IBJJF" and other.org == "IBJJF" and one.stars == 1 and other.stars == 1
	return opens and one.is_gi() != other.is_gi() and [one.year, one.month, one.week] == [other.year, other.month, other.week]


const ABSOLUTE_PREFIX: String = "abs-"


static func absolute_of(event: CareerEvent) -> CareerEvent:
	## The open-weight bracket the same day as `event` (operator 13/12/2026): every
	## division in one draw of 3 to 16, so weight decides bouts (WeightEdge). Example:
	## absolute_of(event).id -> "abs-ibjjfopen_2026_1"
	var copy: CareerEvent = CareerEvent.new()
	for field: String in ["org", "city", "year", "month", "week", "ruleset", "stream", "stars", "rules_text"]:
		copy.set(field, event.get(field))
	copy.id = ABSOLUTE_PREFIX + event.id
	copy.name = "%s ABSOLUTE" % event.name
	copy.fee = 0
	copy.absolute = true
	copy.variable_field = true
	copy.stars = mini(event.stars, 2) if event.org == "IBJJF" else 0
	copy.major = event.grand_slam_or_adcc()
	return copy


static func event_by_id(event_id: String) -> CareerEvent:
	if event_id.begins_with(ABSOLUTE_PREFIX):
		var base: CareerEvent = event_by_id(event_id.trim_prefix(ABSOLUTE_PREFIX))
		return absolute_of(base) if base != null else null
	## Ids are "<org>_<year>_<month>" so they can be rebuilt from the save.
	var parts: PackedStringArray = event_id.split("_")
	if parts.size() < 3:
		return null
	for event: CareerEvent in events_in(int(parts[parts.size() - 2]), int(parts[parts.size() - 1])):
		if event.id == event_id:
			return event
	return null


static func events_in_week(year: int, month: int, week: int) -> Array[CareerEvent]:
	var found: Array[CareerEvent] = []
	for event: CareerEvent in events_in(year, month):
		if event.week == week:
			found.append(event)
	return found


static func _base(prefix: String, org: String, year: int, month: int) -> CareerEvent:
	var event: CareerEvent = CareerEvent.new()
	event.id = "%s_%d_%d" % [prefix, year, month]
	event.org = org
	event.year = year
	event.month = month
	return event


const NO_GI_RULES: String = "10:00 · OPEN SCORING · HEEL HOOKS LEGAL"
const GI_RULES: String = "GI · 10:00 · OPEN SCORING · NO HEEL HOOKS"


static func _open_weekend(year: int, month: int, week: int) -> Array[CareerEvent]:
	## The gi on Saturday, the no-gi on Sunday, in the same city.
	return [_ibjjf_open(year, month, week, true), _ibjjf_open(year, month, week, false)]


static func _ibjjf_open(year: int, month: int, week: int, gi: bool) -> CareerEvent:
	## The two Opens of a month are half a year apart on the city list. Ids:
	## "ibjjfopen" and "ibjjfgiopen" in week 3, "ibjjfopen2" and "ibjjfgiopen2" in week 1.
	var second: bool = week == 1
	var event: CareerEvent = _base("ibjjf%sopen%s" % ["gi" if gi else "", "2" if second else ""], "IBJJF", year, month)
	event.city = OPEN_CITIES[(month + (5 if second else -1)) % OPEN_CITIES.size()]
	event.name = "IBJJF %s %s OPEN" % [event.city.to_upper(), "GI" if gi else "NO-GI"]
	event.week = week
	event.stars = 1
	event.fee = 150
	event.variable_field = true
	event.ruleset = BoutRules.IBJJF_GI_OPEN if gi else "ibjjf_open"
	event.rules_text = GI_RULES if gi else NO_GI_RULES
	return event


static func _grand_slam(year: int, month: int) -> CareerEvent:
	var event: CareerEvent = _base("ibjjfslam", "IBJJF", year, month)
	event.name = str(GRAND_SLAMS[month][0])
	event.city = str(GRAND_SLAMS[month][1])
	event.week = 2
	var gi: bool = month <= GI_WORLDS_MONTH
	var worlds: bool = month in [GI_WORLDS_MONTH, WORLDS_MONTH]
	event.ruleset = BoutRules.IBJJF_GI_GRAND_SLAM if gi else "ibjjf_grand_slam"
	event.stream = "flograppling"
	event.stars = 7 if worlds else 4
	event.fee = 200 if worlds else 180
	event.bracket_size = 16 if worlds else 8
	event.variable_field = true
	event.rules_text = GI_RULES if gi else NO_GI_RULES
	return event


static func _grand_prix(year: int, month: int) -> CareerEvent:
	## Eight invited athletes, open weight: quarterfinals, semifinals and the final.
	var event: CareerEvent = _base("ibjjfgp", "IBJJF", year, month)
	event.name = "IBJJF ABSOLUTE NO-GI GRAND PRIX"
	event.city = "Costa Mesa"
	event.week = CareerGrandPrix.WEEK
	event.ruleset = "ibjjf_grand_slam"
	event.stream = "flograppling"
	event.stars = 4
	event.fee = 0
	event.absolute = true
	event.major = true
	event.by_invitation = true
	event.rules_text = "8 INVITED · OPEN WEIGHT · WINNER TAKES ALL"
	return event


static func _superfight(year: int, month: int) -> CareerEvent:
	var event: CareerEvent = _grand_prix(year, month)
	event.id = "ibjjfgpsf_%d_%d" % [year, month]
	event.name = "IBJJF GRAND PRIX SUPERFIGHT"
	event.stars = 0
	event.absolute = false
	event.major = false
	event.bracket_size = 1
	event.superfight = true
	event.rules_text = "ONE BOUT · 10:00 · OPEN SCORING"
	return event


static func _ufc_open(year: int, month: int) -> CareerEvent:
	var event: CareerEvent = _base("ufcopen", "UFC BJJ", year, month)
	event.city = UFC_OPEN_CITIES[(month - 1) % UFC_OPEN_CITIES.size()]
	event.name = "UFC BJJ OPENS %s" % event.city.to_upper()
	event.week = 4
	event.ruleset = BoutRules.UFC_OPENS
	event.stream = "ufc_fight_pass"
	event.fee = 120
	event.variable_field = true
	event.rules_text = "6:00 · POINTS + NEGATIVES · FINAL: SUB ONLY + 4:00 OT"
	return event


static func _adcc_open(year: int, month: int) -> CareerEvent:
	var event: CareerEvent = _base("adccopen", "ADCC", year, month)
	event.city = OPEN_CITIES[(month - 1) % OPEN_CITIES.size()]
	event.name = "ADCC %s OPEN" % event.city.to_upper()
	event.week = 3 if GRAND_SLAMS.has(month) else 2
	event.ruleset = BoutRules.ADCC_OPEN
	event.stream = "flograppling"
	event.fee = 95
	event.variable_field = true
	event.rules_text = "6:00 (8:00 FINAL) · ONE OVERTIME IF TIED"
	return event


static func _adcc(year: int, month: int) -> CareerEvent:
	var worlds: bool = year % 2 == 0 and month == ADCC_WORLDS_MONTH
	var trials: bool = year % 2 == 1 and month in ADCC_TRIAL_MONTHS
	if not worlds and not trials:
		return null
	var event: CareerEvent = _base("adcc", "ADCC", year, month)
	event.name = "ADCC WORLD CHAMPIONSHIP" if worlds else "ADCC TRIALS"
	event.city = "Las Vegas" if worlds else OPEN_CITIES[month % OPEN_CITIES.size()]
	event.week = 4  # week 3 is the IBJJF's Open weekend in August
	event.ruleset = BoutRules.ADCC_WORLDS if worlds else BoutRules.ADCC_TRIALS
	event.stream = "flograppling"
	event.fee = 0 if worlds else 100
	event.bracket_size = 16  # the Trials too (operator 19/12/2026: "cai direto nas quartas de final")
	event.needs_qualification = worlds
	event.rules_text = (
		"10:00 + 5:00 OT · FINAL 20:00 + UP TO 2 × 10:00 OT"
		if worlds
		else "6:00 (8:00 FINAL) · GUARD PULL -1 FROM 2ND HALF"
	)
	return event


static func _card(year: int, month: int) -> CareerEvent:
	var event: CareerEvent = _base("ufccard", "UFC BJJ", year, month)
	event.name = "UFC BJJ FIGHT NIGHT %d" % (month + 10)
	event.city = "Las Vegas"
	event.week = 4
	event.ruleset = "ufc_bjj"
	event.stream = "ufc_fight_pass"
	event.fee = 0
	event.bracket_size = 1
	event.invite_only = true
	event.rules_text = "3 × 5:00 · 10-POINT MUST · BOWL ARENA"
	return event


static func month_name(month: int) -> String:
	return ["JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"][
		clampi(month, 1, 12) - 1
	]
