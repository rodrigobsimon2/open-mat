class_name CareerLoading
extends Control
## Fight-day LOADING SCREEN (matchup + soundtrack): organization and stream
## logos, event and round, both fighters with gym and overall, and a progress
## bar while CareerHub waits CareerHub.LOADING_SECONDS before the arena.
## Example: hub.add_child(CareerLoading.create(session))

var bar_fill: ColorRect
var _time: float = 0.0


static func create(session: CareerSession) -> CareerLoading:
	var screen: CareerLoading = CareerLoading.new()
	screen.name = "CareerLoading"
	screen.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	screen._build(session)
	return screen


func _build(session: CareerSession) -> void:
	var back: ColorRect = ColorRect.new()
	back.color = Color(0.03, 0.035, 0.05)
	back.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(back)
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(session.event_id)
	var rival: CareerTournament.Entrant = session.cup.next_opponent()
	var column: VBoxContainer = CareerStyle.vbox(22)
	column.alignment = BoxContainer.ALIGNMENT_CENTER
	column.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(column)
	var logos: HBoxContainer = CareerStyle.hbox(60)
	logos.alignment = BoxContainer.ALIGNMENT_CENTER
	logos.add_child(CareerStyle.event_mark(event, Vector2(320.0, 320.0)))
	logos.add_child(CareerStyle.logo(str(CareerCatalog.STREAMS[event.stream]["logo"]), Vector2(240.0, 120.0)))
	column.add_child(logos)
	column.add_child(BroadcastStyle.label("%s  ·  %s  ·  %s" % [event.name, session.profile.event_weight_class(event.org), session.cup.round_title()], 30, CareerStyle.TEXT, true))
	var names: String = "%s (%d)     VS     %s (%d)" % [session.athlete_name().to_upper(), session.overall(), rival.name.to_upper(), rival.overall]
	column.add_child(BroadcastStyle.label(names, 44, CareerStyle.TEXT, true))
	column.add_child(BroadcastStyle.label("%s  ·  %s" % [str(session.state.gym()["name"]).to_upper(), rival.gym.to_upper()], 22, CareerStyle.MUTED, true))
	var track: ColorRect = ColorRect.new()
	track.color = Color(0.2, 0.21, 0.24)
	track.custom_minimum_size = Vector2(980.0, 16.0)
	track.size_flags_horizontal = Control.SIZE_SHRINK_CENTER
	column.add_child(track)
	bar_fill = ColorRect.new()
	bar_fill.color = CareerStyle.BLUE
	bar_fill.size = Vector2(0.0, 16.0)
	track.add_child(bar_fill)
	column.add_child(BroadcastStyle.label("STARTING STAMINA CEILING %d%%" % roundi(session.cup.stamina_ceiling * 100.0), 20, CareerStyle.AMBER, true))


func _process(delta: float) -> void:
	_time += delta
	bar_fill.size.x = 980.0 * smoothstep(0.0, 1.0, clampf(_time / CareerHub.LOADING_SECONDS, 0.0, 1.0))
