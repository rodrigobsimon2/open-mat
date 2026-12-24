class_name CareerSocial
extends RefCounted
## The athlete's own post after an event, in the career menu (operator 24/12/2026: "não
## tem que ter entrevista push press no menu da carreira, vamos substituir isso para
## postagem nas redes sociais [...] com suas penalidades e consequências"). The Push Press
## interview stays at the reporter, in the arena, with a medal.
## Three posts, one per event, or none:
## - THANKS: a few followers, the image up, the man just fought a little closer;
## - CALLOUT: twice the bout's followers after a win, followers lost after a defeat, the
##   image down, the man further away and the next opponent fired up (CareerImage.speak);
## - BRAND (with a deal signed): fewer followers and one step of trust from the brand
##   that trusts him least, once a month.
## After the interview at the arena the post moves the image by half, and the brands, who
## heard it there, do not react twice. Sizes are prototype calibration.
## Example: CareerSocial.publish(state, summary, CareerSocial.THANKS)

const OUTLET: String = "MATFEED"
const THANKS: String = "thanks"
const CALLOUT: String = "callout"
const BRAND: String = "brand"
const THANKS_FOLLOWERS: int = 40
const CALLOUT_MIN: int = 120
const CALLOUT_LOSS: int = -100
const BRAND_FOLLOWERS: int = 20
const TITLES: Dictionary = {THANKS: "THANK THE TEAM", CALLOUT: "CALL HIM OUT", BRAND: "TAG THE SPONSOR"}


static func kinds(state: CareerState) -> PackedStringArray:
	## The posts on offer: the brand one only with a brand left to tag this month.
	return [THANKS, CALLOUT] if brand(state).is_empty() else [THANKS, CALLOUT, BRAND]


static func brand(state: CareerState) -> String:
	## The signed brand a post would tag ("" for none, or with one tagged this month).
	var pick: String = ""
	for id: String in state.sponsors:
		if int(state.sponsors[id].get("post_month", -1)) == _month(state):
			return ""
		if pick.is_empty() or CareerImage.mood(state.sponsors[id]) < CareerImage.mood(state.sponsors[pick]):
			pick = id
	return pick


static func _month(state: CareerState) -> int:
	return state.year * 12 + state.month


static func followers(summary: CareerResults.Summary, kind: String) -> int:
	## Example: followers(lost_bout, CareerSocial.CALLOUT) -> -100
	match kind:
		CALLOUT:
			return maxi(CALLOUT_MIN, absi(summary.followers) * 2) if summary.won else CALLOUT_LOSS
		BRAND:
			return BRAND_FOLLOWERS
	return THANKS_FOLLOWERS


static func consequences(state: CareerState, summary: CareerResults.Summary, kind: String) -> PackedStringArray:
	## What the post does, shown before the athlete picks it.
	var lines: PackedStringArray = [LocalText.message("%s followers") % CareerStyle.signed(followers(summary, kind))]
	if kind == BRAND:
		lines.append(LocalText.message("%s trusts you more") % _brand_name(state))
		return lines
	var humble: bool = kind == THANKS
	var echo: bool = not summary.interview_posted.is_empty()
	lines.append(LocalText.message("Public image %s") % CareerStyle.signed(CareerImage.image_step(humble, echo)))
	if not echo:
		_brand_lines(lines, state, humble)
	if not summary.roster_id.is_empty():
		lines.append(LocalText.message("%s closer" if humble else "%s further away") % summary.opponent)
	if not humble:
		lines.append(LocalText.message("Next bout: opponent fired up, win %s followers, loss %d followers") % [CareerStyle.signed(CareerImage.BACKED_UP_FOLLOWERS), CareerImage.ATE_WORDS_FOLLOWERS])
	return lines


static func _brand_lines(lines: PackedStringArray, state: CareerState, humble: bool) -> void:
	var liked: PackedStringArray = CareerImage.brands(state, CareerImage.HUMBLE if humble else CareerImage.TRASH)
	var disliked: PackedStringArray = CareerImage.brands(state, CareerImage.TRASH if humble else CareerImage.HUMBLE)
	if not liked.is_empty():
		lines.append(LocalText.message("Pleases %s") % ", ".join(liked))
	if not disliked.is_empty():
		lines.append(LocalText.message("Upsets %s") % ", ".join(disliked))


static func _brand_name(state: CareerState) -> String:
	return str(CareerCatalog.sponsor(brand(state)).get("name", brand(state)))


static func publish(state: CareerState, summary: CareerResults.Summary, kind: String) -> String:
	## Posts it: followers, image, brands and the relation move, and the text stays in the
	## athlete's own conversation, already read. Returns the text.
	var gain: int = followers(summary, kind)
	var text: String = _text(state, summary, kind)
	if kind == BRAND:
		var deal: Dictionary = state.sponsors[brand(state)]
		deal["post_month"] = _month(state)
		deal["mood"] = mini(CareerImage.mood(deal) + 1, CareerImage.MOOD_MAX)
	else:
		CareerImage.speak(state, kind == THANKS, summary.opponent, not summary.interview_posted.is_empty())
		CareerRelations.spoke(state, summary.opponent, kind == THANKS)
	state.followers = maxi(0, state.followers + gain)
	state.post(OUTLET, text, gain, {"read": true})
	summary.social_posted = text
	return text


static func _text(state: CareerState, summary: CareerResults.Summary, kind: String) -> String:
	match kind:
		BRAND:
			return LocalText.message("%s thanks %s for being in his corner.") % [state.athlete_label(), _brand_name(state)]
		CALLOUT:
			var line: String = "\"%s, you know where to find me.\" %s wants it again." if summary.won else "%s says %s got lucky and asks for the rematch."
			return LocalText.message(line) % ([summary.opponent, state.athlete_label()] if summary.won else [state.athlete_label(), summary.opponent])
	return LocalText.message("%s thanks the team and %s for the battle.") % [state.athlete_label(), summary.opponent]
