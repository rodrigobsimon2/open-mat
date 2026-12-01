class_name CreateAFighter
extends Control
## CREATE A FIGHTER, laid out as the original (DAT/mov/mode_car.wmv at 0 s): the
## categories in a column on the left (CafEditRows, names from caf.ytx), the
## fighter large in the middle (CafPreview), the fighter card top right
## (CafFighterCard) and what the open category edits below it (CafDetailPanel).
## Operator 29/11/2026: the single screen with everything at once was "tudo
## muito embolado".
## Controls: D-pad ↕ choose · ◀ ▶ change · ✕ open / edit · ○ back · RS turn the
## fighter. On HEIGHT/PHYSIQUE, as in the original ("<LS> adjusts physique,
## <RS> adjusts height", caf.ytx): LS walks the 41x41 grid (0x82a3eb50) and RS ↕
## sets the height. □ names (on-screen keyboard). Saved to CafProfile.SAVE_PATH.
## Example: add_child(CreateAFighter.new()); screen.closed.connect(_on_closed)

signal closed(saved: bool)

const STICK_DEADZONE: float = 0.25
const CELLS_PER_SECOND: float = 14.0
const CM_PER_SECOND: float = 16.0
const REPEAT_DELAY_SEC: float = 0.35
const REPEAT_EVERY_SEC: float = 0.07
const KEYBOARD: StringName = &"caf_keyboard"
const SELECT_PREV: StringName = &"caf_select_prev"
const SELECT_NEXT: StringName = &"caf_select_next"
const UPGRADE: StringName = &"caf_upgrade"
const REFUND: StringName = &"caf_refund"
const NAME_ROWS: PackedStringArray = ["first_name", "last_name", "nickname"]
const CATEGORY_VIEWS: Dictionary = {"BASIC INFORMATION": "abilities", "GEAR": "gear", "CAREER BUILD": "abilities"}

## New Career supplies its unsaved draft. Standalone CAF edits identity and appearance.
var build_setup: bool = false
var profile_path: String = CafProfile.SAVE_PATH
var categories: PackedStringArray = CafEditRows.CATEGORIES
var profile: CafProfile
var preview: CafPreview
var preview_rig: FighterRig
var menu_list: CafMenuList
var card: CafFighterCard
var detail: CafDetailPanel
var footer_label: RichTextLabel
var first_name_edit: LineEdit
var last_name_edit: LineEdit
var nickname_edit: LineEdit
var keyboard: OnScreenKeyboard
## -1 = the category column; otherwise the open category (CafEditRows.CATEGORIES).
var category: int = -1
var cursor: int = 0
var _cell_accumulator: Vector2 = Vector2.ZERO
var _height_accumulator: float = 0.0
var _shape_dirty: bool = true
var _dressed_appearance: String = ""
var _held: int = 0
var _held_for: float = 0.0


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	PauseMenu.ensure_pad_buttons()
	_ensure_pad_actions()
	if profile == null:
		profile = CafProfile.load_saved(profile_path)
	if profile == null:
		profile = CafProfile.new()
	if build_setup:
		categories = PackedStringArray(["CAREER BUILD"])
		category = 0
	_build_backdrop()
	preview = CafPreview.create(self, profile, Rect2(640.0, 70.0, 680.0, 910.0))
	preview_rig = preview.rig
	_dressed_appearance = _appearance_key()
	_build_columns()
	if not build_setup:
		_build_name_fields()
	_build_bars()
	_refresh()


static func _ensure_pad_actions() -> void:
	var bindings: Array = [
		[SELECT_PREV, JOY_BUTTON_DPAD_UP], [SELECT_NEXT, JOY_BUTTON_DPAD_DOWN],
		[UPGRADE, JOY_BUTTON_DPAD_RIGHT], [REFUND, JOY_BUTTON_DPAD_LEFT],
		[KEYBOARD, JOY_BUTTON_X],
	]
	for pair: Array in bindings:
		var action: StringName = pair[0]
		if InputMap.has_action(action):
			continue
		InputMap.add_action(action)
		var pad: InputEventJoypadButton = InputEventJoypadButton.new()
		pad.button_index = pair[1]
		pad.device = -1
		InputMap.action_add_event(action, pad)


func _build_backdrop() -> void:
	var art: TextureRect = TextureRect.new()
	art.texture = load(TitlePresentation.COVER_SCREEN_PATH) as Texture2D
	art.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	art.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	art.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(art)
	var shade: ColorRect = ColorRect.new()
	shade.color = Color(0.06, 0.11, 0.21, 0.80)
	shade.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(shade)


func _build_columns() -> void:
	menu_list = CafMenuList.new()
	menu_list.position = Vector2(72.0, 140.0)
	add_child(menu_list)
	card = CafFighterCard.new()
	card.position = Vector2(1920.0 - CafFighterCard.WIDTH - 72.0, 140.0)
	add_child(card)
	detail = CafDetailPanel.new()
	detail.position = Vector2(1920.0 - CafDetailPanel.WIDTH - 72.0, 420.0)
	add_child(detail)


