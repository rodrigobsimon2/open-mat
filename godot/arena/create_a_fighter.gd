class_name CreateAFighter
extends Control
## CREATE A FIGHTER, laid out as the original (DAT/mov/mode_car.wmv at 0 s): the
## categories in a column on the left (CafEditRows, names from caf.ytx), the
## fighter large in the middle (CafPreview), the fighter card top right
## (CafFighterCard) and what the open category edits below it (CafDetailPanel).
## Operator 29/11/2026: the single screen with everything at once was "tudo
## muito embolado".
## Controls: D-pad ↕ choose · ◀ ▶ change · ✕ open / edit · ○ back · RS turn the
## fighter. □ names (on-screen keyboard). Saved to CafProfile.SAVE_PATH.
## New Career (build_setup) swaps the columns for CafBuildView: STYLE, BODY
## (LS: X = weight, Y = height; the division follows the weight), TRAIT and
## CONTINUE, with the ratings as columns (operator 30/11/2026).
## Example: add_child(CreateAFighter.new()); screen.closed.connect(_on_closed)

signal closed(saved: bool)

const STICK_DEADZONE: float = 0.25
const LBS_PER_SECOND: float = 40.0
const CM_PER_SECOND: float = 16.0
const REPEAT_DELAY_SEC: float = 0.35
const REPEAT_EVERY_SEC: float = 0.07
const KEYBOARD: StringName = &"caf_keyboard"
const SELECT_PREV: StringName = &"caf_select_prev"
const SELECT_NEXT: StringName = &"caf_select_next"
const UPGRADE: StringName = &"caf_upgrade"
const REFUND: StringName = &"caf_refund"
const NAME_ROWS: PackedStringArray = ["first_name", "last_name", "nickname"]
## Ratings, division and OVERALL are career only (operator 30/11/2026): the
## standalone CAF shows identity and appearance, never the build.
const CATEGORY_VIEWS: Dictionary = {"GEAR": "gear", "BODY": "shape", "FACE": "shape"}
const BUILD_PREVIEW: Rect2 = Rect2(40.0, 90.0, 560.0, 900.0)

## New Career supplies its unsaved draft. Standalone CAF edits identity and appearance.
var build_setup: bool = false
var profile_path: String = CafProfile.SAVE_PATH
var categories: PackedStringArray = CafEditRows.CATEGORIES
var profile: CafProfile
var wardrobe: CareerState
var preview: CafPreview
var preview_rig: FighterRig
var menu_list: CafMenuList
var card: CafFighterCard
var detail: CafDetailPanel
var build_view: CafBuildView
var footer_label: RichTextLabel
var first_name_edit: LineEdit
var last_name_edit: LineEdit
var nickname_edit: LineEdit
var keyboard: OnScreenKeyboard
## -1 = the category column; otherwise the open category (CafEditRows.CATEGORIES).
var category: int = -1
var cursor: int = 0
var _body_accumulator: Vector2 = Vector2.ZERO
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
	preview = CafPreview.create(self, profile, BUILD_PREVIEW if build_setup else Rect2(640.0, 70.0, 680.0, 910.0))
	preview_rig = preview.rig
	_dressed_appearance = _appearance_key()
	if build_setup:
		build_view = CafBuildView.new()
		add_child(build_view)
	else:
		_build_columns()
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
	## The cover photograph behind the desk scrim (Hallmark redesign 07/12/2026).
	var backdrop: Control = UiKit.backdrop(self, load(TitlePresentation.COVER_SCREEN_PATH) as Texture2D, 0.9)
	if build_setup:
		## The build is a data screen: the photograph stays a quiet ground.
		var veil: ColorRect = ColorRect.new()
		veil.color = Color(UiTokens.PAPER, 0.8)
		veil.mouse_filter = Control.MOUSE_FILTER_IGNORE
		veil.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		backdrop.add_child(veil)


