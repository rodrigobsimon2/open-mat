class_name CareerStoreTab
extends CareerTab
## STORE (operator 02/12/2026): the fightwear on sale (CareerStore) under a
## header on the shop photo (fight-shop.jpg), with BRAND and TYPE filters
## (✕ on a filter cycles it) and a grid of cards (COLUMNS x ROWS a page,
## L2 / R2 turn the page). ✕ on a card not owned opens the purchase card
## (CareerStoreModal); on an owned one it wears it or takes it off.
## Each card: the garment drawn flat, its name, type and brand, and the price
## after the sponsor discount (deal LVL 1 -25%, LVL 2 -50%, LVL 3 free).
## The first two buttons of the header change the shelf: FIGHTWEAR, or MOVES (CareerMovesShelf), where
## L2 / R2 turn the categories. The store of an event's lobby sells only fightwear.
## Example: hub.switch_tab(CareerHeader.TABS.find("STORE"))

const PHOTO: String = "fight-shop.jpg"
const HEADER_HEIGHT: float = 250.0
const COLUMNS: int = 5
const ROWS: int = 2
const PAGE_SIZE: int = COLUMNS * ROWS
const DEAL_ROWS: int = 3
const MOVES_HEADER_HEIGHT: float = 150.0
const FILTER_WIDTH: float = 330.0
const SHELF_WIDTH: float = 220.0

var brand_filter: String = CareerStore.ALL
var type_filter: String = CareerStore.ALL
var move_category: String = CareerMovesShelf.SPECIALS
var moves_open: bool = false
var page: int = 0
var brand_button: Button
var type_button: Button
var gear_button: Button
var moves_button: Button
var _video: MoveVideo
var cards: Array[Button] = []
## Item key of the card to focus after a refresh (keeps the cursor in place).
var _focus_key: String = ""
var _focus_filter: int = -1


func build() -> void:
	visibility_changed.connect(func() -> void:
		if not is_visible_in_tree():
			_drop_video())


func refresh() -> void:
	if _video != null and _video.get_parent() != null:
		_video.get_parent().remove_child(_video)  # the film goes on through a refresh
	clear()
	cards.clear()
	var header: float = MOVES_HEADER_HEIGHT if moves_open else HEADER_HEIGHT
	_header(Rect2(0.0, 0.0, size.x, header))
	var rest: Rect2 = Rect2(0.0, header + CareerFifa.GAP, size.x, size.y - header - CareerFifa.GAP)
	if moves_open:
		_moves(rest)
	else:
		_grid(rest)
	_link_focus()


func _moves(rect: Rect2) -> void:
	var shelf: CareerMovesShelf = CareerMovesShelf.new()
	CareerFifa.place(self, shelf, rect.position, rect.size)
	shelf.fill(hub.session, move_category, _video)
	shelf.filmed.connect(func(video: MoveVideo) -> void: _video = video)
	shelf.picked.connect(_pick_move)
	cards = shelf.rows


func _drop_video() -> void:
	if _video != null:
		_video.queue_free()
		_video = null


func focus_default() -> void:
	if _focus_filter == 0:
		brand_button.grab_focus()
	elif _focus_filter == 1:
		type_button.grab_focus()
	elif _focus_filter == 2:
		(moves_button if moves_open else gear_button).grab_focus()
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
	if moves_open:
		return CareerHub.pad_prompts(hub.session.advance_action(), "✕ BUY / USE", "L2 R2 CATEGORY")
	return CareerHub.pad_prompts(hub.session.advance_action(), "✕ BUY / WEAR", "L2 R2 PAGE")


func month_step(step: int) -> void:
	if moves_open:
		move_category = CareerMovesShelf.next_category(move_category, step)
		UiAudio.cue(UiAudio.Cue.SWITCH)
		_focus_key = ""
		refresh()
		focus_default()
		return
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
	CareerFifa.place(tile, CareerFifa.title("PRO SHOP", 64, UiTokens.INK), Vector2(28.0, 2.0 if moves_open else 14.0))
	_add_shelves(tile, rect.size.y - (68.0 if moves_open else 82.0))
	if moves_open:
		_summary(tile, LocalText.message("%d of %d moves owned") % [MoveCatalog.on_sale().filter(func(row: Dictionary) -> bool: return CareerMoves.owns(state, str(row["id"]))).size(), MoveCatalog.on_sale().size()])
		return
	var line: String = "FIGHTWEAR FOR THE MAT · SPONSOR DEALS CUT THE PRICE: LVL 1 -25% · LVL 2 -50% · LVL 3 FREE"
	CareerFifa.place(tile, CareerFifa.title(line, 20, CareerFifa.MUTED_LIGHT, 700), Vector2(30.0, 86.0))
	CareerFifa.place(tile, _brand_deals(state), Vector2(rect.size.x - 640.0, 16.0), Vector2(612.0, 150.0))
	_add_filters(tile, rect.size.y - 82.0)
	var count: int = shown().size()
	var items: String = LocalText.message("1 item") if count == 1 else LocalText.message("%d items") % count
	_summary(tile, LocalText.message("%s, page %d of %d, %d owned") % [items, page + 1, page_count(), state.gear_owned.size()])


