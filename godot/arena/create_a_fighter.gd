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
const CATEGORY_VIEWS: Dictionary = {"BODY": "shape", "FACE": "shape"}
const BUILD_PREVIEW: Rect2 = Rect2(40.0, 90.0, 560.0, 900.0)
const EDITOR_PREVIEW: Rect2 = Rect2(640.0, 70.0, 680.0, 910.0)
## The soft light on the desk behind the fighter.
const GLOW_WIDTH: float = 1300.0

## New Career supplies its unsaved draft. Standalone CAF edits identity and appearance.
var build_setup: bool = false
var profile_path: String = CafProfile.SAVE_PATH
var scan_panel: FaceScanPanel
var categories: PackedStringArray = CafEditRows.CATEGORIES
var profile: CafProfile
var wardrobe: CareerState
var preview: CafPreview
var preview_rig: FighterRig
var menu_list: CafMenuList
var card: CafFighterCard
var detail: CafDetailPanel
var build_view: CafBuildView
var cap_cursor: int = 0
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
## The profile as it was opened or last saved (unsaved_changes).
var _saved_state: String = ""
## ○ on the category column with unsaved changes asks once before leaving.
var leaving: bool = false


func _ready() -> void:
	add_to_group(PhonePad.FULL_CONTROLS)
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	PauseMenu.ensure_pad_buttons()
	_ensure_pad_actions()
	if profile == null:
		profile = CafProfile.load_saved(profile_path)
	if profile == null:
		profile = CafProfile.new()
	_saved_state = var_to_str(profile.to_dict())
	if build_setup:
		categories = PackedStringArray(["CAREER BUILD"])
		category = 0
	var stage: Rect2 = BUILD_PREVIEW if build_setup else EDITOR_PREVIEW
	_build_backdrop(stage)
	preview = CafPreview.create(self, profile, stage)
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


func _build_backdrop(stage: Rect2) -> void:
	## A plain desk (operator, 15/12/2026: "meu lutador deveria usar uma tela neutra"),
	## a little lighter behind the fighter so a black kit keeps its outline.
	var desk: ColorRect = ColorRect.new()
	desk.name = "Desk"
	desk.color = UiTokens.PAPER
	desk.mouse_filter = Control.MOUSE_FILTER_IGNORE
	desk.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(desk)
	var ramp: Gradient = Gradient.new()
	ramp.interpolation_mode = Gradient.GRADIENT_INTERPOLATE_CUBIC
	ramp.set_color(0, UiTokens.PAPER_3)
	ramp.set_color(1, Color(UiTokens.PAPER_3, 0.0))
	var glow: GradientTexture2D = GradientTexture2D.new()
	glow.gradient = ramp
	glow.fill = GradientTexture2D.FILL_RADIAL
	glow.fill_from = Vector2(0.5, 0.5)
	glow.fill_to = Vector2(1.0, 0.5)
	glow.width = 512
	glow.height = 512
	var light: TextureRect = TextureRect.new()
	light.texture = glow
	light.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	light.stretch_mode = TextureRect.STRETCH_SCALE
	light.mouse_filter = Control.MOUSE_FILTER_IGNORE
	light.size = Vector2(GLOW_WIDTH, GLOW_WIDTH)
	light.position = stage.get_center() - light.size * 0.5
	add_child(light)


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
	return is_instance_valid(keyboard) or is_instance_valid(scan_panel)


func _read_sticks(delta: float) -> void:
	if _typing():
		return
	var left: Vector2 = PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y)
	var right: Vector2 = PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y)
	if selected_row() == "body":
		var stick: Vector2 = CafPreview.live_stick(left, STICK_DEADZONE)
		move_body(Vector2(stick.x * LBS_PER_SECOND, -stick.y * CM_PER_SECOND) * delta)
	preview.turn(CafPreview.live_stick(right, STICK_DEADZONE).x * CafPreview.TURN_RAD_PER_SEC * delta)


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
		change_row(direction, true)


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
	leaving = false
	category = index
	cursor = 0
	if categories[index] == "FINISHED":
		close(true)
		return
	_refresh()


func unsaved_changes() -> bool:
	## True when leaving now would lose edits. Example: if screen.unsaved_changes(): ask first
	_collect_text()
	return not build_setup and var_to_str(profile.to_dict()) != _saved_state


func can_change(row: String) -> bool:
	## False for a row with a single option: a kit row with no other kit owned.
	if not row in ["rashguard_kit", "trunks_kit"]:
		return CafEditRows.steps(row)
	if wardrobe == null:
		return false
	for entry: Dictionary in CareerStore.filtered(CareerStore.ALL, row.trim_suffix("_kit")):
		if CareerStore.owns(wardrobe, entry):
			return true
	return false


func category_summary(name: String) -> String:
	## What the category column shows beside each name (review F15), e.g. "3 CHANGED".
	match name:
		"BASIC INFORMATION":
			return profile.display_name()
		"PHYSICAL APPEARANCE":
			return CafEditRows.value(profile, "skin")
		"BODY", "FACE":
			var count: int = CafShapeRows.changed(profile, name)
			return LocalText.message("%d CHANGED") % count if count > 0 else "PRESET"
		"HAIR":
			return CafEditRows.value(profile, "hair_color")
	return ""


