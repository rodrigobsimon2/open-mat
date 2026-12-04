class_name CareerWeekSim
extends CareerModal
## SIMULATING WEEK n (operator, 30/11/2026: "sempre que for avançar uma semana
## faça meio que uma simulação, tá saindo só um tooltip na tela branco"), in
## the spirit of FIFA's career sim screen. The week is already applied
## (CareerSession.advance_week); this screen plays it back:
## - the seven days light up one by one (blocks: MON–TUE, WED–THU, FRI–SAT,
##   SUNDAY rest), each finished block logs what it gave;
## - cash, hype, fatigue and skill points count from the old values to the
##   new ones while the days run, and energy drains as the blocks spend it
##   (it refills for the next week);
## - at the end, WEEK COMPLETE with what reached the inbox, injuries and the
##   new date. ✕ skips the playback, then continues (the month-end report
##   follows when the week closed the month).
## Example: hub.open_modal(CareerWeekSim.create(hub, CareerWeekSim.Snapshot.take(session), report))

const DAY_SEC: float = 0.5
const DAYS: PackedStringArray = ["MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"]
## Days of each camp block (slot 0: MON–TUE ...); SUNDAY is the rest day.
const SLOT_DAYS: Array = [[0, 1], [2, 3], [4, 5]]
const WIDTH: float = 1400.0
const LOG_COLOR: Color = Color(0.86, 0.89, 0.95)
## Operator's photo for the camp/week sim (30/11/2026): athletes sitting on the
## mat between rounds; the focal point keeps their faces in the strip.
const PHOTO: String = "camp-week-sim.jpg"
const PHOTO_FOCAL: Vector2 = Vector2(0.5, 0.36)


class Snapshot:
	extends RefCounted
	## The career right before the week runs (and the plan being run).
	var label: String = ""
	var month: int = 0
	var cash: int = 0
	var hype: int = 0
	var fatigue: int = 0
	## Energy at the start of the week and what the planned blocks leave.
	var energy: int = 0
	var energy_left: int = 0
	var skill_points: int = 0
	var feed_size: int = 0
	var invites: int = 0
	var injured: bool = false
	## One entry per block: {"days": [first, last], "name": String, "line": String}.
	var blocks: Array[Dictionary] = []

	static func take(session: CareerSession) -> Snapshot:
		var shot: Snapshot = Snapshot.new()
		var state: CareerState = session.state
		shot.label = LocalText.message("WEEK %d · %s %d") % [state.week, LocalText.message(CareerCalendar.month_name(state.month)), state.year]
		shot.month = state.month
		shot.cash = state.cash
		shot.hype = state.hype
		shot.fatigue = state.monthly_fatigue
		shot.energy = state.weekly_energy
		shot.energy_left = CareerWeek.planned_energy(state)
		shot.skill_points = session.profile.skill_points
		shot.feed_size = state.feed.size()
		shot.invites = state.invites.size()
		shot.injured = state.injured
		shot.blocks = plan(state)
		return shot

	static func plan(state: CareerState) -> Array[Dictionary]:
		## What each block of the week does, merged when one activity takes
		## all three (instructional).
		var out: Array[Dictionary] = []
		var event: CareerCalendar.CareerEvent = CareerWeek.week_event(state)
		for index: int in range(CareerState.SLOT_COUNT):
			var action_id: String = state.slots[index]
			var days: Array = SLOT_DAYS[index]
			if not out.is_empty() and not action_id.is_empty() and str(out[-1].get("id", "")) == action_id \
					and int(CareerCatalog.action(action_id).get("slots", 1)) > 1:
				out[-1]["days"] = [int(out[-1]["days"][0]), int(days[1])]
				continue
			var entry: Dictionary = {"id": action_id, "days": days.duplicate()}
			if action_id == CareerWeek.TEACHING_MARK:
				entry["name"] = "TEACHING AT THE GYM"
				entry["line"] = "No gym fee this month"
			elif action_id.is_empty():
				entry["name"] = "FREE BLOCK"
				entry["line"] = "Nothing planned"
			else:
				var action: Dictionary = CareerCatalog.action(action_id)
				entry["name"] = str(action.get("name", action_id)).to_upper()
				entry["line"] = CareerTrainingTab.delta_text(CareerWeek.preview(state, action))
			out.append(entry)
		if event != null:
			out.append({"id": "event", "days": [5, 5], "name": "EVENT WEEKEND", "line": "%s · -%d ENERGY" % [event.name, CareerWeek.EVENT_ENERGY]})
		return out


var before: Snapshot
var report: CareerWeek.MonthReport
## Event week: the sim plays the camp only (the date stays) and CONTINUE opens
## FIGHT DAY (CareerHub.advance_or_fight).
var camp_only: bool = false
var elapsed: float = 0.0
var finished: bool = false
var day_tiles: Array[Control] = []
var log_box: VBoxContainer
var counters: Dictionary = {}
var progress: Control
var progress_fill: ColorRect
var continue_button: Button
var news_box: VBoxContainer
var _logged: Dictionary = {}


