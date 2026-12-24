class_name CareerRecordModal
extends CareerModal
## The fight record as a sheet of statistics (operator 14/12/2026: "o jeito que está hoje
## está embolado, eu quero tipo estatísticas, quero que fique mais analítico"; redesign by
## the Hallmark, app-screen rules, review by the Impeccable). Three bands: the figures of
## the career, five small readings (form, how the wins and the losses came, by
## organisation, a bout's averages against the rival's) and the table of bouts, newest
## first, which the D-pad walks. Numbers come from CareerRecordStats; a reading with no
## bout behind it says so instead of drawing an empty chart.
## Example: hub.open_modal(CareerRecordModal.create(hub))

const WIDTH: float = 1680.0
const INNER: float = WIDTH - 44.0
const BLOCK_WIDTH: float = 285.0
const FORM_WIDTH: float = 280.0
## The averages carry the longest labels.
const ACTION_WIDTH: float = 365.0
const BLOCK_GAP: int = 34
const ROW_HEIGHT: float = 44.0
const VISIBLE_ROWS: int = 6
## The table: caption, width, numbers set to the right.
const COLUMNS: Array = [
	["DATE", 170.0, false], ["EVENT", 390.0, false], ["OPPONENT", 320.0, false], ["RESULT", 140.0, false],
	["METHOD", 210.0, false], ["PLACE", 110.0, true], ["PURSE", 150.0, true], ["REPLAY", 120.0, true],
]
const ACTION_LABELS: Dictionary = {
	RouteTags.TAKEDOWN: "TAKEDOWNS", RouteTags.PASS: "PASSES", RouteTags.SWEEP: "SWEEPS",
	RouteTags.BACK_TAKE: "BACK TAKES", BoutStats.SUBMISSIONS_TRIED: "SUBMISSIONS TRIED",
}
const NOT_YET: String = "Counted from your next official bout."

var stats: CareerRecordStats
## The rows of the bout table, newest first.
var bout_rows: Array[Button] = []
var scroll: ScrollContainer
var commands: RichTextLabel


static func create(owner_hub: CareerHub) -> CareerRecordModal:
	var modal: CareerRecordModal = CareerRecordModal.new()
	modal.setup(owner_hub, "FIGHT RECORD", WIDTH)
	return modal


func build() -> void:
	var results: Array[Dictionary] = hub.session.state.bout_results
	stats = CareerRecordStats.of(results)
	body.add_theme_constant_override("separation", int(UiTokens.SPACE_LG))
	body.add_child(_figures())
	if results.is_empty():
		body.add_child(UiTokens.wrapped("Your next official bout will appear here.", UiTokens.BODY, UiTokens.INK_2, INNER))
	else:
		body.add_child(UiTokens.rule(INNER))
		body.add_child(_readings())
		body.add_child(_table(results))
	commands = CareerFifa.pad_prompt(["○ BACK"], UiTokens.CAPTION)
	body.add_child(commands)


# --- the figures of the career ---


func _figures() -> HBoxContainer:
	var row: HBoxContainer = CareerFifa.row(int(UiTokens.SPACE_2XL))
	row.add_child(_figure("WINS, LOSSES, DRAWS", hub.session.profile.record_text().replace("-", "–")))
	row.add_child(_figure("WIN RATE", _percent(stats.win_rate(), stats.bouts)))
	row.add_child(_figure("FINISH RATE", _percent(stats.finish_rate(), stats.wins)))
	var best: String = LocalText.label("BEST %s") % streak_text(stats.best_streak) if stats.best_streak > 0 else ""
	row.add_child(_figure("STREAK", streak_text(stats.streak), best))
	row.add_child(_figure("GOLD, SILVER, BRONZE", "%d–%d–%d" % [stats.medals[0], stats.medals[1], stats.medals[2]]))
	row.add_child(_figure("PURSES", CareerStyle.money(stats.cash)))
	return row


func _figure(caption: String, value: String, note: String = "") -> VBoxContainer:
	## A figure and its label; the label never wraps.
	var column: VBoxContainer = CareerFifa.column(2)
	column.add_child(UiTokens.text(caption, UiTokens.CAPTION, UiTokens.MUTED, 600))
	var line: HBoxContainer = CareerFifa.row(int(UiTokens.SPACE_SM))
	var figure: Label = UiTokens.head(value, UiTokens.DISPLAY)
	figure.text = value  # a number, not a label to translate
	line.add_child(figure)
	if not note.is_empty():
		var aside: Label = UiTokens.text("", UiTokens.CAPTION, UiTokens.INK_2)
		aside.text = note
		aside.size_flags_vertical = Control.SIZE_SHRINK_END
		line.add_child(aside)
	column.add_child(line)
	return column


static func _percent(share: float, of: int) -> String:
	return "%d%%" % roundi(share * 100.0) if of > 0 else "–"