func back() -> void:
	## ○: from a category to the column; from the column out of the screen,
	## asking once when edits would be lost (✕ saves, ○ again discards; review F9).
	if category < 0 and not leaving and unsaved_changes():
		leaving = true
		_refresh()
		return
	if category < 0 or build_setup:
		close(false)
		return
	cursor = category
	category = -1
	_refresh()


func move_cursor(step: int) -> void:
	leaving = false
	var count: int = (
		categories.size()
		if category < 0
		else CafEditRows.rows(categories[category]).size()
	)
	cursor = posmod(cursor + step, count)
	_refresh()


func reset_row() -> bool:
	## △ on a slider: back to the preset; the bar glides home (review F10).
	if not CafShapeRows.reset(profile, selected_row()):
		return false
	_shape_dirty = true
	_refresh()
	return true


func jump_group(step: int) -> void:
	## L1 / R1 on a slider: the first row of the group before or after (review F13). On HAIR
	## STYLE: the first cut of the type before or after.
	if category < 0:
		return
	if selected_row() == "caps":
		change_cap(step * 5)
		return
	if selected_row() == "hair_style":
		profile.hair_style = Haircuts.group_start(profile.hair_style, step)
		_refresh()
		return
	if not CafShapeRows.is_row(selected_row()):
		return
	cursor = CafShapeRows.group_start(categories[category], cursor, step)
	_refresh()


func cap_key() -> String:
	## The rating column under the cursor in the build's caps section.
	return CafBuild.COLUMNS[posmod(cap_cursor, CafBuild.COLUMNS.size())]


func change_cap(points: int) -> bool:
	## ✕ / □ on a column: the cap one point up or down (L1 / R1: five), as far as the
	## body, the budget and the linked half of the area allow.
	var moved: bool = false
	for point: int in range(absi(points)):
		moved = profile.change_cap(cap_key(), signi(points)) or moved
	_refresh()
	return moved


func change_row(step: int, held: bool = false) -> bool:
	## ◀ ▶ on the selected row. A tap moves a slider 5, the held repeat 10.
	var row: String = selected_row()
	if row == "caps":
		cap_cursor = posmod(cap_cursor + step, CafBuild.COLUMNS.size())
		_refresh()
		return true
	if wardrobe != null and row in ["rashguard_kit", "trunks_kit"]:
		if not _change_kit(row, step):
			return false
	elif not CafEditRows.change(profile, row, step, not held):
		return false
	_shape_dirty = true
	_refresh()
	return true


func activate_row() -> void:
	## Open the name keyboard, accept the build, or advance the selected option.
	var row: String = selected_row()
	if row in NAME_ROWS:
		open_keyboard(NAME_ROWS.find(row))
	elif row == "caps":
		change_cap(1)
	elif row in ["save", "continue"]:
		close(true)
	elif row == "face_scan":
		scan_panel = FaceScanPanel.open_over(self)
	elif CafEditRows.steps(row):
		change_row(1)


func open_keyboard(field: int = 0) -> OnScreenKeyboard:
	## □ / ✕ on a name: controller QWERTY for first name, last name and nickname.
	get_viewport().gui_release_focus()
	keyboard = OnScreenKeyboard.open(self, [first_name_edit, last_name_edit, nickname_edit], field)
	keyboard.position = Vector2(660.0, 440.0)
	PadGlyphs.set_text(footer_label, _prompts())
	keyboard.closed.connect(func() -> void:
		keyboard = null
		_refresh())
	return keyboard


func face_scan_closed(panel: FaceScanPanel) -> void:
	_saved_state = var_to_str(profile.to_dict()) if panel.wrote else _saved_state
	panel.queue_free()
	_refresh()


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
	elif event.is_action_pressed(KEYBOARD, true) and selected_row() == "caps":
		change_cap(-1)
	elif not build_setup and event.is_action_pressed(KEYBOARD) and selected_row() in NAME_ROWS:
		# □ only on a name row: it opened the keyboard from any row, unprompted (review F11).
		open_keyboard(NAME_ROWS.find(selected_row()))
	elif _pad_pressed(event, JOY_BUTTON_Y) and CafShapeRows.is_row(selected_row()):
		reset_row()
	elif _pad_pressed(event, JOY_BUTTON_LEFT_SHOULDER):
		jump_group(-1)
	elif _pad_pressed(event, JOY_BUTTON_RIGHT_SHOULDER):
		jump_group(1)
	elif event.is_action_pressed(&"ui_accept"):
		UiAudio.cue(UiAudio.Cue.CONFIRM)
		if leaving:
			close(true)
		elif category < 0:
			open_category(cursor)
		else:
			activate_row()
	elif event.is_action_pressed(&"ui_cancel"):
		UiAudio.cue(UiAudio.Cue.BACK)
		back()
	else:
		return
	UiAudio.cue(UiAudio.Cue.FOCUS)
	get_viewport().set_input_as_handled()


