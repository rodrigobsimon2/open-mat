class_name CareerRelations
extends RefCounted
## The athletes of the roster deal with the player and with each other (operator
## 19/12/2026: "adicione inteligência ao roster e lutadores, faça eles interagirem entre si
## e com nosso lutador, propondo desafios, ou virando rivais ou virando amigos, isso pode
## render seminarios juntos e oportunidades, mais ou menos seguidores").
## CareerState.relations holds -100..100 per roster id: RIVAL at -40 and under, FRIEND at
## 40 and over. It moves when the two fight (by his temper, FightStyle "temper"), by what
## the player says of him in an interview and by the answers to his messages. A rival
## challenges the player to the next bracket they share (CareerState.challenge); a friend
## invites him to teach a seminar together or to a week of camp together. One message of
## an athlete every MESSAGE_EVERY_WEEKS at most, and none holds the week. Among themselves:
## a feud a month, told by FloGrappling News and settled in a bracket both are in.
## Every number is Open Mat's calibration.
## Example: CareerRelations.standing(-55) -> "RIVAL"

const KIND: String = "athlete"
const LIMIT: int = 100
const RIVAL_AT: int = -40
const FRIEND_AT: int = 40
const MESSAGE_EVERY_WEEKS: int = 3
## Followers of a bout against a declared rival, and of a challenge accepted.
const RIVAL_WIN: int = 150
const RIVAL_LOSS: int = -100
const CHALLENGE_WIN: int = 250
const CHALLENGE_LOSS: int = -150
const CHALLENGE_REFUSED: int = -60
const SEMINAR_FOLLOWERS: int = 80
## What a week of camp with a friend adds to each training block (CareerTraining).
const PARTNER_BONUS: float = 0.25
const FEUD_POINTS: int = 20
## [won by submission, won, lost] by the rival's temper.
const AFTER_BOUT: Dictionary = {"respectful": [10, 15, 15], "reserved": [0, 5, 5], "provocative": [-25, -15, -10]}


static func of(state: CareerState, id: String) -> int:
	return int(state.relations.get(id, 0))


static func move(state: CareerState, id: String, points: int) -> void:
	if not id.is_empty():
		state.relations[id] = clampi(of(state, id) + points, -LIMIT, LIMIT)


static func standing(points: int) -> String:
	## "RIVAL", "FRIEND" or "" in between.
	return "RIVAL" if points <= RIVAL_AT else ("FRIEND" if points >= FRIEND_AT else "")


static func tag(state: CareerState, id: String) -> String:
	## " · RIVAL", " · FRIEND" or "", after an athlete's name on a screen.
	var word: String = standing(of(state, id))
	return "" if word.is_empty() else " · " + LocalText.label(word)


static func athlete(state: CareerState, id: String) -> Dictionary:
	for row: Dictionary in CareerRoster.all(state):
		if str(row["id"]) == id:
			return row
	return {}


static func named(state: CareerState, name: String) -> Dictionary:
	for row: Dictionary in CareerRoster.all(state):
		if str(row["name"]) == name:
			return row
	return {}


static func after_bout(state: CareerState, rival: CareerTournament.Entrant, won: bool, method: String) -> int:
	## A bout against a roster athlete: the relation moves by his temper, and a declared
	## rival or an accepted challenge is worth followers. Returns the followers to add.
	if rival == null or rival.roster_id.is_empty():
		return 0
	var id: String = rival.roster_id
	var followers: int = 0
	if standing(of(state, id)) == "RIVAL":
		followers += RIVAL_WIN if won else RIVAL_LOSS
	if str(state.challenge.get("id", "")) == id:
		followers += CHALLENGE_WIN if won else CHALLENGE_LOSS
		state.challenge = {}
		state.post(CareerCatalog.FLO_NEWS, LocalText.message("The challenge is settled: %s %s %s.") % [state.athlete_label(), LocalText.message("beats") if won else LocalText.message("loses to"), rival.name], 0)
	var steps: Array = AFTER_BOUT.get(str(rival.style.get("temper", "reserved")), AFTER_BOUT["reserved"])
	move(state, id, int(steps[0 if won and method == "submission" else (1 if won else 2)]))
	return followers