static func create(owner_hub: CareerHub, snapshot: Snapshot, month_report: CareerWeek.MonthReport, camp: bool = false) -> CareerWeekSim:
	var modal: CareerWeekSim = CareerWeekSim.new()
	modal.before = snapshot
	modal.report = month_report
	modal.camp_only = camp
	modal.closable = false
	modal.setup(
		owner_hub, "%s · %s" % ["FIGHT CAMP" if camp else "SIMULATING", snapshot.label], WIDTH, CareerFifa.RED, PHOTO, PHOTO_FOCAL
	)
	return modal


static func total_sec() -> float:
	return DAY_SEC * DAYS.size()


func build() -> void:
	body.add_theme_constant_override("separation", 16)
	body.add_child(_day_strip())
	progress = CareerFifa.bar(Vector2(WIDTH - 44.0, 6.0), 0.0, CareerFifa.WHITE, Color(1, 1, 1, 0.15))
	progress.custom_minimum_size = Vector2(WIDTH - 44.0, 6.0)
	progress_fill = progress.get_child(0) as ColorRect if progress.get_child_count() > 0 else null
	body.add_child(progress)
	var split: HBoxContainer = CareerStyle.hbox(28)
	body.add_child(split)
	var left: VBoxContainer = CareerStyle.vbox(8)
	left.custom_minimum_size = Vector2((WIDTH - 44.0) * 0.6, 250.0)
	split.add_child(left)
	left.add_child(CareerFifa.title("CAMP LOG", 22, CareerFifa.MUTED_LIGHT, 700))
	log_box = CareerStyle.vbox(6)
	left.add_child(log_box)
	news_box = CareerStyle.vbox(6)
	left.add_child(news_box)
	split.add_child(_counter_column())
	continue_button = CareerFifa.option("✕  SKIP SIMULATION", CareerFifa.RED, 380.0)
	continue_button.size_flags_horizontal = Control.SIZE_SHRINK_CENTER
	continue_button.pressed.connect(_on_continue)
	body.add_child(continue_button)
	_apply(0.0)


func _day_strip() -> Control:
	var strip: HBoxContainer = CareerStyle.hbox(8)
	var width: float = (WIDTH - 44.0 - 8.0 * 6.0) / DAYS.size()
	for index: int in range(DAYS.size()):
		var tile: Control = CareerFifa.panel(Vector2(width, 84.0), Color(1, 1, 1, 0.06))
		tile.custom_minimum_size = Vector2(width, 84.0)
		CareerFifa.place(tile, CareerFifa.title(DAYS[index], 24, Color.WHITE, 800), Vector2(14.0, 8.0))
		# Short name on the tile ("HEAVY SPARRING / OPEN MAT" -> "HEAVY SPARRING");
		# the log keeps the full one.
		var block: String = "REST DAY" if index == 6 else _block_name(index).get_slice(" / ", 0).get_slice(" (", 0)
		var caption: Label = CareerFifa.body(block, 14, CareerFifa.MUTED_LIGHT, 700)
		caption.clip_text = true
		CareerFifa.place(tile, caption, Vector2(14.0, 46.0), Vector2(width - 24.0, 24.0))
		strip.add_child(tile)
		day_tiles.append(tile)
	return strip


func _block_name(day: int) -> String:
	for block: Dictionary in before.blocks:
		if day >= int(block["days"][0]) and day <= int(block["days"][1]):
			return str(block["name"])
	return ""


func _counter_column() -> Control:
	var column: VBoxContainer = CareerStyle.vbox(10)
	column.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	column.add_child(CareerFifa.title("THIS WEEK", 22, CareerFifa.MUTED_LIGHT, 700))
	var state: CareerState = hub.session.state
	for row: Array in [
		["cash", "CASH", before.cash, state.cash],
		["hype", "HYPE", before.hype, state.hype],
		["energy", "ENERGY", before.energy, before.energy_left],
		["fatigue", "FATIGUE", before.fatigue, state.monthly_fatigue],
		["sp", "SKILL POINTS", before.skill_points, hub.session.profile.skill_points],
	]:
		var line: HBoxContainer = CareerStyle.hbox(10)
		var key: Label = CareerFifa.title(str(row[1]), 24, Color.WHITE, 700)
		key.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		line.add_child(key)
		var value: Label = CareerFifa.title("", 30, Color.WHITE, 800)
		value.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
		value.custom_minimum_size = Vector2(150.0, 0.0)
		line.add_child(value)
		var change: Label = CareerFifa.title("", 20, CareerFifa.MUTED_LIGHT, 700)
		change.custom_minimum_size = Vector2(90.0, 0.0)
		change.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
		line.add_child(change)
		column.add_child(line)
		counters[row[0]] = {"from": int(row[2]), "to": int(row[3]), "value": value, "change": change}
	return column


func _process(delta: float) -> void:
	if finished:
		return
	elapsed += delta
	_apply(minf(elapsed / total_sec(), 1.0))
	if elapsed >= total_sec():
		_finish()