static func streak_text(run: int) -> String:
	## Wins or losses in a row. Example: streak_text(3) -> "W3", streak_text(-1) -> "L1"
	if run == 0:
		return "–"
	return LocalText.label("W%d" if run > 0 else "L%d") % absi(run)


# --- the five readings ---


func _readings() -> HBoxContainer:
	var row: HBoxContainer = CareerFifa.row(BLOCK_GAP)
	row.add_child(_form_block())
	row.add_child(_share_block("HOW THE WINS CAME", stats.win_methods, stats.wins))
	row.add_child(_share_block("HOW THE LOSSES CAME", stats.loss_methods, stats.losses()))
	row.add_child(_org_block())
	row.add_child(_action_block())
	return row


func _block(caption: String, width: float = BLOCK_WIDTH) -> VBoxContainer:
	var block: VBoxContainer = CareerFifa.column(int(UiTokens.SPACE_SM))
	block.custom_minimum_size = Vector2(width, 0.0)
	block.size_flags_vertical = Control.SIZE_SHRINK_BEGIN
	var head: Label = UiTokens.text("", UiTokens.CAPTION, UiTokens.MUTED, 600)
	head.text = caption
	block.add_child(head)
	return block


func _form_block() -> VBoxContainer:
	var block: VBoxContainer = _block(LocalText.label("LAST %d BOUTS") % stats.form.size(), FORM_WIDTH)
	block.add_child(CareerRecordCharts.FormStrip.new(stats.form))
	block.add_child(UiTokens.text("OLDEST FIRST", UiTokens.CAPTION, UiTokens.MUTED))
	block.add_child(_key_line(CareerRecordCharts.swatch(UiTokens.INK), "WIN", str(stats.form.count(true)), "", FORM_WIDTH))
	block.add_child(_key_line(CareerRecordCharts.swatch(UiTokens.MUTED, true), "LOSS", str(stats.form.count(false)), "", FORM_WIDTH))
	return block


func _share_block(caption: String, methods: Dictionary, total: int) -> VBoxContainer:
	var block: VBoxContainer = _block(LocalText.label(caption))
	var order: Array = methods.keys()
	order.sort_custom(func(a: String, b: String) -> bool: return int(methods[a]) > int(methods[b]))
	var parts: PackedInt32Array = []
	for method: String in order:
		parts.append(int(methods[method]))
	block.add_child(CareerRecordCharts.ShareBar.new(parts, Vector2(BLOCK_WIDTH, 16.0)))
	if total == 0:
		block.add_child(UiTokens.text("NONE YET", UiTokens.CAPTION, UiTokens.MUTED))
	for index: int in order.size():
		var count: int = int(methods[order[index]])
		block.add_child(_key_line(CareerRecordCharts.swatch(CareerRecordCharts.shade(index)), method_label(str(order[index])), "%d" % count, _percent(float(count) / total, total)))
	return block


static func method_label(method: String) -> String:
	## Example: method_label("submission") -> "SUBMISSION" (translated)
	return LocalText.label(method.to_upper()) if not method.is_empty() else "–"


func _key_line(mark: Control, caption: String, value: String, aside: String = "", width: float = BLOCK_WIDTH) -> HBoxContainer:
	## A swatch, what it stands for, and its number set to the right.
	var line: HBoxContainer = CareerFifa.row(int(UiTokens.SPACE_SM))
	line.custom_minimum_size = Vector2(width, 0.0)
	if mark != null:
		line.add_child(mark)
	var name: Label = UiTokens.text(caption, UiTokens.CAPTION, UiTokens.INK)
	name.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	name.clip_text = true
	line.add_child(name)
	line.add_child(_number(value, UiTokens.INK, 46.0))
	if not aside.is_empty():
		line.add_child(_number(aside, UiTokens.INK_2, 62.0))
	return line


static func _number(value: String, color: Color, width: float, size: int = UiTokens.CAPTION) -> Label:
	## Tabular numerals, set to the right of a fixed column.
	var label: Label = UiTokens.text("", size, color, 600)
	label.text = value
	label.add_theme_font_override("font", UiTokens.figure_font(600))
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	label.custom_minimum_size = Vector2(width, 0.0)
	return label


func _org_block() -> VBoxContainer:
	var block: VBoxContainer = _block(LocalText.label("BY ORGANISATION"))
	if stats.by_org.is_empty():
		block.add_child(UiTokens.wrapped(NOT_YET, UiTokens.CAPTION, UiTokens.INK_2, BLOCK_WIDTH))
	for org: String in stats.by_org:
		var row: Array = stats.by_org[org]
		var line: HBoxContainer = _key_line(null, org, "%d–%d" % [row[0], int(row[1]) - int(row[0])], _percent(float(row[0]) / int(row[1]), int(row[1])))
		block.add_child(line)
		block.add_child(CareerRecordCharts.ShareBar.new(PackedInt32Array([row[0], int(row[1]) - int(row[0])]), Vector2(BLOCK_WIDTH, 6.0)))
	return block


