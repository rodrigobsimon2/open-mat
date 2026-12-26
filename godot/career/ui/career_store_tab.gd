class_name CareerStoreTab
extends CareerTab
## STORE (operator 02/12/2026): the fightwear on sale (CareerStore) under a
## header on the shop photo (fight-shop.jpg), with BRAND and TYPE filters
## (✕ on a filter cycles it) and a grid of cards (COLUMNS x ROWS a page,
## L2 / R2 turn the page). ✕ on a card not owned opens the purchase card
## (CareerStoreModal); on an owned one it wears it or takes it off.
## Each card: the garment drawn flat, its name, type and brand, and the price
## after the sponsor discount (deal LVL 1 -25%, LVL 2 -50%, LVL 3 free).
## Example: hub.switch_tab(CareerHeader.TABS.find("STORE"))

const PHOTO: String = "fight-shop.jpg"
const HEADER_HEIGHT: float = 250.0
const COLUMNS: int = 5
const ROWS: int = 2
const PAGE_SIZE: int = COLUMNS * ROWS
const DEAL_ROWS: int = 3

var brand_filter: String = CareerStore.ALL
var type_filter: String = CareerStore.ALL
var page: int = 0
var brand_button: Button
var type_button: Button
var cards: Array[Button] = []
## Item key of the card to focus after a refresh (keeps the cursor in place).
var _focus_key: String = ""
var _focus_filter: int = -1


func refresh() -> void:
	clear()
	cards.clear()
	_header(Rect2(0.0, 0.0, size.x, HEADER_HEIGHT))
	_grid(Rect2(0.0, HEADER_HEIGHT + CareerFifa.GAP, size.x, size.y - HEADER_HEIGHT - CareerFifa.GAP))
	_link_focus()


func focus_default() -> void:
	if _focus_filter == 0:
		brand_button.grab_focus()
	elif _focus_filter == 1:
		type_button.grab_focus()
	else:
		for card: Button in cards:
			if card.get_meta("key", "") == _focus_key:
				card.grab_focus()
				return
		if not cards.is_empty():
			cards[0].grab_focus()
		else:
			brand_button.grab_focus()
	_focus_filter = -1


func prompts() -> String:
	return CareerHub.pad_prompts(hub.session.advance_action(), "✕ BUY / WEAR", "L2 R2 PAGE")


func month_step(step: int) -> void:
	var pages: int = page_count()
	if pages <= 1:
		return
	page = posmod(page + step, pages)
	UiAudio.cue(UiAudio.Cue.SWITCH)
	_focus_key = ""
	refresh()
	focus_default()


func shown() -> Array[Dictionary]:
	return CareerStore.filtered(brand_filter, type_filter)


func page_count() -> int:
	return maxi(1, ceili(shown().size() / float(PAGE_SIZE)))


func _header(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, CareerFifa.DARK)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.photo(tile, PHOTO, Rect2(Vector2.ZERO, rect.size), Vector2(0.5, 0.62))
	CareerFifa.gradient(tile, Rect2(Vector2.ZERO, rect.size), Color(UiTokens.PAPER, 0.94), Color(UiTokens.PAPER, 0.25), 90.0)
	CareerFifa.place(tile, CareerFifa.title("PRO SHOP", 64, UiTokens.INK), Vector2(28.0, 14.0))
	var line: String = "FIGHTWEAR FOR THE MAT · SPONSOR DEALS CUT THE PRICE: LVL 1 -25% · LVL 2 -50% · LVL 3 FREE"
	CareerFifa.place(tile, CareerFifa.title(line, 20, CareerFifa.MUTED_LIGHT, 700), Vector2(30.0, 86.0))
	CareerFifa.place(tile, _brand_deals(state), Vector2(rect.size.x - 640.0, 16.0), Vector2(612.0, 150.0))
	brand_button = CareerFifa.option(LocalText.message("BRAND: %s") % LocalText.message(CareerStore.brand_name(brand_filter)), CareerFifa.RED, 420.0)
	type_button = CareerFifa.option(LocalText.message("TYPE: %s") % LocalText.message(CareerStore.type_name(type_filter)), CareerFifa.RED, 420.0)
	CareerFifa.place(tile, brand_button, Vector2(28.0, rect.size.y - 82.0), Vector2(420.0, 58.0))
	CareerFifa.place(tile, type_button, Vector2(460.0, rect.size.y - 82.0), Vector2(420.0, 58.0))
	brand_button.pressed.connect(_cycle_brand)
	type_button.pressed.connect(_cycle_type)
	var count: int = shown().size()
	var items: String = LocalText.message("1 item") if count == 1 else LocalText.message("%d items") % count
	var info: String = LocalText.message("%s, page %d of %d, %d owned") % [items, page + 1, page_count(), state.gear_owned.size()]
	var summary: Label = CareerFifa.title(info, 22, UiTokens.INK, 700)
	summary.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(tile, summary, Vector2(rect.size.x - 620.0, rect.size.y - 68.0), Vector2(592.0, 30.0))


