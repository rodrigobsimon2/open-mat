class_name CareerMovesShelf
extends Control
## STORE > MOVES: the animations on sale (MoveCatalog) as NBA 2K shows them (operator 29/12/2026):
## the list by category, under the position each one starts from, and beside it the video of the one
## under the cursor (MoveVideo) with its command, the ratings it asks for and the price.
## The tab turns the categories (L2 R2) and says what ✕ does.
## Example: shelf.fill(session, CareerMovesShelf.SPECIALS, video)

const STILLS: String = "res://assets/caf/shop/moves/"
const SPECIALS: String = "specials"
const CATEGORIES: PackedStringArray = [SPECIALS, "standing", "top", "bottom"]
const TITLES: Dictionary = {
	SPECIALS: "SPECIALS", "standing": "STANDING", "top": "ON TOP", "bottom": "UNDERNEATH"
}
const LIST_WIDTH: float = 720.0
const TABS_HEIGHT: float = 48.0
const ROW_HEIGHT: float = 92.0
const STILL_WIDTH: float = 122.0
const PLATE_HEIGHT: float = 172.0
## The cursor rests this long on a row before its film starts: the list stays quick.
const SETTLE_SEC: float = 0.12

signal picked(row: Dictionary)
## The film was made; whoever holds the shelf keeps it for the next one.
signal filmed(video: MoveVideo)

var rows: Array[Button] = []
var video: MoveVideo
var shown: Dictionary = {}
var _session: CareerSession
var _stage: Panel
var _photo: TextureRect
var _plate: Control
var _settle: float = -1.0


static func items(category: String) -> Array[Dictionary]:
	return MoveCatalog.on_sale().filter(
		func(row: Dictionary) -> bool: return category_of(row) == category
	)


static func next_category(category: String, step: int) -> String:
	return CATEGORIES[posmod(CATEGORIES.find(category) + step, CATEGORIES.size())]


static func category_of(row: Dictionary) -> String:
	if row["special"]:
		return SPECIALS
	if ControlScheme.upright(str(row["state"])):
		return "standing"
	return "top" if row["role"] == "A" else "bottom"


static func still(row: Dictionary) -> Texture2D:
	return CareerStyle.cached_texture("%s%s.png" % [STILLS, str(row["id"]).to_lower()])


static func where(row: Dictionary) -> String:
	## The position it starts from. where(kani basami) -> "Standing"
	if row["state"] == "NEUTRAL":
		return LocalText.message("Standing")
	var name: String = LocalText.message(OriginalRoutes.title(str(row["state"])))
	return (
		name
		+ (
			LocalText.message(" · bottom")
			if row["role"] == "B" and not ControlScheme.upright(str(row["state"]))
			else ""
		)
	)


static func needs_text(row: Dictionary) -> String:
	## "SUB OFF 80 · EXPLOSION 82"
	var parts: PackedStringArray = []
	for rating: String in row["needs"]:
		parts.append("%s %d" % [CafBuildView.rating_title(rating), int(row["needs"][rating])])
	return " · ".join(parts)


static func status_text(state: CareerState, row: Dictionary) -> String:
	if not CareerMoves.owns(state, str(row["id"])):
		return CareerStyle.money(int(row["price"]))
	return "IN USE" if CareerMoves.in_use(state, row) else "OWNED"


func fill(session: CareerSession, category: String, film: MoveVideo) -> void:
	_session = session
	video = film
	_add_categories(category)
	_add_list(category)
	_add_stage()


func _add_categories(category: String) -> void:
	var line: HBoxContainer = CareerFifa.row(12)
	line.add_child(CareerFifa.glyph_text("L2", 20, UiTokens.INK))
	for each: String in CATEGORIES:
		var on: bool = each == category
		line.add_child(
			CareerFifa.tag(
				TITLES[each],
				UiTokens.ACCENT if on else CareerFifa.RED,
				UiTokens.ACCENT_INK if on else UiTokens.INK_2,
				UiTokens.CAPTION
			)
		)
	line.add_child(CareerFifa.glyph_text("R2", 20, UiTokens.INK))
	CareerFifa.place(self, line, Vector2.ZERO, Vector2(LIST_WIDTH, TABS_HEIGHT))


