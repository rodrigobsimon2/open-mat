class_name EventShowcase
extends Control
## EVENTS SHOWCASE: pick the event of the next bout from the main menu
## (operator 29/11/2026: "escolher o evento que vamos lutar no menu principal").
## A row of event cards (D-pad ◀ ▶) and a detail panel of the focused one:
## organization and stream logos, format, scoring, venue. ✕ fights it, ○ goes
## back. ADCC and ONE show as COMING SOON until their rulesets exist.
## Example: var picker := EventShowcase.new(); picker.picked.connect(func(r): print(r))

signal picked(ruleset: String)
signal closed

const EVENTS: Array[Dictionary] = [
	{"ruleset": "ufc_bjj", "org": "UFC BJJ", "title": "UFC BJJ FIGHT NIGHT", "format": "3 ROUNDS × 5:00  ·  1:00 REST", "scoring": "10-POINT MUST  ·  CLOSED SCORING  ·  3 JUDGES", "venue": "THE BOWL", "stream": "ufc_fight_pass", "playable": true},
	{"ruleset": "ufc_bjj_title", "org": "UFC BJJ", "title": "UFC BJJ TITLE BOUT", "format": "3 × 5:00  +  3:00 CHAMPIONSHIP ROUND IF DRAWN", "scoring": "10-POINT MUST  ·  CLOSED SCORING  ·  BELT ON THE LINE", "venue": "THE BOWL", "stream": "ufc_fight_pass", "playable": true},
	{"ruleset": "ibjjf_open", "org": "IBJJF", "title": "IBJJF RIO NO-GI OPEN", "format": "1 × 10:00  ·  BLACK BELT ADULT", "scoring": "POINTS  ·  ADVANTAGES  ·  PENALTIES  ·  HEEL HOOKS LEGAL", "venue": "CONVENTION HALL  ·  MAT 08", "stream": "youtube", "playable": true},
	{"ruleset": "ibjjf_grand_slam", "org": "IBJJF", "title": "IBJJF PAN NO-GI CHAMPIONSHIP", "format": "1 × 10:00  ·  GRAND SLAM (4★)", "scoring": "POINTS  ·  ADVANTAGES  ·  PENALTIES  ·  HEEL HOOKS LEGAL", "venue": "CONVENTION HALL  ·  MAT 08", "stream": "flograppling", "playable": true},
	{"ruleset": "adcc", "org": "ADCC", "title": "ADCC WORLD CHAMPIONSHIP", "format": "10:00  ·  20:00 FINAL  ·  OVERTIME", "scoring": "NO POINTS 1ST HALF  ·  -1 GUARD PULL", "venue": "ELEVATED SQUARE MAT", "stream": "flograppling", "playable": false},
	{"ruleset": "one", "org": "ONE", "title": "ONE FIGHT NIGHT: GRAPPLING", "format": "1 × 10:00  ·  RING", "scoring": "NO POINTS  ·  YELLOW CARD  ·  HYDRATION TEST", "venue": "CIRCLE RING", "stream": "prime_video", "playable": false},
]
const CARD_SIZE: Vector2 = Vector2(270.0, 210.0)

var cards: Array[Button] = []
var focused: int = 0
var detail: VBoxContainer
var _detail_width: float = 1500.0


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	var dim: ColorRect = ColorRect.new()
	dim.color = Color(0.02, 0.025, 0.035, 0.9)
	dim.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(dim)
	var column: VBoxContainer = CareerStyle.vbox(22)
	column.position = Vector2(110.0, 90.0)
	column.size = Vector2(1700.0, 900.0)
	add_child(column)
	column.add_child(CareerStyle.header("EVENTS SHOWCASE  ·  CHOOSE YOUR EVENT", CareerStyle.FOCUS, 1700.0))
	var row: HBoxContainer = CareerStyle.hbox(16)
	column.add_child(row)
	for index: int in range(EVENTS.size()):
		row.add_child(_card(index))
	var panel: PanelContainer = CareerStyle.panel(Vector2(1700.0, 420.0))
	column.add_child(panel)
	detail = CareerStyle.vbox(14)
	panel.add_child(detail)
	column.add_child(CareerStyle.label("◀ ▶  CHOOSE EVENT     ✕  FIGHT     ○  BACK", 20, CareerStyle.MUTED, true))
	cards[0].grab_focus()


func _card(index: int) -> Button:
	var entry: Dictionary = EVENTS[index]
	var button: Button = CareerStyle.card_button(CARD_SIZE)
	var stack: VBoxContainer = CareerStyle.vbox(10)
	stack.position = Vector2(14.0, 14.0)
	stack.size = CARD_SIZE - Vector2(28.0, 28.0)
	button.add_child(stack)
	stack.add_child(CareerStyle.org_mark(str(entry["org"]), Vector2(CARD_SIZE.x - 28.0, 96.0)))
	stack.add_child(CareerStyle.wrap(str(entry["title"]), 19, CareerStyle.TEXT, CARD_SIZE.x - 28.0))
	var playable: bool = bool(entry["playable"])
	stack.add_child(CareerBadge.tag("PLAYABLE" if playable else "COMING SOON", CareerStyle.GREEN.darkened(0.2) if playable else CareerStyle.DIM, Vector2(150.0, 24.0)))
	if not playable:
		button.modulate = Color(1, 1, 1, 0.6)
	CareerStyle.ignore_mouse(button)
	button.focus_entered.connect(show_detail.bind(index))
	button.pressed.connect(choose.bind(index))
	cards.append(button)
	return button


func show_detail(index: int) -> void:
	focused = index
	for child: Node in detail.get_children():
		detail.remove_child(child)
		child.queue_free()
	var entry: Dictionary = EVENTS[index]
	var logos: HBoxContainer = CareerStyle.hbox(40)
	logos.add_child(CareerStyle.org_mark(str(entry["org"]), Vector2(300.0, 130.0)))
	logos.add_child(CareerStyle.logo(str(CareerCatalog.STREAMS[str(entry["stream"])]["logo"]), Vector2(240.0, 100.0)))
	detail.add_child(logos)
	detail.add_child(CareerStyle.label(str(entry["title"]), 40, CareerStyle.TEXT, true))
	detail.add_child(CareerStyle.label("FORMAT:  " + str(entry["format"]), 22, CareerStyle.TEXT, true))
	detail.add_child(CareerStyle.label("SCORING:  " + str(entry["scoring"]), 22, CareerStyle.TEXT, true))
	detail.add_child(CareerStyle.label("VENUE:  %s   ·   STREAM: %s" % [entry["venue"], str(CareerCatalog.STREAMS[str(entry["stream"])]["name"]).to_upper()], 22, CareerStyle.MUTED, true))
	var playable: bool = bool(entry["playable"])
	detail.add_child(CareerStyle.label("✕  FIGHT THIS EVENT" if playable else "RULESET IN DEVELOPMENT — COMING SOON", 26, CareerStyle.FOCUS if playable else CareerStyle.AMBER, true))


func choose(index: int) -> void:
	if not bool(EVENTS[index]["playable"]):
		return
	picked.emit(str(EVENTS[index]["ruleset"]))


func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed(&"ui_cancel"):
		get_viewport().set_input_as_handled()
		closed.emit()


static func index_of(ruleset: String) -> int:
	for index: int in range(EVENTS.size()):
		if str(EVENTS[index]["ruleset"]) == ruleset:
			return index
	return 0
