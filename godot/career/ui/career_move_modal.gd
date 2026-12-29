class_name CareerMoveModal
extends CareerModal
## STORE > MOVES > purchase card: the technique, where it starts, the command it goes on, what it
## replaces, the ratings it asks for and the Mat Coins left. ✕ BUY & USE, ○ BACK.
## Example: hub.open_modal(CareerMoveModal.create(hub, MoveCatalog.item("kani_basami")))

const WIDTH: float = 980.0

var row: Dictionary
var buy_button: Button


static func create(owner_hub: CareerHub, item: Dictionary) -> CareerMoveModal:
	var modal: CareerMoveModal = CareerMoveModal.new()
	modal.row = item
	modal.setup(owner_hub, str(item["title"]), WIDTH, CareerFifa.RED)
	return modal


func build() -> void:
	var state: CareerState = hub.session.state
	var line: HBoxContainer = CareerStyle.hbox(24)
	body.add_child(line)
	var picture: TextureRect = TextureRect.new()
	picture.texture = CareerMovesShelf.still(row)
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	picture.custom_minimum_size = Vector2(380.0, 285.0)
	line.add_child(picture)
	var facts: VBoxContainer = CareerStyle.vbox(8)
	line.add_child(facts)
	for fact: PackedStringArray in facts_of(hub.session, row):
		facts.add_child(_fact(fact))
	var why_not: String = block_reason(hub.session, row)
	if why_not != "":
		UiAudio.cue(UiAudio.Cue.LOCKED)
		body.add_child(CareerFifa.text(why_not, 19, CareerStyle.ALERT, true))
		body.add_child(CareerFifa.pad_prompt(["○ BACK"], 17))
		return
	buy_button = CareerFifa.option("✕  BUY & USE", CareerStyle.BLUE, 440.0)
	buy_button.pressed.connect(_buy)
	body.add_child(buy_button)
	body.add_child(CareerFifa.pad_prompt(["✕ BUY & USE", "○ BACK"], 17))


static func _fact(fact: PackedStringArray) -> HBoxContainer:
	var line: HBoxContainer = CareerStyle.hbox(12)
	var caption: Label = CareerFifa.text(fact[0], 17, CareerStyle.MUTED, true)
	caption.custom_minimum_size = Vector2(150.0, 0.0)
	line.add_child(caption)
	if PadGlyphs.has_token(fact[1]):
		line.add_child(CareerFifa.glyph_text(fact[1], 20, CareerStyle.TEXT))
	else:
		line.add_child(CareerFifa.wrap(fact[1], 19, CareerStyle.TEXT, 340.0))
	return line


static func facts_of(session: CareerSession, item: Dictionary) -> Array[PackedStringArray]:
	## [caption, value] lines of the purchase card.
	var price: int = int(item["price"])
	return [
		PackedStringArray(["STARTS FROM", CareerMovesShelf.where(item)]),
		PackedStringArray(["COMMAND", str(item["input"])]),
		PackedStringArray(["TAKES THE PLACE OF", replaces(item)]),
		PackedStringArray(["ASKS FOR", CareerMovesShelf.needs_text(item)]),
		PackedStringArray(["YOU HAVE", _has_text(session.profile, item)]),
		PackedStringArray(["PRICE", CareerStyle.money(price)]),
		PackedStringArray(["MAT COINS AFTER", CareerStyle.money(session.state.cash - price)]),
	]


static func replaces(item: Dictionary) -> String:
	## The basic move of the same command; a special has the R1 command to itself.
	if item["special"]:
		return LocalText.message("Nothing: R1 is only for specials")
	return LocalText.message(
		(MoveCatalog.commands(item["state"], item["role"])[item["input"]][0] as MoveOption).title
	)


static func _has_text(profile: CafProfile, item: Dictionary) -> String:
	var ratings: Dictionary = profile.ratings()
	var parts: PackedStringArray = []
	for rating: String in item["needs"]:
		parts.append("%s %d" % [CafBuildView.rating_title(rating), int(ratings.get(rating, 0))])
	return " · ".join(parts)


static func block_reason(session: CareerSession, item: Dictionary) -> String:
	## Why he cannot buy it, "" when he can. The ratings come first: money is earned sooner.
	var lacks: Dictionary = CareerMoves.missing(session.profile, item)
	if not lacks.is_empty():
		var parts: PackedStringArray = []
		for rating: String in lacks:
			parts.append("%s %d" % [CafBuildView.rating_title(rating), int(lacks[rating])])
		return LocalText.message("YOUR ATHLETE NEEDS %s") % " · ".join(parts)
	var short: int = int(item["price"]) - session.state.cash
	return (
		LocalText.message("NOT ENOUGH MAT COINS: %s SHORT") % CareerStyle.money(short)
		if short > 0
		else ""
	)


func focus_default() -> void:
	if buy_button != null:
		buy_button.grab_focus()
	else:
		super.focus_default()


func _buy() -> void:
	if not CareerMoves.buy(hub.session.state, hub.session.profile, str(row["id"])):
		UiAudio.cue(UiAudio.Cue.LOCKED)
		return
	UiAudio.cue(UiAudio.Cue.CONFIRM)
	hub.session.save()
	close()
