class_name CareerImage
extends RefCounted
## The athlete's public image and what each way of talking costs (operator
## 10/12/2026: "modifique como entrevistas, trash talks e humble impactam o
## game, tem marcas que preferem trash talk e tem outras que não"). The image
## goes from -100 (villain) to 100 (respected). Prototype sizes:
## - HUMBLE moves it up HUMBLE_STEP and TRASH TALK down TRASH_STEP;
## - brands have a "tone" (CareerCatalog.SPONSORS): an answer in their tone
##   raises the deal's mood and the opposite lowers it. Each point of mood is
##   MOOD_PAY of the monthly fee (the brand's quests move the same mood and decide
##   the deal: CareerSponsorship). Past SIDE the image also decides who calls: brands
##   of the opposite tone make no offers, brands of the same tone call sooner and
##   pay more;
## - trash talk fires up the next opponent (one AI level) and bets followers on that
##   bout; it also costs TRASH_FATIGUE;
## - a villain's wins are worth more followers and the losses double; a respected
##   athlete loses half the followers of a defeat.
## Example: CareerImage.speak(state, false, "Ryan Cole")

const HUMBLE: String = "humble"
const TRASH: String = "trash"
const LIMIT: int = 100
const HUMBLE_STEP: int = 15
const TRASH_STEP: int = -20
const SIDE: int = 30
const MOOD_MAX: int = 2
const MOOD_PAY: float = 0.1
const MATCH_FOLLOWERS: float = 0.75
const MATCH_PAY: float = 1.15
const TRASH_FATIGUE: int = 4
const BACKED_UP_FOLLOWERS: int = 120
const ATE_WORDS_FOLLOWERS: int = -150
const VILLAIN_WIN: float = 1.25
const VILLAIN_LOSS: float = 2.0
const RESPECTED_LOSS: float = 0.5
const TONE_TEXT: Dictionary = {HUMBLE: "PREFERS HUMBLE ATHLETES", TRASH: "PREFERS TRASH TALKERS"}


static func tone(entry: Dictionary) -> String:
	## "humble", "trash" or "" (the brand does not mind).
	return str(entry.get("tone", ""))


static func tone_text(entry: Dictionary) -> String:
	return str(TONE_TEXT.get(tone(entry), "ANY TONE"))


static func side(state: CareerState) -> String:
	## The tone the public links to the athlete ("" between the two).
	if state.public_image >= SIDE:
		return HUMBLE
	return TRASH if state.public_image <= -SIDE else ""


static func label(state: CareerState) -> String:
	if side(state) == HUMBLE:
		return "RESPECTED"
	if side(state) == TRASH:
		return "VILLAIN"
	if absi(state.public_image) < HUMBLE_STEP:
		return "NEUTRAL"
	return "HUMBLE" if state.public_image > 0 else "OUTSPOKEN"


static func image_text(state: CareerState) -> String:
	## "PUBLIC IMAGE: VILLAIN (-45)"
	return LocalText.message("PUBLIC IMAGE: %s (%s)") % [LocalText.message(label(state)), CareerStyle.signed(state.public_image)]


static func accepts(state: CareerState, entry: Dictionary) -> bool:
	## A brand never approaches an athlete known for the opposite tone.
	var known: String = side(state)
	return known.is_empty() or tone(entry).is_empty() or known == tone(entry)


static func fits(state: CareerState, entry: Dictionary) -> bool:
	return not tone(entry).is_empty() and side(state) == tone(entry)


static func followers_needed(state: CareerState, entry: Dictionary) -> int:
	var needed: int = int(entry.get("followers_min", 0))
	return roundi(needed * MATCH_FOLLOWERS) if fits(state, entry) else needed


static func offer_factor(state: CareerState, entry: Dictionary) -> float:
	return MATCH_PAY if fits(state, entry) else 1.0


static func mood(deal: Dictionary) -> int:
	return clampi(int(deal.get("mood", 0)), -MOOD_MAX, MOOD_MAX)


