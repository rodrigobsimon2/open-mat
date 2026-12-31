class_name CareerSponsorMerit
extends RefCounted
## What a brand wants to see before it writes (operator 15/12/2026: "dificulte mais pra
## conseguir um patrocinio, não podemos ganhar um logo de cara"). Followers alone opened the
## first deal after one good Open. Now each kind of brand also asks for a record: events
## fought, wins and podiums, and a global brand for a gold at a big event
## (CareerUfcInvite.has_qualifying_gold). Since 19/12/2026 the athlete signs a brand whose
## marks he meets himself, in ENDORSEMENTS & DEALS (CareerSponsorship.can_sign). The sizes
## are calibration, not from the spec. Deals already signed and their renewals are not touched.
## Example: CareerSponsorMerit.met(state, CareerCatalog.sponsor("tatami"))

const TOP_FOLLOWERS: int = 10000
## By CareerCatalog "tier": 1 starter (Open Mat, no record asked), 2 regional, 3 global.
const MARKS: Dictionary = {
	1: {"events": 0, "wins": 0, "podiums": 0, "gold": false},
	2: {"events": 8, "wins": 15, "podiums": 3, "gold": false},
	3: {"events": 20, "wins": 40, "podiums": 8, "gold": true},
}


static func met(state: CareerState, entry: Dictionary) -> bool:
	## The record and the followers this brand asks for.
	return record_met(state, int(entry["tier"])) and state.followers >= CareerImage.followers_needed(state, entry)


static func record_met(state: CareerState, tier: int) -> bool:
	var marks: Dictionary = MARKS[tier]
	return (
		state.fought_events.size() >= int(marks["events"])
		and wins(state) >= int(marks["wins"])
		and podiums(state) >= int(marks["podiums"])
		and (not marks["gold"] or CareerUfcInvite.has_qualifying_gold(state))
	)


static func wins(state: CareerState) -> int:
	return state.bout_results.filter(func(bout: Dictionary) -> bool: return bool(bout.get("won", false))).size()


static func podiums(state: CareerState) -> int:
	## The bout that closes an event carries its placement (CareerResults).
	return state.bout_results.filter(func(bout: Dictionary) -> bool: return int(bout.get("placement", 0)) in [1, 2, 3]).size()


static func lowest_followers(state: CareerState, tier: int) -> int:
	## Followers the easiest brand of that kind asks for, among those this athlete suits.
	var lowest: int = TOP_FOLLOWERS
	for entry: Dictionary in CareerCatalog.SPONSORS:
		if int(entry["tier"]) == tier and CareerImage.accepts(state, entry):
			lowest = mini(lowest, CareerImage.followers_needed(state, entry))
	return lowest


static func next_tier(state: CareerState) -> int:
	## The first kind of brand that does not write yet, 0 when every kind does.
	for tier: int in MARKS:
		if not record_met(state, tier) or state.followers < lowest_followers(state, tier):
			return tier
	return 0


static func progress_text(state: CareerState, tier: int) -> String:
	## "8 EVENTS (2) · 15 WINS (5) · 3 PODIUMS (0) · 1500 FOLLOWERS (450)": target, then current.
	var marks: Dictionary = MARKS[tier]
	var text: String = LocalText.message("%d EVENTS (%d) · %d WINS (%d) · %d PODIUMS (%d) · %d FOLLOWERS (%d)") % [
		marks["events"], state.fought_events.size(), marks["wins"], wins(state),
		marks["podiums"], podiums(state), lowest_followers(state, tier), state.followers,
	]
	if marks["gold"] and not CareerUfcInvite.has_qualifying_gold(state):
		text += LocalText.message(" · GOLD AT UFC BJJ OPEN, IBJJF GRAND SLAM OR ADCC TRIALS/WORLDS")
	return text


static func tier(state: CareerState) -> int:
	## The athlete's own tier on ENDORSEMENTS & DEALS: 1 PROSPECT, 2 REGIONAL, 3 GLOBAL
	## (the highest kind of brand that already writes to him).
	var reached: int = next_tier(state)
	return MARKS.keys().max() if reached == 0 else reached - 1


static func tier_name(level: int) -> String:
	## tier_name(1) -> "PROSPECT"; 2 and 3 are the brands' own names without "BRAND".
	return "PROSPECT" if level <= 1 else str(CareerSponsorship.TIERS[level]["name"]).trim_suffix(" BRAND")


static func record_asks(state: CareerState, level: int, followers: int) -> Array[Dictionary]:
	## What a kind of brand wants to see, one row a mark: {"label", "have", "need", "met"};
	## the gold row has no figures. Example: record_asks(state, 3, 6000)[1] ->
	## {"label": "WINS", "have": 21, "need": 40, "met": false}
	var marks: Dictionary = MARKS[level]
	var rows: Array[Dictionary] = [
		_ask("EVENTS", state.fought_events.size(), int(marks["events"])),
		_ask("WINS", wins(state), int(marks["wins"])),
		_ask("PODIUMS", podiums(state), int(marks["podiums"])),
		_ask("FOLLOWERS", state.followers, followers),
	]
	rows = rows.filter(func(row: Dictionary) -> bool: return int(row["need"]) > 0)
	if marks["gold"]:
		rows.append({"label": "GOLD AT A MAJOR EVENT", "have": -1, "need": -1, "met": CareerUfcInvite.has_qualifying_gold(state)})
	return rows


static func asks(state: CareerState, entry: Dictionary) -> Array[Dictionary]:
	## Everything one brand asks before it writes: its kind's record, its own followers
	## and the tone it likes.
	var rows: Array[Dictionary] = record_asks(state, int(entry["tier"]), CareerImage.followers_needed(state, entry))
	rows.append({"label": "TONE", "text": CareerImage.tone_text(entry), "have": -1, "need": -1, "met": CareerImage.accepts(state, entry)})
	return rows


static func met_count(rows: Array[Dictionary]) -> int:
	return rows.filter(func(row: Dictionary) -> bool: return bool(row["met"])).size()


static func _ask(label: String, have: int, need: int) -> Dictionary:
	return {"label": label, "have": have, "need": need, "met": have >= need}