func _add_list(category: String) -> void:
	var scroll: ScrollContainer = ScrollContainer.new()
	scroll.follow_focus = true
	scroll.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
	CareerFifa.place(
		self,
		scroll,
		Vector2(0.0, TABS_HEIGHT + CareerFifa.GAP),
		Vector2(LIST_WIDTH, size.y - TABS_HEIGHT - CareerFifa.GAP)
	)
	var list: VBoxContainer = CareerFifa.column(6)
	scroll.add_child(list)
	var heading: String = ""
	for row: Dictionary in items(category):
		if where(row) != heading:
			heading = where(row)
			var title: Label = CareerFifa.title(heading, UiTokens.BODY, UiTokens.MUTED, 700)
			title.custom_minimum_size.y = title.get_minimum_size().y + CareerFifa.GAP  # the focus frame of the row below stays off it
			title.vertical_alignment = VERTICAL_ALIGNMENT_TOP
			list.add_child(title)
		var button: Button = _row(row)
		list.add_child(button)
		rows.append(button)
	if not rows.is_empty():
		rows[0].focus_entered.connect(func() -> void: scroll.set_deferred("scroll_vertical", 0))


func _row(row: Dictionary) -> Button:
	var state: CareerState = _session.state
	var owned: bool = CareerMoves.owns(state, str(row["id"]))
	var ready: bool = owned or CareerMoves.missing(_session.profile, row).is_empty()
	var width: float = LIST_WIDTH - 16.0
	var button: Button = CareerFifa.tile(Vector2(width, ROW_HEIGHT), UiTokens.PAPER_2)
	button.set_meta("key", str(row["id"]))
	CareerFifa.place(button, _picture(row, ready), Vector2.ZERO, Vector2(STILL_WIDTH, ROW_HEIGHT))
	var name_label: Label = CareerFifa.title(str(row["title"]), 26, UiTokens.INK, 700)
	name_label.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	CareerFifa.place(
		button,
		name_label,
		Vector2(STILL_WIDTH + 16.0, 8.0),
		Vector2(width - STILL_WIDTH - 180.0, 34.0)
	)
	CareerFifa.place(
		button,
		CareerFifa.glyph_text(str(row["input"]), UiTokens.BODY, UiTokens.INK_2),
		Vector2(STILL_WIDTH + 16.0, 48.0),
		Vector2(170.0, 34.0)
	)
	var needs: Label = CareerFifa.body(
		needs_text(row), UiTokens.CAPTION, UiTokens.MUTED if ready else UiTokens.ERROR, 700
	)
	needs.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(button, needs, Vector2(width - 446.0, 54.0), Vector2(430.0, 26.0))
	var status: Label = CareerFifa.title(
		status_text(state, row), 26, _status_color(state, row, owned), 800
	)
	status.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(button, status, Vector2(width - 176.0, 8.0), Vector2(160.0, 34.0))
	button.pressed.connect(func() -> void: picked.emit(row))
	button.focus_entered.connect(_point_at.bind(row))
	return button


static func _picture(row: Dictionary, ready: bool) -> TextureRect:
	var picture: TextureRect = TextureRect.new()
	picture.texture = still(row)
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	picture.mouse_filter = Control.MOUSE_FILTER_IGNORE
	picture.modulate.a = 1.0 if ready else 0.45
	return picture


static func _status_color(state: CareerState, row: Dictionary, owned: bool) -> Color:
	if owned:
		return UiTokens.SUCCESS if CareerMoves.in_use(state, row) else UiTokens.INK_2
	return UiTokens.INK if state.cash >= int(row["price"]) else UiTokens.ERROR