static func apply_gesture(state: CareerState, summary: CareerResults.Summary, gesture: String) -> void:
	if not summary.gesture.is_empty():
		return
	var worth: Vector2i = gesture_worth(gesture, summary.won)
	if worth == Vector2i.ZERO:
		return
	var id := summary.roster_id
	var before := of(state, id)
	summary.gesture = gesture
	summary.gesture_fans = worth.x
	summary.followers += worth.x
	move(state, id, worth.y)
	summary.gesture_relation = of(state, id) - before


static func gesture_worth(gesture: String, won: bool) -> Vector2i:
	## Followers (x) and rapport with the opponent (y) of the one gesture after a bout;
	## ZERO for anything else. The toast says it as the button is pressed (GestureToast).
	## Example: gesture_worth("rally", true) -> Vector2i(100, -15)
	match gesture:
		"shake":
			return Vector2i(30, 20)
		"clap":
			return Vector2i(50 if won else 70, 10)
		"rally":
			return Vector2i(100 if won else 45, -15 if won else -5)
	return Vector2i.ZERO


static func spoke(state: CareerState, opponent: String, humble: bool) -> void:
	## An interview about the athlete just fought: praise warms him, a callout does not.
	move(state, str(named(state, opponent).get("id", "")), 5 if humble else -20)


static func weekly(state: CareerState) -> Dictionary:
	## The message of an athlete this week, {} for none: the worst rival challenges, the
	## best friend invites.
	if state.stamp() - state.athlete_message_stamp < MESSAGE_EVERY_WEEKS:
		return {}
	var rival: String = ""
	var friend: String = ""
	for id: String in state.relations:
		if athlete(state, id).is_empty():
			continue  # retired
		if of(state, id) <= RIVAL_AT and (rival.is_empty() or of(state, id) < of(state, rival)):
			rival = id
		if of(state, id) >= FRIEND_AT and (friend.is_empty() or of(state, id) > of(state, friend)):
			friend = id
	var invite: Dictionary = {}
	if not rival.is_empty() and state.challenge.is_empty():
		invite = _challenge(state, athlete(state, rival))
	elif not friend.is_empty():
		invite = _seminar(state, athlete(state, friend)) if state.stamp() / MESSAGE_EVERY_WEEKS % 2 == 0 else _camp(state, athlete(state, friend))
	if not invite.is_empty():
		state.athlete_message_stamp = state.stamp()
	return invite


static func _message(state: CareerState, who: Dictionary, act: String, text: String, yes: String, no: String) -> Dictionary:
	return {
		"id": "athlete_%s_%s_%d" % [act, who["id"], state.stamp()], "kind": KIND, "act": act, "athlete": who["id"], "outlet": str(who["name"]),
		"weeks_left": 2, "title": str(who["name"]), "desc": text,
		"a_label": yes, "a_followers": 0, "a_post": "", "b_label": no, "b_followers": 0, "b_post": "",
	}


static func _challenge(state: CareerState, who: Dictionary) -> Dictionary:
	var invite: Dictionary = _message(state, who, "challenge", LocalText.message("You and me, next bracket we are both in. Unless you would rather hide."), "ANY TIME", "NOT INTERESTED")
	invite["b_followers"] = CHALLENGE_REFUSED
	return invite


static func seminar_pay(state: CareerState) -> int:
	## Half the door of a seminar taught by two. Example: 2,000 followers -> 1,000 MC
	return 600 + state.followers / 5


static func _seminar(state: CareerState, who: Dictionary) -> Dictionary:
	var invite: Dictionary = _message(state, who, "seminar", LocalText.message("I am teaching a seminar at %s next month. Want to teach it with me? Your half is %s.") % [who["gym"], CareerStyle.money(seminar_pay(state))], "LET'S DO IT", "NOT THIS TIME")
	invite["a_followers"] = SEMINAR_FOLLOWERS
	invite["a_cash"] = seminar_pay(state)
	return invite


static func _camp(state: CareerState, who: Dictionary) -> Dictionary:
	return _message(state, who, "camp", LocalText.message("I am in town this week. Come train with us: good rounds for both."), "I'LL BE THERE", "NOT THIS TIME")