func _brand_deals(state: CareerState) -> Control:
	## The athlete's deals with STORE brands (level and discount), at most
	## DEAL_ROWS; with none, every brand sells at full price.
	var column: VBoxContainer = CareerFifa.column(6)
	var signed: PackedStringArray = []
	for brand: String in CareerStore.brands():
		if CareerSponsorship.level(state, brand) > 0 and signed.size() < DEAL_ROWS:
			signed.append(brand)
	if signed.is_empty():
		var none: Label = CareerFifa.title("NO SPONSOR DEALS · FULL PRICE", 22, CareerFifa.MUTED_LIGHT, 800)
		none.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
		none.custom_minimum_size = Vector2(600.0, 0.0)
		column.add_child(none)
	for brand: String in signed:
		var row: HBoxContainer = CareerFifa.row(14)
		row.alignment = BoxContainer.ALIGNMENT_END
		row.add_child(CareerStyle.sponsor_mark(brand, Vector2(104.0, 38.0)))
		var level: int = CareerSponsorship.level(state, brand)
		var text: String = "NO DEAL · FULL PRICE"
		var color: Color = CareerFifa.MUTED_LIGHT
		if level > 0:
			var off: int = roundi(float(CareerStore.DISCOUNTS[level]) * 100.0)
			text = LocalText.message("SPONSOR LVL %d · %s") % [level, "FREE GEAR" if off >= 100 else "-%d%%" % off]
			color = CareerFifa.NEON
		var label: Label = CareerFifa.title(text, 21, color, 800)
		label.custom_minimum_size = Vector2(250.0, 0.0)
		label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
		label.size_flags_vertical = Control.SIZE_FILL
		row.add_child(label)
		column.add_child(row)
	return column


func _grid(rect: Rect2) -> void:
	var items: Array[Dictionary] = shown()
	page = clampi(page, 0, page_count() - 1)
	var widths: PackedFloat32Array = CareerFifa.split(rect.size.x, Array(range(COLUMNS)).map(func(_i: int) -> float: return 1.0 / COLUMNS))
	var heights: PackedFloat32Array = CareerFifa.split(rect.size.y, Array(range(ROWS)).map(func(_i: int) -> float: return 1.0 / ROWS))
	if items.is_empty():
		var text: String = "NOTHING ON SALE FOR THIS FILTER"
		if brand_filter != CareerStore.ALL:
			text = LocalText.message("%s GEAR · COMING SOON") % CareerStore.brand_name(brand_filter)
		var empty: Label = CareerFifa.title(text, 30, CareerFifa.MUTED_LIGHT)
		CareerFifa.place(self, empty, rect.position + Vector2(28.0, 28.0))
		return
	for slot: int in range(PAGE_SIZE):
		var index: int = page * PAGE_SIZE + slot
		if index >= items.size():
			break
		var column: int = slot % COLUMNS
		var row: int = slot / COLUMNS
		var at: Vector2 = rect.position + Vector2((widths[0] + CareerFifa.GAP) * column, (heights[0] + CareerFifa.GAP) * row)
		cards.append(_card(items[index], Rect2(at, Vector2(widths[column], heights[row]))))


