class_name EventVenue
extends RefCounted
## Picks the venue of a ruleset (BoutRules.venue): the UFC BJJ bowl or the
## IBJJF convention hall, the ADCC gym and stadium, the UFC BJJ Opens floor. Example: EventVenue.install(arena, BoutRules.named("ibjjf_open"))


static func install(parent: Node3D, rules: BoutRules) -> Node3D:
	var venue: Node3D = _build(parent, rules)
	FullQualityLook.apply(parent)  # M4 picture on every arena (06/12/2026)
	return venue


static func _build(parent: Node3D, rules: BoutRules) -> Node3D:
	if rules.venue == BoutRules.VENUE_ADCC_WORLDS:
		return AdccWorldsVenue.install(parent, rules)
	if rules.venue == BoutRules.VENUE_ADCC_MAT:
		return AdccArenaVenue.install(parent, rules.event_title, DisplayServer.get_name() == "headless")
	if rules.venue == BoutRules.VENUE_UFC_OPENS:
		return UfcOpensVenue.install(parent, rules.event_title, DisplayServer.get_name() == "headless")
	if rules.venue == BoutRules.VENUE_IBJJF_MAT:
		return IbjjfArenaVenue.install(parent, rules.event_title, rules.event_art)
	return BowlArenaVenue.install(parent)