func _action_block() -> VBoxContainer:
	var block: VBoxContainer = _block(LocalText.label("A BOUT, OVER %d MEASURED") % stats.measured, ACTION_WIDTH)
	if stats.measured == 0:
		block.add_child(UiTokens.wrapped(NOT_YET, UiTokens.CAPTION, UiTokens.INK_2, ACTION_WIDTH))
		return block
	block.add_child(_key_line(null, "", LocalText.label("YOU"), LocalText.label("RIVAL"), ACTION_WIDTH))
	for action: String in CareerRecordStats.ACTIONS:
		block.add_child(_key_line(null, ACTION_LABELS[action], "%.1f" % stats.average(action), "%.1f" % stats.average(action, true), ACTION_WIDTH))
	return block


# --- the table of bouts ---


func _table(results: Array[Dictionary]) -> VBoxContainer:
	var table: VBoxContainer = CareerFifa.column(int(UiTokens.SPACE_SM))  # the focus plate grows past its row
	var head: HBoxContainer = CareerFifa.row(0)
	for column: Array in COLUMNS:
		head.add_child(_cell(LocalText.label(str(column[0])), column, UiTokens.MUTED))
	table.add_child(head)
	scroll = ScrollContainer.new()
	scroll.custom_minimum_size = Vector2(INNER, (ROW_HEIGHT + UiTokens.RULE_WIDTH) * VISIBLE_ROWS)
	scroll.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
	scroll.follow_focus = true
	var rows: VBoxContainer = CareerFifa.column(0)
	scroll.add_child(rows)
	for bout: Dictionary in results:
		var row: Button = _bout_row(bout)
		bout_rows.append(row)
		rows.add_child(row)
		rows.add_child(UiTokens.rule(INNER))
	table.add_child(scroll)
	return table


func _cell(content: String, column: Array, color: Color) -> Label:
	var label: Label = _number(content, color, float(column[1]), UiTokens.CAPTION) if column[2] else UiTokens.text("", UiTokens.CAPTION, color)
	label.text = content
	label.custom_minimum_size = Vector2(float(column[1]), 0.0)
	label.clip_text = true
	return label


func _bout_row(bout: Dictionary) -> Button:
	## One bout on one line; under the D-pad the line is the cream plate and its ink turns dark.
	var row: Button = Button.new()
	row.custom_minimum_size = Vector2(INNER, ROW_HEIGHT)
	row.focus_mode = Control.FOCUS_ALL
	UiFocus.style_list_button(row, Color.TRANSPARENT, UiTokens.INK)
	var line: HBoxContainer = CareerFifa.row(0)
	line.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	line.mouse_filter = Control.MOUSE_FILTER_IGNORE
	row.add_child(line)
	var cells: PackedStringArray = bout_cells(bout)
	for index: int in COLUMNS.size():
		line.add_child(_cell(cells[index], COLUMNS[index], UiTokens.INK))
	var playable := not cells[-1].is_empty()
	row.focus_entered.connect(_show_commands.bind(playable))
	if playable:
		row.pressed.connect(func() -> void: SubmissionReplay.play(self, SubmissionHighlight.read(bout)))
	row.focus_entered.connect(_ink.bind(line, UiTokens.ACCENT_INK))
	row.focus_exited.connect(_ink.bind(line, UiTokens.INK))
	return row


static func bout_cells(bout: Dictionary) -> PackedStringArray:
	## The texts of a bout's line, in the order of COLUMNS.
	## Example: bout_cells({"won": true, "method": "points", ...})[3] -> "WIN"
	var placement: int = int(bout.get("placement", 0))
	return PackedStringArray([
		str(bout.get("date", "")), str(bout.get("event", "")).to_upper(), str(bout.get("opponent", "")).to_upper(),
		LocalText.label("WIN" if bout.get("won", false) else "LOSS"), method_label(str(bout.get("method", ""))),
		"#%d" % placement if placement > 0 else "–", CareerStyle.money(int(bout.get("cash", 0))),
		LocalText.label("REPLAY") if SubmissionHighlight.available(bout) else "",
	])


func _show_commands(playable: bool) -> void:
	var parts: PackedStringArray = ["○ BACK"]
	if playable:
		parts.insert(0, "✕ REPLAY")
	commands.text = CareerFifa.format_pad_prompts(parts, UiTokens.CAPTION)


func _ink(line: HBoxContainer, color: Color) -> void:
	for cell: Node in line.get_children():
		(cell as Label).add_theme_color_override("font_color", color)


func focus_default() -> void:
	if not bout_rows.is_empty():
		bout_rows[0].grab_focus()