func _apply(share: float) -> void:
	## Playback at `share` (0..1) of the week.
	var day_float: float = share * DAYS.size()
	for index: int in range(day_tiles.size()):
		var done: bool = day_float >= index + 1.0 or finished
		var current: bool = not done and day_float >= index
		var fill: Color = Color(1, 1, 1, 0.06)
		if done:
			fill = CareerFifa.NAVY
		if current:
			fill = CareerFifa.RED
		(day_tiles[index] as Panel).add_theme_stylebox_override("panel", CareerFifa.flat(fill))
	for block_index: int in range(before.blocks.size()):
		var block: Dictionary = before.blocks[block_index]
		if (day_float >= int(block["days"][1]) + 1.0 or finished) and not _logged.has(block_index):
			_logged[block_index] = true
			_log_block(block)
	for key: String in counters:
		var entry: Dictionary = counters[key]
		var shown: int = roundi(lerpf(float(entry["from"]), float(entry["to"]), share))
		(entry["value"] as Label).text = CareerStyle.money(shown) if key == "cash" else CareerHeader._thousands(shown)
		var diff: int = shown - int(entry["from"])
		var label: Label = entry["change"]
		label.text = "" if diff == 0 else (("+$" if diff > 0 else "-$") + str(absi(diff)) if key == "cash" else CareerStyle.signed(diff))
		var good: bool = diff < 0 if key == "fatigue" else diff > 0
		label.add_theme_color_override("font_color", CareerStyle.GREEN if good else (CareerStyle.AMBER if diff != 0 else CareerFifa.MUTED_LIGHT))
	if progress_fill != null:
		progress_fill.size.x = (WIDTH - 44.0) * share


func _log_block(block: Dictionary) -> void:
	var first: String = DAYS[int(block["days"][0])]
	var last: String = DAYS[int(block["days"][1])]
	var period: String = "WEEKEND" if block["id"] == "event" else "%s–%s" % [first, last]
	var line: Label = CareerFifa.body("%s  ·  %s  ·  %s" % [period, block["name"], block["line"]], 17, LOG_COLOR, 600)
	line.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	line.custom_minimum_size = Vector2((WIDTH - 44.0) * 0.6, 0.0)
	log_box.add_child(line)


func _finish() -> void:
	finished = true
	elapsed = total_sec()
	_apply(1.0)
	var state: CareerState = hub.session.state
	var event: CareerCalendar.CareerEvent = hub.session.fight_event()
	var heading: String = LocalText.message("WEEK COMPLETE · NOW WEEK %d · %s %d") % [state.week, LocalText.message(CareerCalendar.month_name(state.month)), state.year]
	if camp_only and event != null:
		heading = LocalText.message("CAMP COMPLETE · NEXT: %s") % event.name
	news_box.add_child(CareerFifa.title(heading, 22, Color.WHITE, 800))
	for line: String in news(before, hub.session, camp_only):
		news_box.add_child(CareerFifa.body(line, 17, CareerStyle.AMBER if line.begins_with("⚠") else LOG_COLOR, 600))
	continue_button.text = "FIGHT DAY" if camp_only else "CONTINUE"
	closable = true
	continue_button.grab_focus()


static func news(snapshot: Snapshot, session: CareerSession, camp: bool = false) -> PackedStringArray:
	## What happened besides the blocks: inbox, invites, injury, month close.
	var state: CareerState = session.state
	var out: PackedStringArray = []
	var posts: int = state.feed.size() - snapshot.feed_size
	if posts > 0:
		out.append("%d new post%s in the inbox" % [posts, "" if posts == 1 else "s"])
	var invites: int = state.invites.size() - snapshot.invites
	if invites > 0:
		out.append(LocalText.message("%d new invite%s waiting in the OFFICE") % [invites, "" if invites == 1 else "s"])
	if state.injured and not snapshot.injured:
		out.append("⚠ Training injury: book physio before your next event")
	elif snapshot.injured and not state.injured:
		out.append("Injury cleared")
	if camp:
		if state.monthly_fatigue >= 50:
			out.append("⚠ Fatigue %d: your stamina starts lower on fight day" % state.monthly_fatigue)
		out.append("Every bout adds +%d fatigue for the rest of the month" % CareerWeek.BOUT_FATIGUE)
	elif snapshot.energy_left < CareerState.FULL_ENERGY:
		out.append("Energy back to %d for the new week" % CareerState.FULL_ENERGY)
	if state.month != snapshot.month:
		out.append("Month closed: see the month-end report")
	return out


func _on_continue() -> void:
	if not finished:
		_finish()
		return
	close()


func secondary() -> void:
	_on_continue()


func close() -> void:
	var owner: CareerHub = hub
	var month: CareerWeek.MonthReport = report
	var to_fight: bool = camp_only
	super.close()
	if owner == null:
		return
	if to_fight and owner.session.fight_ready():
		owner.open_fight_day(false)
	elif month != null:
		owner.open_modal(CareerMonthReport.create(owner, month))


func focus_default() -> void:
	if continue_button != null:
		continue_button.grab_focus()