static func taunt(state: CareerState, rival: CareerTournament.Entrant, won: bool) -> Dictionary:
	if rival == null or rival.roster_id.is_empty():
		return {}
	var who := {"id": rival.roster_id, "name": rival.name}
	var text: String
	match standing(of(state, rival.roster_id)):
		"FRIEND":
			text = LocalText.message("You got me. Show me that setup next time we train?" if won else "That was close. Want to go over the match together at the gym?")
			var note := _message(state, who, "friend", text, "SEE YOU AT THE GYM", "REMATCH FIRST")
			note["a_followers"] = 40
			note["b_followers"] = 70
			return note
		"RIVAL":
			text = LocalText.message("Enjoy the win. Next time we meet, I am hunting the tap." if won else "Still want that rematch? Say it in front of the cameras.")
		_:
			if str(rival.style.get("temper", "")) != "provocative":
				return {}
			text = LocalText.message("Lucky day. It will not happen twice.") if won else LocalText.message("Told you. Stay in your lane.")
	var invite := _message(state, who, "taunt", text, "GOOD MATCH", "ANY TIME, ANYWHERE")
	invite["a_followers"] = 30
	invite["b_followers"] = 90
	return invite


static func answered(state: CareerState, invite: Dictionary, first: bool) -> void:
	## What an answer to an athlete does besides the followers and the pay.
	var id: String = str(invite["athlete"])
	match str(invite["act"]):
		"challenge":
			if first:
				state.challenge = {"id": id}
			move(state, id, 5 if first else -10)
		"seminar":
			move(state, id, 10 if first else -5)
		"camp":
			if first:
				state.partner_until = state.stamp()
			move(state, id, 10 if first else -5)
		"friend":
			move(state, id, 10 if first else -5)
		"taunt":
			CareerImage.speak(state, first, "" if first else str(invite["outlet"]))
			move(state, id, 10 if first else -20)


static func camp_bonus(state: CareerState) -> float:
	## Added to every training block of a week spent with a friend's team.
	return PARTNER_BONUS if state.partner_until == state.stamp() else 0.0


static func feud(state: CareerState) -> Array[Dictionary]:
	## The two athletes at odds this month: the nearest in overall of the month's
	## division, from different academies. [] when the division has no such pair.
	var names: PackedStringArray = CareerRoster.divisions()
	var rows: Array[Dictionary] = CareerRoster.in_division(names[(state.year * 12 + state.month) % names.size()], state)
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return int(a["overall"]) > int(b["overall"]) or (int(a["overall"]) == int(b["overall"]) and str(a["id"]) < str(b["id"])))
	var start: int = absi(hash("feud/%d/%d" % [state.year, state.month])) % maxi(1, rows.size() - 1)
	for offset: int in range(rows.size() - 1):
		var at: int = (start + offset) % (rows.size() - 1)
		if str(rows[at]["gym"]) != str(rows[at + 1]["gym"]):
			return [rows[at], rows[at + 1]]
	return []


static func monthly(state: CareerState) -> void:
	## The first week of a month: FloGrappling News tells the feud of the month.
	var pair: Array[Dictionary] = feud(state)
	if pair.is_empty():
		return
	state.feud = PackedStringArray([str(pair[0]["id"]), str(pair[1]["id"])])
	state.post(CareerCatalog.FLO_NEWS, LocalText.message("%s calls out %s: \"We settle it on the mat.\"") % [pair[1]["name"], pair[0]["name"]], 0)


static func settle_feud(state: CareerState, cup: CareerTournament) -> void:
	## A finished bracket with both of the month's feud in it: who went further takes
	## FEUD_POINTS on FloGrappling's ranking, and the news tells it.
	if state.feud.size() != 2:
		return
	var wins: Dictionary = {}
	var names: Dictionary = {}
	var tally: Dictionary = cup.bout_tally()
	for index: int in range(1, cup.entrants.size()):
		if cup.entrants[index].roster_id in state.feud:
			wins[cup.entrants[index].roster_id] = (tally.get(index, Vector2i.ZERO) as Vector2i).x
			names[cup.entrants[index].roster_id] = cup.entrants[index].name
	if wins.size() != 2 or wins[state.feud[0]] == wins[state.feud[1]]:
		return
	var best: String = state.feud[0] if wins[state.feud[0]] > wins[state.feud[1]] else state.feud[1]
	var other: String = state.feud[1] if best == state.feud[0] else state.feud[0]
	var log: Dictionary = state.roster_log.get_or_add(best, {"w": 0, "l": 0, "flo": 0, "ibjjf": []})
	log["flo"] = int(log["flo"]) + FEUD_POINTS
	state.post(CareerCatalog.FLO_NEWS, LocalText.message("%s goes further than %s and has the last word.") % [names[best], names[other]], 0)
	state.feud = PackedStringArray()
