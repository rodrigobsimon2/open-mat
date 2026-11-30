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
const WEIGHT_DOWN: StringName = &"caf_weight_down"
const WEIGHT_UP: StringName = &"caf_weight_up"
const ARCHETYPE_NEXT: StringName = &"caf_archetype_next"
const KEYBOARD: StringName = &"caf_keyboard"
const CLASS_PREV: StringName = &"caf_class_prev"
const CLASS_NEXT: StringName = &"caf_class_next"
const SELECT_PREV: StringName = &"caf_select_prev"
const SELECT_NEXT: StringName = &"caf_select_next"
const UPGRADE: StringName = &"caf_upgrade"
const REFUND: StringName = &"caf_refund"
const NAME_ROWS: PackedStringArray = ["first_name", "last_name", "nickname"]
const CATEGORY_VIEWS: Dictionary = {
	"BASIC INFORMATION": "abilities", "FIGHTER ABILITIES": "abilities", "PHYSICAL APPEARANCE": "physique", "GEAR": "gear"
}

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
## Readouts kept as properties for callers of the previous screen.
var height_label: Label
var weight_label: Label
var archetype_label: Label
var signature_labels: Array[Label] = []
var _session_upgrades: Dictionary = {}
var _cell_accumulator: Vector2 = Vector2.ZERO
var _height_accumulator: float = 0.0
var _shape_dirty: bool = true
var _dressed_appearance: String = ""
var _held: int = 0
var _held_for: float = 0.0


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	PauseMenu.ensure_pad_buttons()
	_ensure_weight_actions()
	profile = CafProfile.load_saved()
	if profile == null:
		profile = CafProfile.new()
	_build_backdrop()
	preview = CafPreview.create(self, profile, Rect2(640.0, 70.0, 680.0, 910.0))
	preview_rig = preview.rig
	_dressed_appearance = _appearance_key()
	_build_columns()
	_build_name_fields()
	_build_bars()
	_refresh()


static func _ensure_weight_actions() -> void:
	## Pad bindings of the screen (and the keys the previous screen had).
	var bindings: Array = [
		[WEIGHT_DOWN, JOY_BUTTON_LEFT_SHOULDER, KEY_Q],
		[WEIGHT_UP, JOY_BUTTON_RIGHT_SHOULDER, KEY_E],
		[ARCHETYPE_NEXT, JOY_BUTTON_Y, KEY_R],
		[SELECT_PREV, JOY_BUTTON_DPAD_UP, KEY_I],
		[SELECT_NEXT, JOY_BUTTON_DPAD_DOWN, KEY_K],
		[UPGRADE, JOY_BUTTON_DPAD_RIGHT, KEY_L],
		[REFUND, JOY_BUTTON_DPAD_LEFT, KEY_J],
		[KEYBOARD, JOY_BUTTON_X, KEY_TAB],
	]
	for pair: Array in [[CLASS_PREV, JOY_AXIS_TRIGGER_LEFT, KEY_Z], [CLASS_NEXT, JOY_AXIS_TRIGGER_RIGHT, KEY_C]]:
		var trigger_action: StringName = pair[0]
		if InputMap.has_action(trigger_action):
			continue
		InputMap.add_action(trigger_action, 0.5)
		var trigger: InputEventJoypadMotion = InputEventJoypadMotion.new()
		trigger.axis = pair[1]
		trigger.axis_value = 1.0
		trigger.device = -1
		InputMap.action_add_event(trigger_action, trigger)
		var trigger_key: InputEventKey = InputEventKey.new()
		trigger_key.physical_keycode = pair[2]
		InputMap.action_add_event(trigger_action, trigger_key)
	for pair: Array in bindings:
		var action: StringName = pair[0]
		if InputMap.has_action(action):
			continue
		InputMap.add_action(action)
		var pad: InputEventJoypadButton = InputEventJoypadButton.new()
		pad.button_index = pair[1]
		pad.device = -1
		InputMap.action_add_event(action, pad)
		var key: InputEventKey = InputEventKey.new()
		key.physical_keycode = pair[2]
		InputMap.action_add_event(action, key)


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
	height_label = detail.height_label
	weight_label = detail.weight_label
	archetype_label = detail.archetype_label
	signature_labels = detail.signature_labels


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
		"OPEN MAT 26  ·  CREATE A FIGHTER", 760.0, BroadcastStyle.RED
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
	var list: PackedStringArray = CafEditRows.rows(CafEditRows.CATEGORIES[category])
	return list[clampi(cursor, 0, list.size() - 1)] if not list.is_empty() else ""


func open_category(index: int) -> void:
	category = index
	cursor = 0
	if CafEditRows.CATEGORIES[index] == "FINISHED":
		close(true)
		return
	_refresh()


func back() -> void:
	## ○: from a category to the column; from the column out of the screen.
	if category < 0:
		close(false)
		return
	cursor = category
	category = -1
	_refresh()