static func _summary(tile: Control, info: String) -> void:
	var summary: Label = CareerFifa.title(info, 22, UiTokens.INK, 700)
	summary.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(tile, summary, Vector2(tile.size.x - 620.0, tile.size.y - 68.0), Vector2(592.0, 30.0))


func _add_shelves(tile: Control, y: float) -> void:
	gear_button = _header_button(tile, "FIGHTWEAR", Vector2(28.0, y), SHELF_WIDTH)
	moves_button = _header_button(tile, "MOVES", Vector2(40.0 + SHELF_WIDTH, y), SHELF_WIDTH)
	moves_button.visible = not hub.venue_store
	(gear_button if moves_open else moves_button).add_theme_color_override("font_color", UiTokens.MUTED)
	gear_button.pressed.connect(_open_shelf.bind(false))
	moves_button.pressed.connect(_open_shelf.bind(true))


func _add_filters(tile: Control, y: float) -> void:
	var left: float = 28.0 + (SHELF_WIDTH + 12.0) * (1.0 if hub.venue_store else 2.0)
	brand_button = _header_button(tile, LocalText.message("BRAND: %s") % LocalText.message(CareerStore.brand_name(brand_filter)), Vector2(left, y), FILTER_WIDTH)
	type_button = _header_button(tile, LocalText.message("TYPE: %s") % LocalText.message(CareerStore.type_name(type_filter)), Vector2(left + FILTER_WIDTH + 12.0, y), FILTER_WIDTH)
	brand_button.pressed.connect(_cycle_brand)
	type_button.pressed.connect(_cycle_type)


static func _header_button(tile: Control, text: String, at: Vector2, width: float) -> Button:
	var button: Button = CareerFifa.option(text, CareerFifa.RED, width)
	CareerFifa.place(tile, button, at, Vector2(width, 58.0))
	return button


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


func _pick_move(row: Dictionary) -> void:
	## Not owned: the purchase card. Owned: alone on its command, or back among the others.
	var state: CareerState = hub.session.state
	_focus_key = str(row["id"])
	if not CareerMoves.owns(state, _focus_key):
		hub.open_modal(CareerMoveModal.create(hub, row))
		return
	CareerMoves.use(state, _focus_key, not CareerMoves.in_use(state, row))
	UiAudio.cue(UiAudio.Cue.CONFIRM)
	hub.session.save()
	hub.refresh_all()
	focus_default()


func _open_shelf(moves: bool) -> void:
	if moves == moves_open:
		return
	moves_open = moves
	_focus_key = ""
	if not moves:
		_drop_video()
	_after_filter(2)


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
	var buttons: Array[Button] = [gear_button]
	if not hub.venue_store:
		buttons.append(moves_button)
	if not moves_open:
		buttons.append_array([brand_button, type_button])
	for at: int in buttons.size():
		CareerCentralTab._neighbours(buttons[at], null, first_row, buttons[at - 1] if at > 0 else null, buttons[at + 1] if at + 1 < buttons.size() else null)
	if moves_open:
		for at: int in cards.size():
			CareerCentralTab._neighbours(cards[at], cards[at - 1] if at > 0 else moves_button, cards[at + 1] if at + 1 < cards.size() else null, null, null)
		return
	for index: int in range(cards.size()):
		var column: int = index % COLUMNS
		var up: Control = cards[index - COLUMNS] if index >= COLUMNS else buttons[mini(column, buttons.size() - 1)]
		var down: Control = cards[index + COLUMNS] if index + COLUMNS < cards.size() else null
		var left: Control = cards[index - 1] if column > 0 else null
		var right: Control = cards[index + 1] if column < COLUMNS - 1 and index + 1 < cards.size() else null
		CareerCentralTab._neighbours(cards[index], up, down, left, right)
