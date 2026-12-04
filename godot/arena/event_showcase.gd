class_name EventShowcase
extends Control
## EVENTS SHOWCASE: pick the event of the next bout from the main menu
## (operator 29/11/2026: "escolher o evento que vamos lutar no menu principal").
## A row of event cards (D-pad ◀ ▶) and a detail panel of the focused one:
## organization and stream logos, format, scoring, venue, and a picture of the
## venue taken from the game itself (assets/presentation/venues, captured on
## Windows without HUD). ✕ fights it, ○ goes back. △ changes the bracket stage
## of the ADCC events and of the UFC BJJ Opens (bracket match / gold medal final).
## Example: var picker := EventShowcase.new(); picker.picked.connect(func(r): print(r))

signal picked(ruleset: String)
signal closed

## The ADCC Open card offers a qualifier or a final.
const EVENTS: Array[Dictionary] = [
	{
		"ruleset": "ufc_bjj",
		"org": "UFC BJJ",
		"title": "UFC BJJ FIGHT NIGHT",
		"format": "3 ROUNDS × 5:00  ·  1:00 REST",
		"scoring": "10-POINT MUST  ·  CLOSED SCORING  ·  3 JUDGES",
		"venue": "THE BOWL",
		"stream": "ufc_fight_pass",
		"playable": true
	},
	{
		"ruleset": "ibjjf_open",
		"org": "IBJJF",
		"title": "IBJJF RIO NO-GI OPEN",
		"format": "1 × 10:00  ·  BLACK BELT ADULT",
		"scoring": "POINTS  ·  ADVANTAGES  ·  PENALTIES  ·  HEEL HOOKS LEGAL",
		"venue": "CONVENTION HALL  ·  MAT 08",
		"stream": "youtube",
		"playable": true,
		"art": "res://assets/career/events/ibjjf_open.png"
	},
	{
		"ruleset": BoutRules.ADCC_OPEN,
		"org": "ADCC",
		"title": "ADCC OPEN",
		"format": "6:00 QUALIFIER  ·  8:00 FINAL",
		"scoring": "3-SECOND CONTROL  ·  POSITIVE AND NEGATIVE POINTS",
		"venue": "ADCC GYM  ·  MAT 03",
		"stream": "flograppling",
		"playable": true
	},
	{
		"ruleset": BoutRules.ADCC_WORLDS,
		"org": "ADCC",
		"title": "ADCC WORLD CHAMPIONSHIP",
		"format": "10:00 QUALIFIER  ·  20:00 FINAL / SUPERFIGHT",
		"scoring": "3-SECOND CONTROL  ·  POSITIVE AND NEGATIVE POINTS",
		"venue": "WORLD CHAMPIONSHIP STADIUM",
		"stream": "flograppling",
		"playable": true
	},
	{
		"ruleset": BoutRules.UFC_OPENS,
		"org": "UFC BJJ",
		"title": "UFC BJJ OPENS",
		"format": "1 × 6:00  ·  FINAL: 6:00 SUB-ONLY + 4:00 OT",
		"scoring": "POINTS AFTER 3 S  ·  NEGATIVE POINTS  ·  LAST POINT BREAKS TIES",
		"venue": "ARENA FLOOR  ·  OCTAGON 2",
		"stream": "ufc_fight_pass",
		"playable": true
	},
]
const WORLD_FORMATS: Array[String] = [
	BoutRules.WORLDS_SUPERFIGHT,
	BoutRules.ADCC_WORLDS,
	BoutRules.ADCC_WORLDS + BoutRules.ADCC_FINAL_SUFFIX,
	BoutRules.WORLDS_ABSOLUTE_FINAL,
	BoutRules.WORLDS_BRONZE
]
## Three rows of cards since the fifth event (UFC BJJ Opens, 03/12/2026): the
## cards and the venue picture shrank so the screen still fits 1080 lines.
const CARD_SIZE: Vector2 = Vector2(842.0, 96.0)
const PICTURE_SIZE: Vector2 = Vector2(704.0, 396.0)
const VENUE_ART_DIR: String = "res://assets/presentation/venues/"
const VENUE_ART: Dictionary = {
	"ufc_bjj": "ufc_bjj_bowl.jpg",
	"ufc_bjj_title": "ufc_bjj_bowl.jpg",
	"ibjjf_open": "ibjjf_hall.jpg",
	"ibjjf_grand_slam": "ibjjf_hall.jpg",
}