static func _pad_pressed(event: InputEvent, button: JoyButton) -> bool:
	return event is InputEventJoypadButton and event.pressed and (event as InputEventJoypadButton).button_index == button


func close(save: bool) -> void:
	if save and not build_setup:
		_collect_text()
		var error: Error = profile.save(profile_path)
		if error != OK:
			# Names the problem and the way on, with the prompts kept (review F20).
			leaving = true
			PadGlyphs.set_text(footer_label, "%s    %s" % [LocalText.message("COULD NOT SAVE THE FIGHTER."), UiKit.prompt_text([["✕", "Try again"], ["○", "Exit without saving"]])])
			return
		_saved_state = var_to_str(profile.to_dict())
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
			build_view.refresh(profile, selected_row(), cap_key())
			PadGlyphs.set_text(footer_label, _prompts())
		return
	if menu_list == null or menu_list.title_label == null:
		return
	_collect_text()
	if category < 0:
		var summaries: PackedStringArray = []
		for name: String in CafEditRows.CATEGORIES:
			summaries.append(category_summary(name))
		menu_list.note = ""
		menu_list.show_rows("Categories", CafEditRows.CATEGORIES, summaries, cursor, false)
		detail.show_view("")
	else:
		var name: String = categories[category]
		var rows: PackedStringArray = CafEditRows.rows(name)
		var labels: PackedStringArray = []
		var values: PackedStringArray = []
		var amounts: PackedFloat32Array = []
		var positions: PackedStringArray = []
		var on_hair: bool = selected_row() == "hair_style"
		var group: Array = Haircuts.group_of(profile.hair_style) if on_hair else CafShapeRows.group_of(selected_row())
		var title: String = name if group.is_empty() or (not on_hair and CafShapeRows.GROUPS[name].size() < 2) else "%s, %s" % [LocalText.label(name), LocalText.label(String(group[0]))]
		for row: String in rows:
			labels.append(CafEditRows.label(row))
			values.append(CafEditRows.value(profile, row))
			positions.append(CafEditRows.position(profile, row))
			if CafShapeRows.is_row(row):
				amounts.append(CafShapeRows.amount(profile, CafShapeRows.slider_of(row)))
		menu_list.show_rows(title, labels, values, cursor, can_change(selected_row()), amounts, positions)
		detail.show_view(String(CATEGORY_VIEWS.get(name, "")))
	detail.refresh(profile, selected_row())
	card.refresh(profile)
	PadGlyphs.set_text(footer_label, _prompts())


func _prompts() -> String:
	var row: String = selected_row()
	if _typing():
		return ""  # the keyboard shows its own prompts (review F12)
	if leaving:
		return UiKit.prompt_text([["✕", "Save and exit"], ["○", "Discard changes"], ["▲▼", "Keep editing"]])
	if category < 0:
		return UiKit.prompt_text([["▲▼", "Category"], ["✕", "Save and exit" if categories[cursor] == "FINISHED" else "Select"], ["○", "Exit without saving" if unsaved_changes() else "Exit"], ["RS", "Turn"]])
	if CafShapeRows.is_row(row):
		return UiKit.prompt_text([["▲▼", "Item"], ["◀▶", "Change"], ["△", "Preset"]] + ([["L1 R1", "Group"]] if CafShapeRows.GROUPS[categories[category]].size() > 1 else []) + [["○", "Back"], ["RS", "Turn"]])
	if row == "hair_style":
		return UiKit.prompt_text([["▲▼", "Item"], ["◀▶", "Change"], ["L1 R1", "Group"], ["○", "Back"], ["RS", "Turn"]])
	if CafEditRows.steps(row) and not can_change(row):
		return UiKit.prompt_text([["▲▼", "Item"], ["○", "Back"], ["RS", "Turn"]])
	if row == "caps":
		return UiKit.prompt_text([["◀▶", "Rating"], ["✕", "Raise the cap"], ["□", "Lower the cap"], ["L1 R1", "5 points"], ["▲▼", "Item"], ["○", "Back"]])
	if row == "body":
		return UiKit.prompt_text([["LS", "Weight and height"], ["▲▼", "Item"], ["○", "Back"], ["RS", "Turn"]])
	if row == "face_scan":
		return UiKit.prompt_text([["✕", "Select"], ["▲▼", "Item"], ["○", "Back"], ["RS", "Turn"]])
	if row in NAME_ROWS:
		return UiKit.prompt_text([["✕", "Edit name"], ["▲▼", "Item"], ["○", "Back"], ["RS", "Turn"]])
	if row in ["continue", "save"]:
		return UiKit.prompt_text([["✕", "Continue to origin gym" if row == "continue" else "Save and continue"], ["○", "Back"]])
	return UiKit.prompt_text([["▲▼", "Item"], ["◀▶", "Change"], ["○", "Back"], ["RS", "Turn"]])