func _build_name_fields() -> void:
	## Hidden LineEdits the on-screen keyboard types into; the rows show the text.
	var holder: Control = Control.new()
	holder.visible = false
	add_child(holder)
	first_name_edit = _line_edit(holder, profile.first_name, CafProfile.NAME_MAX)
	last_name_edit = _line_edit(holder, profile.last_name, CafProfile.NAME_MAX)
	nickname_edit = _line_edit(holder, profile.nickname, CafProfile.NICKNAME_MAX)


static func _line_edit(parent: Control, value: String, max_length: int) -> LineEdit:
	var edit: LineEdit = LineEdit.new()
	edit.text = value
	edit.max_length = max_length
	parent.add_child(edit)
	return edit


func _build_bars() -> void:
	var header: BroadcastPanel = TitlePresentation._make_bar(
		"NEW CAREER  ·  FIGHTER BUILD" if build_setup else "OPEN MAT 26  ·  CREATE A FIGHTER", 760.0, BroadcastStyle.RED
	)
	header.position = Vector2(72.0, 56.0)
	add_child(header)
	var footer: BroadcastPanel = TitlePresentation._make_bar("", 1640.0, BroadcastStyle.BLUE, true)
	footer.position = Vector2((1920.0 - 1640.0) * 0.5, 990.0)
	add_child(footer)
	footer_label = footer.get_child(0) as RichTextLabel


func _process(delta: float) -> void:
	_read_sticks(delta)
	_repeat_held(delta)
	_collect_text()
	if _dressed_appearance != _appearance_key():
		redress_preview()
	if _shape_dirty:
		profile.apply_to(preview_rig)
		_shape_dirty = false
	preview.close_up = category >= 0 and CafEditRows.head_close_up(selected_row())
	preview.advance(delta)


func _typing() -> bool:
	return is_instance_valid(keyboard)


func _read_sticks(delta: float) -> void:
	if _typing():
		return
	var left: Vector2 = Vector2(Input.get_joy_axis(0, JOY_AXIS_LEFT_X), Input.get_joy_axis(0, JOY_AXIS_LEFT_Y))
	var right: Vector2 = Vector2(Input.get_joy_axis(0, JOY_AXIS_RIGHT_X), Input.get_joy_axis(0, JOY_AXIS_RIGHT_Y))
	if selected_row() == "height_physique":
		move_physique(_dead(left) * CELLS_PER_SECOND * delta)
		change_height(-_dead_axis(right.y) * CM_PER_SECOND * delta)
	preview.turn(_dead_axis(right.x) * CafPreview.TURN_RAD_PER_SEC * delta)


static func _dead(value: Vector2) -> Vector2:
	return value if value.length() > STICK_DEADZONE else Vector2.ZERO


static func _dead_axis(value: float) -> float:
	return value if absf(value) > STICK_DEADZONE else 0.0


func _repeat_held(delta: float) -> void:
	## Holding ◀ ▶ keeps changing the value (hue, height, weight...).
	var direction: int = int(Input.is_action_pressed(UPGRADE)) - int(Input.is_action_pressed(REFUND))
	if direction == 0 or direction != _held or _typing():
		_held = direction
		_held_for = 0.0
		return
	_held_for += delta
	if _held_for >= REPEAT_DELAY_SEC + REPEAT_EVERY_SEC:
		_held_for -= REPEAT_EVERY_SEC
		change_row(direction)


func selected_row() -> String:
	## The row under the cursor ("" in the category column).
	if category < 0:
		return ""
	var list: PackedStringArray = CafEditRows.rows(categories[category])
	return list[clampi(cursor, 0, list.size() - 1)] if not list.is_empty() else ""


func open_category(index: int) -> void:
	category = index
	cursor = 0
	if categories[index] == "FINISHED":
		close(true)
		return
	_refresh()


func back() -> void:
	## ○: from a category to the column; from the column out of the screen.
	if category < 0 or build_setup:
		close(false)
		return
	cursor = category
	category = -1
	_refresh()


func move_cursor(step: int) -> void:
	var count: int = (
		categories.size()
		if category < 0
		else CafEditRows.rows(categories[category]).size()
	)
	cursor = posmod(cursor + step, count)
	_refresh()


func change_row(step: int) -> bool:
	## ◀ ▶ on the selected row.
	var row: String = selected_row()
	if not CafEditRows.change(profile, row, step):
		return false
	_shape_dirty = true
	_refresh()
	return true


func activate_row() -> void:
	## Open the name keyboard, accept the build, or advance the selected option.
	var row: String = selected_row()
	if row in NAME_ROWS:
		open_keyboard(NAME_ROWS.find(row))
	elif row in ["save", "continue"]:
		close(true)
	elif CafEditRows.steps(row):
		change_row(1)


