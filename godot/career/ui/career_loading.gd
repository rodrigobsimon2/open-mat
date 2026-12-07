class_name CareerLoading
extends Control
## Fight-day LOADING SCREEN (matchup + soundtrack), career UI v2: the face-off
## photo full screen under a dark wash, the event banner and stream, the two
## fighters on diagonal plates like the header's (name, academy, OVR) with VS
## between them, the round, and a cyan progress bar while CareerHub waits
## CareerHub.LOADING_SECONDS before the arena. Photo: loading-face-off.
## Example: hub.add_child(CareerLoading.create(session))

const BAR_WIDTH: float = 980.0
const PLATE_SIZE: Vector2 = Vector2(640.0, 132.0)

var bar_fill: ColorRect
var _time: float = 0.0


static func create(session: CareerSession) -> CareerLoading:
	var screen: CareerLoading = CareerLoading.new()
	screen.name = "CareerLoading"
	screen.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	screen._build(session)
	return screen


func _build(session: CareerSession) -> void:
	CareerFifa.backdrop(self, "loading-face-off.jpg", Vector2(0.5, 0.35), Color(UiTokens.PAPER, 0.78), 180.0)
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(session.event_id)
	var rival: CareerTournament.Entrant = session.cup.next_opponent()
	var top: HBoxContainer = CareerFifa.row(40)
	top.alignment = BoxContainer.ALIGNMENT_CENTER
	top.add_child(CareerStyle.event_mark(event, Vector2(200.0, 200.0)))
	top.add_child(CareerStyle.logo(str(CareerCatalog.STREAMS[event.stream]["logo"]), Vector2(220.0, 90.0)))
	CareerFifa.place(self, top, Vector2(0.0, 90.0), Vector2(1920.0, 200.0))
	var heading: Label = CareerFifa.title("%s, %s, %s" % [LocalText.proper(event.name), LocalText.label(LocalText.division(event.division(session.profile))), LocalText.label(session.cup.round_title())], 34, UiTokens.INK, 700)
	heading.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	CareerFifa.place(self, heading, Vector2(0.0, 318.0), Vector2(1920.0, 44.0))
	var blue: String = str(session.state.gym()["name"])
	_plate(Vector2(960.0 - PLATE_SIZE.x - 70.0, 420.0), session.athlete_name(), blue, session.overall(), true)
	_plate(Vector2(960.0 + 70.0, 420.0), rival.name, rival.gym, rival.overall, false)
	var versus: Label = CareerFifa.title("VS", 72, UiTokens.MUTED, 700, true)
	versus.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	versus.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	CareerFifa.place(self, versus, Vector2(890.0, 420.0), Vector2(140.0, PLATE_SIZE.y))
	var track: ColorRect = ColorRect.new()
	track.color = Color(UiTokens.INK, 0.18)
	CareerFifa.place(self, track, Vector2(960.0 - BAR_WIDTH * 0.5, 680.0), Vector2(BAR_WIDTH, 8.0))
	bar_fill = ColorRect.new()
	bar_fill.color = UiTokens.INK
	bar_fill.size = Vector2(0.0, 8.0)
	track.add_child(bar_fill)
	var ceiling: Label = CareerFifa.title(LocalText.message("STARTING STAMINA CEILING %d%%") % roundi(session.cup.stamina_ceiling * 100.0), 24, CareerStyle.AMBER if session.cup.stamina_ceiling < 0.9 else UiTokens.INK, 700)
	ceiling.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	CareerFifa.place(self, ceiling, Vector2(0.0, 708.0), Vector2(1920.0, 32.0))


func _plate(at: Vector2, name: String, gym: String, overall: int, left_side: bool) -> void:
	var plate: CareerHeader.SlantPlate = CareerHeader.SlantPlate.new()
	plate.cut_right = left_side
	plate.cut_px = 60.0
	plate.position = at
	plate.size = PLATE_SIZE
	plate.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(plate)
	var inset: float = 26.0 if left_side else 90.0
	var name_label: Label = CareerFifa.title(name, 46, UiTokens.INK, 800)
	name_label.clip_text = true
	CareerFifa.place(plate, name_label, Vector2(inset, 14.0), Vector2(PLATE_SIZE.x - 210.0, 56.0))
	CareerFifa.place(plate, CareerFifa.body(gym, 18, CareerFifa.MUTED_DARK, 600), Vector2(inset, 76.0), Vector2(PLATE_SIZE.x - 210.0, 26.0))
	var ovr: Control = CareerFifa.panel(Vector2(96.0, PLATE_SIZE.y), CareerFifa.OVR_GREY)
	CareerFifa.place(plate, ovr, Vector2(PLATE_SIZE.x - 170.0 if left_side else PLATE_SIZE.x - 110.0, 0.0))
	var caption: Label = CareerFifa.title("OVR", 18, Color(UiTokens.INK, 0.8), 700)
	caption.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	CareerFifa.place(ovr, caption, Vector2(0.0, 16.0), Vector2(96.0, 22.0))
	var value: Label = CareerFifa.title(str(overall), 56, UiTokens.INK, 800)
	value.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	CareerFifa.place(ovr, value, Vector2(0.0, 40.0), Vector2(96.0, 66.0))


func _process(delta: float) -> void:
	_time += delta
	bar_fill.size.x = BAR_WIDTH * smoothstep(0.0, 1.0, clampf(_time / CareerHub.LOADING_SECONDS, 0.0, 1.0))