func move_cursor(step: int) -> void:
	var count: int = (
		CafEditRows.CATEGORIES.size()
		if category < 0
		else CafEditRows.rows(CafEditRows.CATEGORIES[category]).size()
	)
	cursor = posmod(cursor + step, count)
	_refresh()


func change_row(step: int) -> bool:
	## ◀ ▶ on the selected row.
	var row: String = selected_row()
	if row.begins_with("rating:"):
		return upgrade_rating(row.trim_prefix("rating:")) if step > 0 else refund_rating(row.trim_prefix("rating:"))
	if not CafEditRows.change(profile, row, step):
		return false
	_shape_dirty = true
	_refresh()
	return true


func activate_row() -> void:
	## ✕ on a row: names open the keyboard on that field, ratings are bought,
	## and cyclable rows (style, weight class, country, face, hair) step forward.
	var row: String = selected_row()
	if row in NAME_ROWS:
		open_keyboard(NAME_ROWS.find(row))
	elif row == "save":
		close(true)
	elif row.begins_with("rating:"):
		upgrade_rating(row.trim_prefix("rating:"))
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


func change_weight(lbs: int) -> void:
	profile.change_weight(lbs)
	_refresh()


func change_weight_class(step: int) -> void:
	profile.change_weight_class(step)
	_refresh()


func change_archetype(step: int) -> void:
	profile.cycle_archetype(step)
	_refresh()


static func rating_keys() -> PackedStringArray:
	return CafEditRows.rating_keys()


func upgrade_rating(key: String) -> bool:
	if not profile.upgrade(key):
		return false
	_session_upgrades[key] = int(_session_upgrades.get(key, 0)) + 1
	_refresh()
	return true


func refund_rating(key: String) -> bool:
	## Only purchases made on this visit can be undone (○ out of the screen discards them).
	if int(_session_upgrades.get(key, 0)) <= 0 or not profile.refund(key):
		return false
	_session_upgrades[key] = int(_session_upgrades[key]) - 1
	_refresh()
	return true


func _appearance_key() -> String:
	return var_to_str(profile.appearance()) + profile.character()


func redress_preview() -> void:
	CafCharacter.dress(preview_rig, profile.character(), profile.appearance())
	_dressed_appearance = _appearance_key()
	_shape_dirty = true


func _unhandled_input(event: InputEvent) -> void:
	if _typing():
		return
	if event.is_action_pressed(SELECT_PREV, true):
		move_cursor(-1)
	elif event.is_action_pressed(SELECT_NEXT, true):
		move_cursor(1)
	elif event.is_action_pressed(UPGRADE, true) and category >= 0:
		change_row(1)
	elif event.is_action_pressed(REFUND, true) and category >= 0:
		change_row(-1)
	elif event.is_action_pressed(KEYBOARD):
		open_keyboard()
	elif event.is_action_pressed(WEIGHT_DOWN, true):
		change_weight(-1)
	elif event.is_action_pressed(WEIGHT_UP, true):
		change_weight(1)
	elif event.is_action_pressed(CLASS_PREV):
		change_weight_class(-1)
	elif event.is_action_pressed(CLASS_NEXT):
		change_weight_class(1)
	elif event.is_action_pressed(ARCHETYPE_NEXT):
		change_archetype(1)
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
	if save:
		_collect_text()
		profile.save()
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
		detail.show_view("")
	else:
		var name: String = CafEditRows.CATEGORIES[category]
		var rows: PackedStringArray = CafEditRows.rows(name)
		var labels: PackedStringArray = []
		var values: PackedStringArray = []
		for row: String in rows:
			labels.append(CafEditRows.label(row))
			values.append(CafEditRows.value(profile, row))
		menu_list.show_rows(name, labels, values, cursor, CafEditRows.steps(selected_row()))
		detail.show_view(String(CATEGORY_VIEWS.get(name, "")))
	detail.refresh(profile, selected_row())
	card.refresh(profile)
	PadGlyphs.set_text(footer_label, _prompts())


func _prompts() -> String:
	var row: String = selected_row()
	if category < 0:
		return "▲▼ CATEGORY      ✕ SELECT      ○ EXIT      RS TURN"
	if row == "height_physique":
		return "LS PHYSIQUE      RS HEIGHT      ▲▼ ITEM      ○ BACK"
	if row in NAME_ROWS:
		return "✕ EDIT NAME      ▲▼ ITEM      ○ BACK      RS TURN"
	if row.begins_with("rating:"):
		var cost: int = CafProfile.upgrade_cost(int(profile.ratings().get(row.trim_prefix("rating:"), 0)))
		return "▶ BUY +1 (%d SP)      ◀ UNDO      %d SP LEFT      ○ BACK" % [cost, profile.skill_points]
	if row == "save":
		return "✕ SAVE AND CONTINUE      ○ BACK"
	return "▲▼ ITEM      ◀▶ CHANGE      ○ BACK      RS TURN"
