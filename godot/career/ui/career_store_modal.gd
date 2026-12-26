class_name CareerStoreModal
extends CareerModal
## STORE > purchase card: the garment, its list price, the sponsor discount of
## the brand (deal level), what the athlete pays and the cash left.
## ✕ BUY & WEAR, □ BUY (keeps the current kit on), ○ BACK.
## Example: hub.open_modal(CareerStoreModal.create(hub, CareerStore.item("trunks/kingz_slide")))

const WIDTH: float = 980.0

var entry: Dictionary
var buy_button: Button


static func create(owner_hub: CareerHub, item: Dictionary) -> CareerStoreModal:
	var modal: CareerStoreModal = CareerStoreModal.new()
	modal.entry = item
	modal.setup(owner_hub, str(item["name"]), WIDTH, CareerFifa.RED, CareerStoreTab.PHOTO, Vector2(0.5, 0.62))
	return modal


func build() -> void:
	var state: CareerState = hub.session.state
	var row: HBoxContainer = CareerStyle.hbox(24)
	body.add_child(row)
	var plate: PanelContainer = CareerFifa.box(Vector2(300.0, 300.0), UiTokens.INK)
	var picture: TextureRect = TextureRect.new()
	picture.texture = CareerStyle.cached_texture(str(entry["thumb"]))
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	picture.custom_minimum_size = Vector2(280.0, 280.0)
	plate.add_child(picture)
	row.add_child(plate)
	var facts: VBoxContainer = CareerStyle.vbox(8)
	row.add_child(facts)
	facts.add_child(CareerStyle.sponsor_mark(str(entry["brand"]), Vector2(180.0, 60.0)))
	for line: PackedStringArray in rows(state, entry):
		var fact: HBoxContainer = CareerStyle.hbox(12)
		var caption: Label = CareerFifa.text(line[0], 17, CareerStyle.MUTED, true)
		caption.custom_minimum_size = Vector2(130.0, 0.0)
		fact.add_child(caption)
		fact.add_child(CareerFifa.wrap(line[1], 19, CareerStyle.TEXT, 460.0))
		facts.add_child(fact)
	var affordable: bool = CareerStore.can_buy(state, entry)
	if not affordable:
		UiAudio.cue(UiAudio.Cue.LOCKED)
		body.add_child(CareerFifa.text(LocalText.message("NOT ENOUGH MAT COINS: %s SHORT") % CareerStyle.money(CareerStore.price(state, entry) - state.cash), 19, CareerStyle.ALERT, true))
	var answers: HBoxContainer = CareerStyle.hbox(16)
	buy_button = CareerFifa.option("✕  BUY & WEAR", CareerStyle.BLUE, 440.0)
	buy_button.disabled = not affordable
	buy_button.pressed.connect(_buy.bind(true))
	answers.add_child(buy_button)
	var only: Button = CareerFifa.option("□  BUY", CareerStyle.FOCUS, 440.0)
	only.disabled = not affordable
	only.pressed.connect(_buy.bind(false))
	answers.add_child(only)
	body.add_child(answers)
	body.add_child(CareerFifa.pad_prompt(["✕ BUY & WEAR", "□ BUY", "○ BACK"], 17))


static func rows(state: CareerState, item: Dictionary) -> Array[PackedStringArray]:
	## [caption, value] lines of the purchase card.
	var level: int = CareerSponsorship.level(state, str(item["brand"]))
	var sponsor: String = LocalText.message("NO DEAL WITH %s · FULL PRICE") % CareerStore.brand_name(str(item["brand"]))
	if level > 0:
		var off: int = roundi(CareerStore.discount(state, item) * 100.0)
		sponsor = LocalText.message("SPONSOR LVL %d · %s") % [level, "FREE" if off >= 100 else "-%d%%" % off]
	var pay: int = CareerStore.price(state, item)
	return [
		PackedStringArray(["TYPE", str(item["type"]) + (" · SHORT SLEEVE" if bool(item["short"]) else "")]),
		PackedStringArray(["LIST PRICE", CareerStyle.money(int(item["price"]))]),
		PackedStringArray(["SPONSOR", sponsor]),
		PackedStringArray(["YOU PAY", "FREE" if pay == 0 else CareerStyle.money(pay)]),
		PackedStringArray(["MAT COINS AFTER", CareerStyle.money(state.cash - pay)]),
	]


func focus_default() -> void:
	if buy_button != null and not buy_button.disabled:
		buy_button.grab_focus()
	else:
		super.focus_default()


func secondary() -> void:
	_buy(false)


func _buy(and_wear: bool) -> void:
	var state: CareerState = hub.session.state
	if not CareerStore.buy(state, entry):
		UiAudio.cue(UiAudio.Cue.LOCKED)
		return
	UiAudio.cue(UiAudio.Cue.CONFIRM)
	if and_wear:
		CareerStore.wear(hub.session.profile, entry)
	hub.session.save()
	close()