func _card(entry: Dictionary, rect: Rect2) -> Button:
	var state: CareerState = hub.session.state
	var owned: bool = CareerStore.owns(state, entry)
	var worn: bool = CareerStore.worn(hub.session.profile, entry)
	var card: Button = CareerFifa.tile(rect.size, UiTokens.PAPER_2)
	card.set_meta("key", str(entry["key"]))
	CareerFifa.place(self, card, rect.position, rect.size)
	var picture_height: float = rect.size.y - 128.0
	var plate: Control = CareerFifa.panel(Vector2(rect.size.x, picture_height), UiTokens.INK)
	CareerFifa.place(card, plate, Vector2.ZERO)
	var picture: TextureRect = TextureRect.new()
	picture.texture = CareerStyle.cached_texture(str(entry["thumb"]))
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	picture.mouse_filter = Control.MOUSE_FILTER_IGNORE
	CareerFifa.place(plate, picture, Vector2(8.0, 6.0), Vector2(rect.size.x - 16.0, picture_height - 12.0))
	var type_tag: PanelContainer = CareerFifa.tag(str(entry["type"]) + (" · SHORT SLEEVE" if bool(entry["short"]) else ""), CareerFifa.GRAPHITE, UiTokens.INK, 15)
	CareerFifa.place(card, type_tag, Vector2(10.0, 10.0))
	if owned:
		var state_tag: PanelContainer = CareerFifa.tag(("IN THE BAG" if str(entry["garment"]) in CareerGear.KINDS else "WEARING") if worn else "OWNED", CareerFifa.ROYAL if worn else CareerFifa.MUTED_DARK, UiTokens.INK, 15)
		CareerFifa.place(card, state_tag, Vector2(10.0, 40.0))
	var name_label: Label = CareerFifa.title(str(entry["name"]), 21, UiTokens.INK, 700, false)
	name_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	name_label.max_lines_visible = 2
	CareerFifa.place(card, name_label, Vector2(14.0, picture_height + 6.0), Vector2(rect.size.x - 28.0, 50.0))
	var mark: Control = CareerStyle.sponsor_mark(str(entry["brand"]), Vector2(78.0, 34.0))
	CareerFifa.place(card, mark, Vector2(14.0, rect.size.y - 46.0), Vector2(78.0, 34.0))
	var price: Label = CareerFifa.title(_card_price(state, entry, owned, worn), 24, _price_color(state, entry, owned), 800)
	price.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	price.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	CareerFifa.place(card, price, Vector2(100.0, rect.size.y - 48.0), Vector2(rect.size.x - 114.0, 38.0))
	if not owned and CareerStore.discount(state, entry) > 0.0:
		var was: Label = CareerFifa.body(LocalText.message("WAS %s") % CareerStyle.money(int(entry["price"])), 13, CareerFifa.MUTED_DARK, 700)
		was.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
		CareerFifa.place(card, was, Vector2(100.0, rect.size.y - 66.0), Vector2(rect.size.x - 114.0, 18.0))
	card.pressed.connect(_pick.bind(entry))
	return card


static func _card_price(state: CareerState, entry: Dictionary, owned: bool, worn: bool) -> String:
	if owned:
		if str(entry["garment"]) in CareerGear.KINDS:
			return "UNPACK" if worn else "PACK IT"
		return "TAKE OFF" if worn else "WEAR IT"
	var now: int = CareerStore.price(state, entry)
	return "FREE" if now == 0 else CareerStyle.money(now)


static func _price_color(state: CareerState, entry: Dictionary, owned: bool) -> Color:
	if owned:
		return CareerFifa.ROYAL
	if CareerStore.discount(state, entry) > 0.0:
		return Color("#0a8a4f")
	return UiTokens.INK if state.cash >= CareerStore.price(state, entry) else UiTokens.ERROR


func _pick(entry: Dictionary) -> void:
	_focus_key = str(entry["key"])
	if CareerStore.owns(hub.session.state, entry):
		CareerStore.wear(hub.session.profile, entry, not CareerStore.worn(hub.session.profile, entry))
		hub.session.save()
		hub.refresh_all()
		focus_default()
		return
	hub.open_modal(CareerStoreModal.create(hub, entry))


func _cycle_brand() -> void:
	brand_filter = CareerStore.cycle(CareerStore.brands(), brand_filter, 1)
	_after_filter(0)


func _cycle_type() -> void:
	type_filter = CareerStore.cycle(CareerStore.kinds(), type_filter, 1)
	_after_filter(1)


func _after_filter(which: int) -> void:
	UiAudio.cue(UiAudio.Cue.SWITCH)
	page = 0
	_focus_filter = which
	hub.refresh_all()
	focus_default()


func _link_focus() -> void:
	## Filters on top, the grid below; ↑ from the first row goes to the filters.
	var first_row: Control = cards[0] if not cards.is_empty() else null
	CareerCentralTab._neighbours(brand_button, null, first_row, null, type_button)
	CareerCentralTab._neighbours(type_button, null, first_row, brand_button, null)
	for index: int in range(cards.size()):
		var column: int = index % COLUMNS
		var up: Control = cards[index - COLUMNS] if index >= COLUMNS else (brand_button if column < 2 else type_button)
		var down: Control = cards[index + COLUMNS] if index + COLUMNS < cards.size() else null
		var left: Control = cards[index - 1] if column > 0 else null
		var right: Control = cards[index + 1] if column < COLUMNS - 1 and index + 1 < cards.size() else null
		CareerCentralTab._neighbours(cards[index], up, down, left, right)