func _build_columns() -> void:
	menu_list = CafMenuList.new()
	menu_list.position = Vector2(UiTokens.SAFE_X, 150.0)
	add_child(menu_list)
	card = CafFighterCard.new()
	card.position = Vector2(1920.0 - CafFighterCard.WIDTH - UiTokens.SAFE_X, 150.0)
	add_child(card)
	detail = CafDetailPanel.new()
	detail.position = Vector2(1920.0 - CafDetailPanel.WIDTH - UiTokens.SAFE_X, 420.0)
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
	## Screen title top left and the DualSense prompts at the foot, no plates.
	var heading: Label = UiKit.screen_title("New career: fighter build" if build_setup else "My fighter", UiTokens.SECTION)
	heading.position = Vector2(UiTokens.SAFE_X, UiTokens.SAFE_Y + 24.0)
	add_child(heading)
	footer_label = UiKit.prompt_bar([])
	footer_label.fit_content = false
	footer_label.position = Vector2(UiTokens.SAFE_X, 1080.0 - UiTokens.SAFE_Y - 48.0)
	footer_label.size = Vector2(1180.0, 48.0)
	add_child(footer_label)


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
	if selected_row() == "body":
		var stick: Vector2 = _dead(left)
		move_body(Vector2(stick.x * LBS_PER_SECOND, -stick.y * CM_PER_SECOND) * delta)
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


func _change_kit(row: String, step: int) -> bool:
	var garment: String = row.trim_suffix("_kit")
	var ids: PackedStringArray = [""]
	for entry: Dictionary in CareerStore.filtered(CareerStore.ALL, garment):
		if CareerStore.owns(wardrobe, entry):
			ids.append(str(entry["id"]))
	if ids.size() == 1:
		return false
	var index: int = ids.find(str(profile.get(row)))
	profile.set(row, ids[posmod(index + step, ids.size())])
	return true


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
	if wardrobe != null and row in ["rashguard_kit", "trunks_kit"]:
		if not _change_kit(row, step):
			return false
	elif not CafEditRows.change(profile, row, step):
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


func move_body(amount: Vector2) -> void:
	## LS on BODY: amount.x pounds and amount.y centimetres (up = taller).
	_body_accumulator += amount
	var step: Vector2i = Vector2i(int(_body_accumulator.x), int(_body_accumulator.y))
	if step == Vector2i.ZERO:
		return
	_body_accumulator -= Vector2(step)
	if profile.change_body(step.x, step.y):
		_shape_dirty = true
		_refresh()


func _appearance_key() -> String:
	# The build is left out: apply_to reshapes the meshes already worn.
	var look: Dictionary = profile.appearance()
	look.erase("build")
	return var_to_str(look) + profile.character()


func redress_preview() -> void:
	HumanAssembler.dress(preview_rig, HumanLooks.for_character(profile.character(), profile.appearance()))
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
			PadGlyphs.set_text(footer_label, LocalText.message("Could not save the fighter: %s") % error_string(error))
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
	if build_view != null:
		if build_view.columns != null:
			build_view.refresh(profile, selected_row())
			PadGlyphs.set_text(footer_label, _prompts())
		return
	if menu_list == null or menu_list.title_label == null:
		return
	_collect_text()
	if category < 0:
		menu_list.show_rows("Categories", CafEditRows.CATEGORIES, PackedStringArray(), cursor, false)
		detail.show_view("")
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
	detail.refresh(profile, selected_row())
	card.refresh(profile)
	PadGlyphs.set_text(footer_label, _prompts())


func _prompts() -> String:
	var row: String = selected_row()
	if category < 0:
		return UiKit.prompt_text([["▲▼", "Category"], ["✕", "Select"], ["○", "Exit"], ["RS", "Turn"]])
	if row == "body":
		return UiKit.prompt_text([["LS", "Weight and height"], ["▲▼", "Item"], ["○", "Back"], ["RS", "Turn"]])
	if row in NAME_ROWS:
		return UiKit.prompt_text([["✕", "Edit name"], ["▲▼", "Item"], ["○", "Back"], ["RS", "Turn"]])
	if row == "continue":
		return UiKit.prompt_text([["✕", "Continue to origin gym"], ["○", "Back"]])
	if row == "save":
		return UiKit.prompt_text([["✕", "Save and continue"], ["○", "Back"]])
	return UiKit.prompt_text([["▲▼", "Item"], ["◀▶", "Change"], ["○", "Back"], ["RS", "Turn"]])
