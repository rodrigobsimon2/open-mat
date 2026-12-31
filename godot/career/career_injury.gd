class_name CareerInjury
extends RefCounted
## The athlete's injuries (operator 30/12/2026: "Adicione lesões, é um esporte que a nivel
## profissional acarreta lesões lembre-se disso"). One at a time: a part of the body, a
## grade and the weeks left, kept in CareerState.injury.
## - A bout hurts now and then, a lost submission far more, and on the part attacked. The
##   sparring of the camp hurts too, the more so the more tired the athlete is, and
##   overtraining always ends in one.
## - Hurt, he starts the bout with less stamina and the training pays half (MODERATE), or is
##   out of competition and sparring until it heals (SERIOUS): the entries inside that
##   time are given back.
## - Weeks heal it, PHYSIO takes one more off, and the clinic halves what is left, for its
##   price (CareerInjuryModal). Fighting hurt can make it worse.
## The rivals' injuries are in CareerLayoffs.
## Sources of the rates: No-Gi Worlds 2009, 24.9 joint injuries per 1000 match
## participations, elbow and knee 7.5 each (Kreiswirth 2014, J Athl Train 49:89);
## professionals of Brazil, 74% in training, knee 32.6%, shoulder 11.2%, elbow 8.4%
## (UTS, hdl 10453/166268). The shares of the other parts, the grades, the weeks and the
## prices are Open Mat's calibration.
## Example: CareerInjury.strike(state, "knee", SERIOUS); CareerInjury.out_weeks(state) -> 14

const MINOR: int = 0
const MODERATE: int = 1
const SERIOUS: int = 2
const GRADES: PackedStringArray = ["MINOR INJURY", "MODERATE INJURY", "SERIOUS INJURY"]
const NAMES: Dictionary = {
	"knee": "KNEE", "shoulder": "SHOULDER", "elbow": "ELBOW", "ankle": "ANKLE",
	"ribs": "RIBS", "hand": "HAND", "neck": "NECK", "back": "LOWER BACK",
}
const IN_TRAINING: Dictionary = {"knee": 33, "shoulder": 11, "elbow": 8, "ankle": 8, "ribs": 10, "hand": 10, "neck": 10, "back": 10}
const IN_BOUT: Dictionary = {"knee": 30, "elbow": 30, "shoulder": 12, "ankle": 10, "ribs": 8, "hand": 5, "neck": 5}
## What a lost submission attacks, by the kind BoutStats keeps.
const BY_SUBMISSION: Dictionary = {
	RouteTags.SUB_ARM: {"elbow": 65, "shoulder": 35}, RouteTags.SUB_LEG: {"knee": 65, "ankle": 35},
	RouteTags.SUB_CHOKE: {"neck": 80, "ribs": 20},
}
## Only these take an athlete out for months.
const CAN_BE_SERIOUS: PackedStringArray = ["knee", "shoulder", "elbow", "ankle"]
const BOUT_RISK: float = 0.025
const TAPPED_RISK: float = 0.12
const SPARRING_RISK: float = 0.008
const OTHER_TRAINING_RISK: float = 0.0015
## Times the training risk at 50 and at 80 of fatigue (the steps of CareerWeek.fatigue_factor).
const TIRED_FACTORS: PackedFloat32Array = [1.0, 2.0, 4.0]
## How often each grade happens, and the weeks it lasts, shortest and longest.
const GRADE_SHARES: PackedInt32Array = [60, 30, 10]
const WEEKS: Array[Vector2i] = [Vector2i(1, 2), Vector2i(3, 6), Vector2i(10, 20)]
const OVERUSE_WEEKS: int = 2
const CEILING_LOSS: PackedFloat32Array = [0.1, 0.2, 0.3]
const WORSE_RISK: PackedFloat32Array = [0.08, 0.15, 0.0]
const CLINIC_PRICE: PackedInt32Array = [0, 400, 1500]
const TRAINING_SHARE: float = 0.5


static func grade(state: CareerState) -> int:
	## -1 when healthy.
	return int(state.injury.get("grade", -1))


static func weeks(state: CareerState) -> int:
	return int(state.injury.get("weeks", 0))


static func out_weeks(state: CareerState) -> int:
	## Weeks he cannot compete nor spar for (0 = he can). Example: out_weeks(state) -> 14
	return weeks(state) if grade(state) == SERIOUS else 0


static func ceiling_loss(state: CareerState) -> float:
	return CEILING_LOSS[grade(state)] if state.injured else 0.0


static func training_share(state: CareerState) -> float:
	return TRAINING_SHARE if grade(state) >= MODERATE else 1.0


static func title(state: CareerState) -> String:
	## Example: title(state) -> "KNEE · 14 WEEKS"
	return "%s · %s" % [LocalText.message(str(NAMES[state.injury["part"]])), LocalText.weeks(weeks(state))]


static func strike(state: CareerState, part: String, level: int, lasts: int = 0) -> void:
	## A new injury, or the same one made worse. SERIOUS gives back what it makes him miss.
	var span: Vector2i = WEEKS[level]
	var drawn: int = lasts if lasts > 0 else span.x + int(_draw(state, "weeks") * float(span.y - span.x + 1))
	state.injury = {"part": part, "grade": level, "weeks": mini(drawn, maxi(span.y, lasts)), "seen": false}
	if level == SERIOUS:
		_withdraw(state)


