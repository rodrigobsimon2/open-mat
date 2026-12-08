class_name EventShowcase
extends Control
## Events showcase: pick the event of the next bout from the main menu
## (operator 29/11/2026: "escolher o evento que vamos lutar no menu principal").
## A row of event cards (D-pad ◀ ▶) and a detail panel of the focused one:
## organization and stream logos, format, scoring, venue, and a picture of the
## venue taken from the game itself (assets/presentation/venues, captured on
## Windows without HUD). ✕ fights it, ○ goes back. △ changes the bracket stage
## of the ADCC events and of the UFC BJJ Opens (bracket match / gold medal final).
## Example: var picker := EventShowcase.new(); picker.picked.connect(func(r): print(r))

signal picked(ruleset: String)
signal closed

## The ADCC Open card offers a qualifier or a final. Facts are kept as found;
## since the Hallmark redesign (07/12/2026) they are sentence case and joined
## by commas, never by middle dots.
const EVENTS: Array[Dictionary] = [
	{
		"ruleset": "ufc_bjj",
		"org": "UFC BJJ",
		"title": "UFC BJJ Fight Night",
		"format": "3 rounds × 5:00, 1:00 rest",
		"scoring": "10-point must, closed scoring, 3 judges",
		"venue": "The Bowl",
		"stream": "ufc_fight_pass",
		"playable": true
	},
	{
		"ruleset": "ibjjf_open",
		"org": "IBJJF",
		"title": "IBJJF Rio No-Gi Open",
		"format": "1 × 10:00, black belt adult",
		"scoring": "Points, advantages and penalties; heel hooks legal",
		"venue": "Convention hall, mat 08",
		"stream": "youtube",
		"playable": true,
		"art": "res://assets/career/events/ibjjf_open.png"
	},
	{
		"ruleset": BoutRules.ADCC_OPEN,
		"org": "ADCC",
		"title": "ADCC Open",
		"format": "6:00 qualifier, 8:00 final",
		"scoring": "3-second control, positive and negative points",
		"venue": "ADCC gym, mat 03",
		"stream": "flograppling",
		"playable": true
	},
	{
		"ruleset": BoutRules.ADCC_WORLDS,
		"org": "ADCC",
		"title": "ADCC World Championship",
		"format": "10:00 qualifier, 20:00 final or superfight",
		"scoring": "3-second control, positive and negative points",
		"venue": "World Championship stadium",
		"stream": "flograppling",
		"playable": true
	},
	{
		"ruleset": BoutRules.UFC_OPENS,
		"org": "UFC BJJ",
		"title": "UFC BJJ Opens",
		"format": "1 × 6:00; final 6:00 sub-only + 4:00 overtime",
		"scoring": "Points after 3 s, negative points, last point breaks ties",
		"venue": "Arena floor, octagon 2",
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
## Hallmark redesign (07/12/2026): the venue's photograph fills the screen,
## the events are a list on the desk at the left and the focused one's facts
## sit at the lower right as a definition list.
const LIST_WIDTH: float = 620.0
const LOGO_SIZE: Vector2 = Vector2(112.0, 52.0)
const DETAIL_X: float = 820.0
const DETAIL_WIDTH: float = 1920.0 - DETAIL_X - UiTokens.SAFE_X
const VENUE_ART_DIR: String = "res://assets/presentation/venues/"
const VENUE_ART: Dictionary = {
	"ufc_bjj": "ufc_bjj_bowl.jpg",
	"ufc_bjj_title": "ufc_bjj_bowl.jpg",
	"ibjjf_open": "ibjjf_hall.jpg",
	"ibjjf_grand_slam": "ibjjf_hall.jpg",
	"ufc_bjj_opens": "ufc_bjj_opens.jpg",  # print of the game's venue (tools/capture_venue_art.gd)
	"ufc_bjj_opens_final": "ufc_bjj_opens.jpg",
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
	var backdrop: Control = UiKit.backdrop(self, null, 0.7)
	picture = backdrop.get_child(1) as TextureRect
	UiKit.bottom_scrim(backdrop, 380.0)
	var column: VBoxContainer = VBoxContainer.new()
	column.add_theme_constant_override("separation", 0)
	column.position = Vector2(UiTokens.SAFE_X, UiTokens.SAFE_Y + 24.0)
	column.size = Vector2(LIST_WIDTH, 0.0)
	add_child(column)
	var heading: Label = UiKit.screen_title("Events showcase")
	heading.custom_minimum_size = Vector2(LIST_WIDTH, 104.0)
	column.add_child(heading)
	for index: int in range(EVENTS.size()):
		column.add_child(UiTokens.rule(LIST_WIDTH))
		column.add_child(_card(index))
	detail = VBoxContainer.new()
	detail.add_theme_constant_override("separation", int(UiTokens.SPACE_MD))
	detail.position = Vector2(DETAIL_X, 520.0)
	detail.size = Vector2(DETAIL_WIDTH, 0.0)
	add_child(detail)
	var prompts: RichTextLabel = UiKit.prompt_bar([["D-PAD", "Choose event"], ["✕", "Fight"], ["○", "Back"]])
	prompts.fit_content = false
	prompts.position = Vector2(UiTokens.SAFE_X, 1080.0 - UiTokens.SAFE_Y - 48.0)
	prompts.size = Vector2(1100.0, 48.0)
	add_child(prompts)
	cards[0].grab_focus()


static func venue_art(ruleset: String) -> String:
	## Path of the venue picture of a ruleset ("" = no venue built yet).
	if BoutRules.named(ruleset).venue == BoutRules.VENUE_ADCC_WORLDS:
		return "res://assets/venues/adcc/worlds_stadium.webp"
	if BoutRules.named(ruleset).is_adcc():
		return "res://assets/venues/adcc/adcc_gym.webp"
	return VENUE_ART_DIR + str(VENUE_ART[ruleset]) if VENUE_ART.has(ruleset) else ""


func _card(index: int) -> Button:
	## One list row: the event's mark and its name; the cream plate on focus.
	var entry: Dictionary = EVENTS[index]
	var button: Button = UiKit.menu_row("", LIST_WIDTH)
	button.custom_minimum_size.y = 80.0
	var row: HBoxContainer = CareerStyle.hbox(int(UiTokens.SPACE_LG))
	row.position = Vector2(UiTokens.SPACE_LG, 14.0)
	row.size = Vector2(LIST_WIDTH - UiTokens.SPACE_LG * 2.0, 52.0)
	button.add_child(row)
	row.add_child(event_mark(entry, LOGO_SIZE))
	var name_label: Label = UiTokens.text(str(entry["title"]), UiTokens.LEAD, UiTokens.INK, 600)
	name_label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	name_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row.add_child(name_label)
	button.focus_entered.connect(func() -> void: name_label.add_theme_color_override("font_color", UiTokens.ACCENT_INK))
	button.focus_exited.connect(func() -> void: name_label.add_theme_color_override("font_color", UiTokens.INK))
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
	var logos: HBoxContainer = CareerStyle.hbox(int(UiTokens.SPACE_XL))
	logos.add_child(event_mark(entry, Vector2(200.0, 100.0)))
	logos.add_child(CareerStyle.logo(str(CareerCatalog.STREAMS[str(entry["stream"])]["logo"]), Vector2(170.0, 64.0)))
	detail.add_child(logos)
	detail.add_child(UiTokens.head(str(entry["title"]), UiTokens.DISPLAY, UiTokens.INK, 700))
	var facts: GridContainer = GridContainer.new()
	facts.columns = 2
	facts.add_theme_constant_override("h_separation", int(UiTokens.SPACE_LG))
	facts.add_theme_constant_override("v_separation", int(UiTokens.SPACE_XS))
	detail.add_child(facts)
	_fact(facts, "Format", str(entry["format"]))
	_fact(facts, "Scoring", str(entry["scoring"]))
	_fact(facts, "Venue", str(entry["venue"]))
	_fact(facts, "Stream", str(CareerCatalog.STREAMS[str(entry["stream"])]["name"]))
	detail.add_child(_action_line(entry))


func _fact(facts: GridContainer, term: String, value: String) -> void:
	## One <dt>/<dd> pair: the term muted, the value in ink and wrapping.
	var key: Label = UiTokens.text(term, UiTokens.BODY, UiTokens.MUTED, 500)
	key.custom_minimum_size = Vector2(160.0, 0.0)
	facts.add_child(key)
	facts.add_child(UiTokens.wrapped(value, UiTokens.BODY, UiTokens.INK, DETAIL_WIDTH - 200.0))


func _action_line(entry: Dictionary) -> Control:
	## What ✕ (and △ where the event has stages) does for the focused event.
	var line: Array = []
	if entry["ruleset"] == BoutRules.ADCC_WORLDS:
		var rules: BoutRules = BoutRules.named(WORLD_FORMATS[world_format])
		var stage: String = rules.event_title.get_slice(" · ", 1)
		line.append(["△", "%s, %s, %d:00" % [stage, rules.mat_label, int(rules.round_seconds / 60)]])
	elif entry["ruleset"] == BoutRules.UFC_OPENS:
		line.append(["△", "Gold medal final, 6:00 sub-only + 4:00 overtime" if opens_final else "Bracket match, 6:00 points"])
	elif BoutRules.named(str(entry["ruleset"])).is_adcc():
		line.append(["△", "Final, 8:00 + 4:00 overtime" if adcc_final else "Qualifier, 6:00 + 3:00 overtime"])
	if not bool(entry["playable"]):
		return UiTokens.text("Ruleset in development, coming soon", UiTokens.LEAD, UiTokens.WARNING, 600)
	line.append(["✕", "Fight this event"])
	var action: RichTextLabel = UiKit.prompt_bar(line, UiTokens.LEAD)
	action.add_theme_color_override("default_color", UiTokens.INK)
	return action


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
	var triangle: bool = event is InputEventJoypadButton and event.button_index == JOY_BUTTON_Y and event.pressed
	if event.is_action_pressed(&"ui_cancel"):
		get_viewport().set_input_as_handled()
		closed.emit()
	elif triangle and EVENTS[focused]["ruleset"] == BoutRules.UFC_OPENS:
		get_viewport().set_input_as_handled()
		opens_final = not opens_final
		show_detail(focused)
	elif (
		triangle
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