var cards: Array[Button] = []
var focused: int = 0
var world_format: int = 0
var adcc_final: bool = false
var opens_final: bool = false
var detail: VBoxContainer
var picture: TextureRect


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	var dim: ColorRect = ColorRect.new()
	dim.color = Color.BLACK  # operator 30/11/2026: black behind the showcase, no navy
	dim.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(dim)
	var column: VBoxContainer = CareerStyle.vbox(22)
	column.position = Vector2(110.0, 90.0)
	column.size = Vector2(1700.0, 900.0)
	add_child(column)
	column.add_child(
		CareerStyle.header("EVENTS SHOWCASE  ·  CHOOSE YOUR EVENT", CareerStyle.FOCUS, 1700.0)
	)
	var grid: GridContainer = GridContainer.new()
	grid.columns = 2
	grid.add_theme_constant_override("h_separation", 16)
	grid.add_theme_constant_override("v_separation", 16)
	column.add_child(grid)
	for index: int in range(EVENTS.size()):
		grid.add_child(_card(index))
	var panel: PanelContainer = CareerStyle.panel(Vector2(1700.0, PICTURE_SIZE.y + 36.0))
	column.add_child(panel)
	var split: HBoxContainer = CareerStyle.hbox(28)
	panel.add_child(split)
	detail = CareerStyle.vbox(14)
	detail.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	split.add_child(detail)
	split.add_child(_build_picture())
	column.add_child(
		PadGlyphs.rich(
			"D-PAD  CHOOSE EVENT      ✕  FIGHT      ○  BACK",
			20,
			CareerStyle.MUTED,
			BroadcastStyle.font(true)
		)
	)
	cards[0].grab_focus()


func _build_picture() -> Control:
	var frame: PanelContainer = CareerStyle.panel(
		PICTURE_SIZE + Vector2(4.0, 4.0), Color("#0a0c10")
	)
	var style: StyleBoxFlat = CareerStyle.box_style(Color("#0a0c10"), CareerStyle.BORDER, 2)
	style.set_content_margin_all(2.0)
	frame.add_theme_stylebox_override("panel", style)
	picture = TextureRect.new()
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	picture.custom_minimum_size = PICTURE_SIZE
	picture.mouse_filter = Control.MOUSE_FILTER_IGNORE
	frame.add_child(picture)
	return frame


static func venue_art(ruleset: String) -> String:
	## Path of the venue picture of a ruleset ("" = no venue built yet).
	if BoutRules.named(ruleset).venue == BoutRules.VENUE_ADCC_WORLDS:
		return "res://assets/venues/adcc/worlds_stadium.webp"
	if BoutRules.named(ruleset).is_adcc():
		return "res://assets/venues/adcc/adcc_gym.webp"
	return VENUE_ART_DIR + str(VENUE_ART[ruleset]) if VENUE_ART.has(ruleset) else ""


func _card(index: int) -> Button:
	## Wide card: the event's mark on the left, title and status beside it.
	var entry: Dictionary = EVENTS[index]
	var button: Button = CareerStyle.card_button(CARD_SIZE)
	var row: HBoxContainer = CareerStyle.hbox(26)
	row.position = Vector2(22.0, 16.0)
	row.size = CARD_SIZE - Vector2(44.0, 32.0)
	button.add_child(row)
	row.add_child(event_mark(entry, Vector2(118.0, CARD_SIZE.y - 32.0)))
	var stack: VBoxContainer = CareerStyle.vbox(8)
	stack.alignment = BoxContainer.ALIGNMENT_CENTER
	stack.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	stack.add_child(CareerStyle.label(str(entry["title"]), 27, CareerStyle.TEXT, true))
	stack.add_child(CareerStyle.label(str(entry["format"]), 18, CareerStyle.MUTED, true))
	var playable: bool = bool(entry["playable"])
	var tag: CareerBadge = CareerBadge.tag(
		"PLAYABLE" if playable else "COMING SOON",
		CareerStyle.GREEN.darkened(0.2) if playable else CareerStyle.DIM,
		Vector2(190.0, 28.0)
	)
	tag.size_flags_horizontal = Control.SIZE_SHRINK_BEGIN
	stack.add_child(tag)
	row.add_child(stack)
	CareerStyle.ignore_mouse(button)
	button.focus_entered.connect(show_detail.bind(index))
	button.pressed.connect(choose.bind(index))
	cards.append(button)
	return button


static func event_mark(entry: Dictionary, size: Vector2) -> Control:
	## The event's own artwork when it has one (IBJJF banners from the
	## operator), else the organization's logo.
	if entry.has("art"):
		return CareerStyle.logo(str(entry["art"]), size)
	return CareerStyle.org_mark(str(entry["org"]), size)