func open_keyboard(field: int = 0) -> OnScreenKeyboard:
	## □ / ✕ on a name: controller QWERTY for first name, last name and nickname.
	get_viewport().gui_release_focus()
	keyboard = OnScreenKeyboard.open(self, [first_name_edit, last_name_edit, nickname_edit], field)
	keyboard.position = Vector2(660.0, 440.0)
	keyboard.closed.connect(func() -> void:
		keyboard = null
		_refresh())
	return keyboard


func move_physique(cells: Vector2) -> void:
	_cell_accumulator += cells
	var step: Vector2i = Vector2i(int(_cell_accumulator.x), int(_cell_accumulator.y))
	if step == Vector2i.ZERO:
		return
	_cell_accumulator -= Vector2(step)
	set_physique_cell(profile.physique_cell + step)


func set_physique_cell(cell: Vector2i) -> void:
	var clamped: Vector2i = cell.clamp(
		Vector2i.ZERO, Vector2i(CafPhysique.GRID_CELLS, CafPhysique.GRID_CELLS)
	)
	if clamped == profile.physique_cell:
		return
	profile.physique_cell = clamped
	_shape_dirty = true
	_refresh()


func change_height(cm: float) -> void:
	_height_accumulator += cm
	var step: int = int(_height_accumulator)
	if step == 0:
		return
	_height_accumulator -= step
	var next: int = clampi(profile.height_cm + step, CafProfile.HEIGHT_MIN_CM, CafProfile.HEIGHT_MAX_CM)
	if next != profile.height_cm:
		profile.height_cm = next
		_shape_dirty = true
		_refresh()


func _appearance_key() -> String:
	return var_to_str(profile.appearance()) + profile.character()


func redress_preview() -> void:
	CafCharacter.dress(preview_rig, profile.character(), profile.appearance())
	_dressed_appearance = _appearance_key()
	_shape_dirty = true


func _unhandled_input(event: InputEvent) -> void:
	if _typing() or not (event is InputEventJoypadButton or event is InputEventJoypadMotion):
		return
	if event.is_action_pressed(SELECT_PREV, true):
		move_cursor(-1)
	elif event.is_action_pressed(SELECT_NEXT, true):
		move_cursor(1)
	elif event.is_action_pressed(UPGRADE, true) and category >= 0:
		change_row(1)
	elif event.is_action_pressed(REFUND, true) and category >= 0:
		change_row(-1)
	elif not build_setup and event.is_action_pressed(KEYBOARD):
		open_keyboard()
	elif event.is_action_pressed(&"ui_accept"):
		if category < 0:
			open_category(cursor)
		else:
			activate_row()
	elif event.is_action_pressed(&"ui_cancel"):
		back()
	else:
		return
	get_viewport().set_input_as_handled()


func close(save: bool) -> void:
	if save and not build_setup:
		_collect_text()
		var error: Error = profile.save(profile_path)
		if error != OK:
			PadGlyphs.set_text(footer_label, "COULD NOT SAVE FIGHTER  ·  %s" % error_string(error))
			return
	closed.emit(save)
	queue_free()


func _collect_text() -> void:
	if first_name_edit == null:
		return
	profile.first_name = first_name_edit.text.strip_edges()
	profile.last_name = last_name_edit.text.strip_edges()
	profile.nickname = nickname_edit.text.strip_edges()
	profile.clamp_values()


func _refresh() -> void:
	if menu_list == null or menu_list.title_label == null:
		return
	_collect_text()
	if category < 0:
		menu_list.show_rows("CREATE A FIGHTER", CafEditRows.CATEGORIES, PackedStringArray(), cursor, false)
		detail.show_view("abilities")
	else:
		var name: String = categories[category]
		var rows: PackedStringArray = CafEditRows.rows(name)
		var labels: PackedStringArray = []
		var values: PackedStringArray = []
		for row: String in rows:
			labels.append(CafEditRows.label(row))
			values.append(CafEditRows.value(profile, row))
		menu_list.show_rows(name, labels, values, cursor, CafEditRows.steps(selected_row()))
		detail.show_view(String(CATEGORY_VIEWS.get(name, "")))
	menu_list.show_distribution(selected_row() == "height_physique", profile.physique_cell)
	detail.refresh(profile, selected_row())
	card.refresh(profile)
	PadGlyphs.set_text(footer_label, _prompts())


func _prompts() -> String:
	var row: String = selected_row()
	if category < 0:
		return "▲▼ CATEGORY      ✕ SELECT      ○ EXIT      RS TURN"
	if row == "height_physique":
		return "LS DISTRIBUTION      RS HEIGHT      ▲▼ ITEM      ○ BACK"
	if row in NAME_ROWS:
		return "✕ EDIT NAME      ▲▼ ITEM      ○ BACK      RS TURN"
	if row == "continue":
		return "✕ CONTINUE TO ORIGIN GYM      ○ BACK"
	if row == "save":
		return "✕ SAVE AND CONTINUE      ○ BACK"
	return "▲▼ ITEM      ◀▶ CHANGE      ○ BACK      RS TURN"