func _add_stage() -> void:
	## The film, the still until it starts, and the plate over its lower end.
	var at: float = LIST_WIDTH + CareerFifa.GAP
	_stage = CareerFifa.panel(Vector2(size.x - at, size.y), UiTokens.PAPER_2)
	CareerFifa.place(self, _stage, Vector2(at, 0.0))
	_photo = TextureRect.new()
	_photo.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	_photo.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	CareerFifa.place(_stage, _photo, Vector2.ZERO, _stage.size - Vector2(0.0, PLATE_HEIGHT))
	if video != null:
		_show_video()
	_plate = CareerFifa.panel(Vector2(_stage.size.x, PLATE_HEIGHT), UiTokens.PAPER_2)
	CareerFifa.place(_stage, _plate, Vector2(0.0, _stage.size.y - PLATE_HEIGHT))


func _show_video() -> void:
	_photo.visible = video.parts.is_empty()
	video.started.connect(_photo.hide)
	CareerFifa.place(_stage, video, Vector2.ZERO, _photo.size)


func _point_at(row: Dictionary) -> void:
	if not shown.is_empty() and shown["id"] == row["id"]:
		return
	shown = row
	if _photo.visible:
		_photo.texture = still(row)
	_settle = SETTLE_SEC
	_fill_plate(row)


func _process(delta: float) -> void:
	if _settle < 0.0:
		return
	_settle -= delta
	if _settle >= 0.0:
		return
	if video == null:
		video = MoveVideo.create(_session.profile)
		filmed.emit(video)
		_show_video()
	var clips: PackedStringArray = MoveVideo.parts_for(shown)
	if clips != video.parts:
		video.show_move(clips, str(shown["role"]))


func _fill_plate(row: Dictionary) -> void:
	for child: Node in _plate.get_children():
		child.queue_free()
	var width: float = _plate.size.x
	CareerFifa.place(
		_plate,
		CareerFifa.title(str(row["title"]), UiTokens.SECTION, UiTokens.INK),
		Vector2(24.0, 10.0)
	)
	var command: HBoxContainer = CareerFifa.row(12)
	command.add_child(CareerFifa.glyph_text(str(row["input"]), UiTokens.LEAD, UiTokens.INK))
	command.add_child(CareerFifa.body(where(row), UiTokens.BODY, UiTokens.INK_2))
	CareerFifa.place(_plate, command, Vector2(24.0, 66.0), Vector2(width * 0.6, 36.0))
	CareerFifa.place(_plate, _ratings(row), Vector2(24.0, 116.0), Vector2(width * 0.7, 36.0))
	var price: Label = CareerFifa.title(
		status_text(_session.state, row),
		UiTokens.SECTION,
		_status_color(_session.state, row, CareerMoves.owns(_session.state, str(row["id"]))),
		800
	)
	price.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(_plate, price, Vector2(width - 324.0, 10.0), Vector2(300.0, 50.0))
	var action: RichTextLabel = CareerFifa.pad_prompt(
		[action_text(_session.state, row), "RS TURN"], UiTokens.BODY
	)
	action.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(_plate, action, Vector2(width - 424.0, 116.0), Vector2(400.0, 36.0))


static func action_text(state: CareerState, row: Dictionary) -> String:
	if not CareerMoves.owns(state, str(row["id"])):
		return "✕ BUY"
	return "✕ TAKE OFF" if CareerMoves.in_use(state, row) else "✕ USE IT"


func _ratings(row: Dictionary) -> HBoxContainer:
	## What it asks for against what the athlete has: "SUB OFF 80 (YOU 74)".
	var line: HBoxContainer = CareerFifa.row(24)
	var ratings: Dictionary = _session.profile.ratings()
	for rating: String in row["needs"]:
		var least: int = int(row["needs"][rating])
		var has: int = int(ratings.get(rating, 0))
		var text: String = (
			LocalText.message("%s %d (YOU %d)") % [CafBuildView.rating_title(rating), least, has]
		)
		line.add_child(
			CareerFifa.body(
				text, UiTokens.BODY, UiTokens.SUCCESS if has >= least else UiTokens.ERROR, 700
			)
		)
	return line