static func overuse(state: CareerState) -> void:
	## Overtraining: a minor one, always (CareerWeek, MAX_FATIGUE). Nothing over another.
	if not state.injured:
		strike(state, _part(IN_TRAINING, _draw(state, "overuse")), MINOR, OVERUSE_WEEKS)


static func treat(state: CareerState) -> void:
	## A PHYSIO block: a week less.
	_shorten(state, 1)


static func week_passed(state: CareerState) -> void:
	_shorten(state, 1)


static func _shorten(state: CareerState, by: int) -> void:
	if not state.injured:
		return
	state.injury["weeks"] = weeks(state) - by
	if weeks(state) <= 0:
		state.injury = {}


static func clinic_price(state: CareerState) -> int:
	## 0 = the clinic has nothing to add to rest and physio.
	return CLINIC_PRICE[grade(state)] if state.injured and not bool(state.injury.get("clinic", false)) else 0


static func clinic_weeks(state: CareerState) -> int:
	return ceili(weeks(state) * 0.5)


static func go_to_clinic(state: CareerState) -> bool:
	var price: int = clinic_price(state)
	if price <= 0 or state.cash < price:
		return false
	state.cash -= price
	state.injury["weeks"] = clinic_weeks(state)
	state.injury["clinic"] = true
	return true


static func training_risk(blocks: PackedStringArray, fatigue: int) -> float:
	## Chance that a week of those blocks hurts. Example: two sparrings when rested -> 0.016
	var risk: float = 0.0
	for block: String in blocks:
		if block.get_slice(CareerTraining.CHOICE_MARK, 0) == "sparring":
			risk += SPARRING_RISK
		elif CareerCondition.is_training(block):
			risk += OTHER_TRAINING_RISK
	return risk * TIRED_FACTORS[int(fatigue >= 50) + int(fatigue >= CareerWeek.INJURY_FATIGUE)]


static func after_training(state: CareerState, blocks: PackedStringArray, fatigue: int) -> void:
	if not state.injured and _draw(state, "camp") < training_risk(blocks, fatigue):
		_hurt(state, IN_TRAINING)


static func bout_risk(state: CareerState) -> float:
	## Chance per bout of a new injury, or of making the one he has worse.
	return WORSE_RISK[grade(state)] if state.injured else BOUT_RISK


static func after_event(state: CareerState, bouts: Array[Dictionary]) -> void:
	## The day is over and the body cools down: one draw per bout fought.
	## `bouts`: rows of CareerState.bout_results ("tapped" = the kind of submission lost to).
	for index: int in range(bouts.size()):
		var tapped: String = str(bouts[index].get("tapped", ""))
		var chance: float = _draw(state, "bout/%d" % index)
		if str(bouts[index].get("method", "")) == "forfeit":
			continue
		if state.injured:
			if chance < bout_risk(state):
				_worsen(state)
				return
		elif chance < BOUT_RISK + (TAPPED_RISK if BY_SUBMISSION.has(tapped) else 0.0):
			_hurt(state, BY_SUBMISSION.get(tapped, IN_BOUT))
			return


static func _hurt(state: CareerState, parts: Dictionary) -> void:
	var part: String = _part(parts, _draw(state, "part"))
	var level: int = _pick(GRADE_SHARES, _draw(state, "grade"))
	strike(state, part, level if part in CAN_BE_SERIOUS else mini(level, MODERATE))


static func _worsen(state: CareerState) -> void:
	var part: String = str(state.injury["part"])
	var top: int = SERIOUS if part in CAN_BE_SERIOUS else MODERATE
	strike(state, part, mini(grade(state) + 1, top))


static func _withdraw(state: CareerState) -> void:
	## Out of every event he would not be back for, the sparring of the week and the card.
	var back: int = state.stamp() + weeks(state)
	for id: String in state.registrations.keys():
		var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(id)
		if event == null or id in state.fought_events or CareerSession._week_index(event) < state.stamp() or CareerSession._week_index(event) >= back:
			continue
		state.cash += CareerSession.paid_fee(state, event)
		state.registrations.erase(id)
		state.absolute_entries = _without(state.absolute_entries, id)
		state.ufc_invites = _without(state.ufc_invites, id)
	for slot: int in range(state.slots.size()):
		if state.slots[slot].get_slice(CareerTraining.CHOICE_MARK, 0) == "sparring":
			state.slots[slot] = ""


static func _without(ids: PackedStringArray, id: String) -> PackedStringArray:
	return PackedStringArray(Array(ids).filter(func(other: String) -> bool: return other != id))


static func _part(parts: Dictionary, drawn: float) -> String:
	return str(parts.keys()[_pick(PackedInt32Array(parts.values()), drawn)])


static func _pick(shares: PackedInt32Array, drawn: float) -> int:
	var total: int = 0
	for share: int in shares:
		total += share
	var left: float = drawn * total
	for index: int in range(shares.size()):
		left -= shares[index]
		if left < 0.0:
			return index
	return shares.size() - 1


static func _draw(state: CareerState, what: String) -> float:
	## 0..1 from the career itself: loading the save again does not change the luck.
	return float(hash([state.athlete, state.stamp(), state.followers, what]) % 100000) / 100000.0