static func pay_factor(deal: Dictionary) -> float:
	## Example: pay_factor({"mood": -2}) -> 0.8
	return 1.0 + MOOD_PAY * mood(deal)


static func mood_text(deal: Dictionary) -> String:
	## "HAPPY (+10% PAY)"
	var value: int = mood(deal)
	if value == 0:
		return LocalText.message("NEUTRAL")
	var pay: String = CareerStyle.signed(roundi(MOOD_PAY * 100.0 * value))
	return LocalText.message("HAPPY (%s%% PAY)" if value > 0 else "UNHAPPY (%s%% PAY)") % pay


static func image_step(humble: bool, echo: bool = false) -> int:
	## What one answer moves the image; half when it repeats what he already said
	## elsewhere (CareerSocial after the interview). Example: image_step(false, true) -> -10
	var step: int = HUMBLE_STEP if humble else TRASH_STEP
	@warning_ignore("integer_division")
	return step / 2 if echo else step


static func speak(state: CareerState, humble: bool, rival: String = "", echo: bool = false) -> void:
	## A public answer: image, every signed brand, and the bet on the next bout. An `echo`
	## moves the image by half and the brands, who already heard it, not at all.
	state.public_image = clampi(state.public_image + image_step(humble, echo), -LIMIT, LIMIT)
	for sponsor_id: String in state.sponsors:
		_react(state.sponsors[sponsor_id], "" if echo else tone(CareerCatalog.sponsor(sponsor_id)), humble)
	if humble:
		return
	state.rival_name = rival
	state.callout = rival
	state.monthly_fatigue += TRASH_FATIGUE


static func _react(deal: Dictionary, brand_tone: String, humble: bool) -> void:
	if brand_tone.is_empty():
		return
	if (brand_tone == HUMBLE) == humble:
		deal["mood"] = mini(mood(deal) + 1, MOOD_MAX)
		return
	deal["mood"] = maxi(mood(deal) - 1, -MOOD_MAX)


static func settle_callout(state: CareerState, won: bool) -> int:
	## The first bout after trash talk pays or collects the bet (0 = no bet).
	if state.callout.is_empty():
		return 0
	state.callout = ""
	return BACKED_UP_FOLLOWERS if won else ATE_WORDS_FOLLOWERS


static func bout_factor(state: CareerState, won: bool) -> float:
	match side(state):
		TRASH:
			return VILLAIN_WIN if won else VILLAIN_LOSS
		HUMBLE:
			return 1.0 if won else RESPECTED_LOSS
	return 1.0


static func consequences(state: CareerState, humble: bool) -> PackedStringArray:
	## What the answer does, shown before the athlete picks it.
	var lines: PackedStringArray = []
	lines.append(LocalText.message("Public image %s") % CareerStyle.signed(HUMBLE_STEP if humble else TRASH_STEP))
	var liked: PackedStringArray = brands(state, HUMBLE if humble else TRASH)
	var disliked: PackedStringArray = brands(state, TRASH if humble else HUMBLE)
	if not liked.is_empty():
		lines.append(LocalText.message("Pleases %s") % ", ".join(liked))
	if not disliked.is_empty():
		lines.append(LocalText.message("Upsets %s") % ", ".join(disliked))
	if not humble:
		lines.append(LocalText.message("Next bout: opponent fired up, win %s followers, loss %d followers") % [CareerStyle.signed(BACKED_UP_FOLLOWERS), ATE_WORDS_FOLLOWERS])
	return lines


static func brands(state: CareerState, wanted: String) -> PackedStringArray:
	## Signed brands of a tone, by name.
	var names: PackedStringArray = []
	for sponsor_id: String in state.sponsors:
		var entry: Dictionary = CareerCatalog.sponsor(sponsor_id)
		if tone(entry) == wanted:
			names.append(str(entry["name"]))
	return names