func show_detail(index: int) -> void:
	focused = index
	for child: Node in detail.get_children():
		detail.remove_child(child)
		child.queue_free()
	var entry: Dictionary = EVENTS[index]
	picture.texture = CareerStyle.cached_texture(venue_art(str(entry["ruleset"])))
	(picture.get_parent() as Control).modulate.a = 1.0 if picture.texture != null else 0.25
	var logos: HBoxContainer = CareerStyle.hbox(40)
	logos.add_child(event_mark(entry, Vector2(260.0, 150.0)))
	logos.add_child(
		CareerStyle.logo(
			str(CareerCatalog.STREAMS[str(entry["stream"])]["logo"]), Vector2(220.0, 96.0)
		)
	)
	detail.add_child(logos)
	var text_width: float = 1700.0 - PICTURE_SIZE.x - 100.0
	detail.add_child(CareerStyle.wrap(str(entry["title"]), 38, CareerStyle.TEXT, text_width))
	detail.add_child(
		CareerStyle.wrap("FORMAT:  " + str(entry["format"]), 22, CareerStyle.TEXT, text_width)
	)
	detail.add_child(
		CareerStyle.wrap("SCORING:  " + str(entry["scoring"]), 22, CareerStyle.TEXT, text_width)
	)
	detail.add_child(
		CareerStyle.wrap(
			(
				"VENUE:  %s   ·   STREAM: %s"
				% [
					entry["venue"],
					str(CareerCatalog.STREAMS[str(entry["stream"])]["name"]).to_upper()
				]
			),
			22,
			CareerStyle.MUTED,
			text_width
		)
	)
	var playable: bool = bool(entry["playable"])
	if entry["ruleset"] == BoutRules.ADCC_WORLDS:
		var rules: BoutRules = BoutRules.named(WORLD_FORMATS[world_format])
		var stage: String = rules.event_title.get_slice(" · ", 1)
		detail.add_child(
			PadGlyphs.rich(
				(
					"△  %s · %s · %d:00      ✕  FIGHT"
					% [stage, rules.mat_label, int(rules.round_seconds / 60)]
				),
				25,
				CareerStyle.TEXT,
				BroadcastStyle.font(true)
			)
		)
	elif entry["ruleset"] == BoutRules.UFC_OPENS:
		var round_line: String = (
			"GOLD MEDAL FINAL · 6:00 SUB-ONLY + 4:00 OT" if opens_final else "BRACKET MATCH · 6:00 POINTS"
		)
		detail.add_child(
			PadGlyphs.rich(
				LocalText.message("△  %s      ✕  FIGHT") % round_line, 25, CareerStyle.TEXT, BroadcastStyle.font(true)
			)
		)
	elif BoutRules.named(str(entry["ruleset"])).is_adcc():
		var stage: String = "FINAL · 8:00 + 4:00 OT" if adcc_final else "QUALIFIER · 6:00 + 3:00 OT"
		detail.add_child(
			PadGlyphs.rich(
				LocalText.message("△  %s      ✕  FIGHT") % stage, 25, CareerStyle.TEXT, BroadcastStyle.font(true)
			)
		)
	elif playable:
		detail.add_child(
			PadGlyphs.rich("✕  FIGHT THIS EVENT", 26, CareerStyle.TEXT, BroadcastStyle.font(true))
		)
	else:
		detail.add_child(
			CareerStyle.label("RULESET IN DEVELOPMENT — COMING SOON", 26, CareerStyle.AMBER, true)
		)


func choose(index: int) -> void:
	if not bool(EVENTS[index]["playable"]):
		return
	var ruleset: String = str(EVENTS[index]["ruleset"])
	if ruleset == BoutRules.ADCC_WORLDS:
		ruleset = WORLD_FORMATS[world_format]
	elif adcc_final and BoutRules.named(ruleset).is_adcc():
		ruleset += BoutRules.ADCC_FINAL_SUFFIX
	elif opens_final and ruleset == BoutRules.UFC_OPENS:
		ruleset = BoutRules.UFC_OPENS_FINAL
	picked.emit(ruleset)


func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed(&"ui_cancel"):
		get_viewport().set_input_as_handled()
		closed.emit()
	elif event.is_action_pressed(&"submission_triangle") and EVENTS[focused]["ruleset"] == BoutRules.UFC_OPENS:
		get_viewport().set_input_as_handled()
		opens_final = not opens_final
		show_detail(focused)
	elif (
		event.is_action_pressed(&"submission_triangle")
		and BoutRules.named(str(EVENTS[focused]["ruleset"])).is_adcc()
	):
		get_viewport().set_input_as_handled()
		if EVENTS[focused]["ruleset"] == BoutRules.ADCC_WORLDS:
			world_format = (world_format + 1) % WORLD_FORMATS.size()
		else:
			adcc_final = not adcc_final
		show_detail(focused)


static func index_of(ruleset: String) -> int:
	if BoutRules.named(ruleset).venue == BoutRules.VENUE_ADCC_WORLDS:
		ruleset = BoutRules.ADCC_WORLDS
	if BoutRules.named(ruleset).is_opens():
		ruleset = BoutRules.UFC_OPENS
	for index: int in range(EVENTS.size()):
		if str(EVENTS[index]["ruleset"]) == ruleset.trim_suffix(BoutRules.ADCC_FINAL_SUFFIX):
			return index
	return 0
