class_name CreateAFighter
extends Control
## CREATE A FIGHTER — BASIC INFO + HEIGHT/PHYSIQUE, after the original CAF screen
## ("<LS> adjusts physique, <RS> adjusts height", caf.ytx). The physique cursor walks
## the original 41x41 grid (0x82a3eb50) and the live preview reshapes the rig with
## CafPhysique (corner blend of c_p_b.cpb). Saved to CafProfile.SAVE_PATH.
## Controls: LS physique · RS ↕ height · L1/R1 weight · ✕ save · ○ back.
## Example: add_child(CreateAFighter.new()); screen.closed.connect(_on_closed)

signal closed(saved: bool)

const PREVIEW_CLIP: String = "AA000_00_A"
const STICK_DEADZONE: float = 0.25
const CELLS_PER_SECOND: float = 14.0
const CM_PER_SECOND: float = 16.0
const GRID_PIXELS: float = 360.0
const WEIGHT_DOWN: StringName = &"caf_weight_down"
const WEIGHT_UP: StringName = &"caf_weight_up"
const ARCHETYPE_NEXT: StringName = &"caf_archetype_next"
const KEYBOARD: StringName = &"caf_keyboard"
## D-pad rows above the ratings: appearance, cycled with ← →.
const APPEARANCE_ROWS: PackedStringArray = ["face", "skin", "hair"]
const CLASS_PREV: StringName = &"caf_class_prev"
const CLASS_NEXT: StringName = &"caf_class_next"
const SELECT_PREV: StringName = &"caf_select_prev"
const SELECT_NEXT: StringName = &"caf_select_next"
const UPGRADE: StringName = &"caf_upgrade"
const REFUND: StringName = &"caf_refund"
const TIER_COLORS: Array[Color] = [
	Color(0.86, 0.88, 0.92), Color(0.55, 0.85, 0.55), Color(0.40, 0.75, 1.0),
	Color(1.0, 0.80, 0.30), Color(1.0, 0.45, 0.35),
]
const COUNTRY_NAMES: Dictionary = {
	"br": "BRAZIL", "us": "UNITED STATES", "ca": "CANADA", "gb": "GREAT BRITAIN", "jp": "JAPAN"
}

var profile: CafProfile
var preview_rig: FighterRig
var first_name_edit: LineEdit
var last_name_edit: LineEdit
var nickname_edit: LineEdit
var country_button: OptionButton
var physique_grid: Control
var physique_label: Label
var height_label: Label
var weight_label: Label
var class_label: Label
var archetype_label: Label
var style_label: Label
var rating_rows: Dictionary = {}
var signature_labels: Array[Label] = []
var progress_label: Label
var appearance_label: Label
var keyboard: OnScreenKeyboard
var _dressed_appearance: String = ""
## Upgrade cursor over the 13 rating keys (physical first, then offense/defense).
var selected_rating: int = 0
var _session_upgrades: Dictionary = {}
var _cell_accumulator: Vector2 = Vector2.ZERO
var _height_accumulator: float = 0.0
var _shape_dirty: bool = true


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	PauseMenu.ensure_pad_buttons()
	_ensure_weight_actions()
	profile = CafProfile.load_saved()
	if profile == null:
		profile = CafProfile.new()
	var backdrop: ColorRect = ColorRect.new()
	backdrop.color = Color(0.045, 0.045, 0.055)
	backdrop.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(backdrop)
	_build_preview()
	_build_basic_panel()
	_build_archetype_panel()
	_build_physique_panel()
	var header: BroadcastPanel = TitlePresentation._make_bar(
		"OPEN MAT 26  ·  CREATE A FIGHTER", 760.0, BroadcastStyle.RED
	)
	header.position = Vector2(88.0, 64.0)
	add_child(header)
	var footer: BroadcastPanel = TitlePresentation._make_bar(
		"LS PHYSIQUE  ·  RS HEIGHT  ·  L2/R2 CLASS  ·  L1/R1 WEIGHT  ·  △ ARCHETYPE  ·  □ NAME  ·  D-PAD ↕ ROW ◀▶ CHANGE  ·  ✕ SAVE  ·  ○ BACK",
		1560.0,
		BroadcastStyle.BLUE
	)
	footer.position = Vector2((1920.0 - 1560.0) * 0.5, 980.0)
	add_child(footer)
	_refresh_labels()


static func _ensure_weight_actions() -> void:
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


func _process(delta: float) -> void:
	if not _typing():
		_read_sticks(delta)
	if _shape_dirty and preview_rig != null:
		profile.apply_to(preview_rig)
		_shape_dirty = false
	if preview_rig != null and _dressed_appearance != _appearance_key():
		redress_preview()
	if preview_rig != null:
		preview_rig.advance_pose(delta)
		preview_rig.rotation.y += delta * 0.35


func _typing() -> bool:
	if is_instance_valid(keyboard):
		return true
	var focused: Control = get_viewport().gui_get_focus_owner()
	return focused is LineEdit


func open_keyboard(field: int = 0) -> OnScreenKeyboard:
	## □ / TAB: controller QWERTY for first name, last name and nickname.
	get_viewport().gui_release_focus()
	keyboard = OnScreenKeyboard.open(self, [first_name_edit, last_name_edit, nickname_edit], field)
	keyboard.closed.connect(func() -> void: keyboard = null)
	return keyboard


func _read_sticks(delta: float) -> void:
	var left: Vector2 = Vector2(Input.get_joy_axis(0, JOY_AXIS_LEFT_X), Input.get_joy_axis(0, JOY_AXIS_LEFT_Y))
	if _keyboard_grid():
		left += Vector2(
			float(Input.is_physical_key_pressed(KEY_RIGHT)) - float(Input.is_physical_key_pressed(KEY_LEFT)),
			float(Input.is_physical_key_pressed(KEY_DOWN)) - float(Input.is_physical_key_pressed(KEY_UP))
		)
	var right_y: float = Input.get_joy_axis(0, JOY_AXIS_RIGHT_Y)
	move_physique(_dead(left) * CELLS_PER_SECOND * delta)
	change_height(-_dead_axis(right_y) * CM_PER_SECOND * delta)


func _keyboard_grid() -> bool:
	# Arrow keys (not the D-pad, used for upgrades) drive the grid while nothing has focus.
	return get_viewport().gui_get_focus_owner() == null


static func _dead(value: Vector2) -> Vector2:
	return value if value.length() > STICK_DEADZONE else Vector2.ZERO


static func _dead_axis(value: float) -> float:
	return value if absf(value) > STICK_DEADZONE else 0.0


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
	_refresh_labels()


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
		_refresh_labels()


func change_weight(lbs: int) -> void:
	profile.change_weight(lbs)
	_refresh_labels()


func change_weight_class(step: int) -> void:
	profile.change_weight_class(step)
	_refresh_labels()


static func rating_keys() -> PackedStringArray:
	var keys: PackedStringArray = CafArchetype.PHYSICAL.duplicate()
	for area: String in CafArchetype.SKILL_AREAS:
		keys.append(area + "_offense")
		keys.append(area + "_defense")
	return keys


func select_rating(step: int) -> void:
	## Rows: appearance (negative indices) then ratings.
	var rows: int = APPEARANCE_ROWS.size() + rating_keys().size()
	var row: int = posmod(selected_rating + APPEARANCE_ROWS.size() + step, rows)
	selected_rating = row - APPEARANCE_ROWS.size()
	_refresh_labels()


func selected_appearance() -> String:
	return APPEARANCE_ROWS[selected_rating + APPEARANCE_ROWS.size()] if selected_rating < 0 else ""


func change_appearance(key: String, step: int) -> void:
	profile.cycle_appearance(key, step)
	_refresh_labels()


func _appearance_key() -> String:
	return "%d/%d/%d" % [profile.face, profile.skin_shade, profile.hair_color]


func redress_preview() -> void:
	CafCharacter.dress(preview_rig, profile.character(), profile.appearance().merged(
		{"rashguard": Color(0.18, 0.42, 0.82), "trunks": Color(0.18, 0.42, 0.82).darkened(0.45)}
	))
	_dressed_appearance = _appearance_key()
	_shape_dirty = true


func upgrade_selected() -> bool:
	if selected_rating < 0:
		change_appearance(selected_appearance(), 1)
		return true
	var key: String = rating_keys()[selected_rating]
	if not profile.upgrade(key):
		return false
	_session_upgrades[key] = int(_session_upgrades.get(key, 0)) + 1
	_refresh_labels()
	return true


func refund_selected() -> bool:
	## Only purchases made on this visit can be undone (○ BACK discards them all).
	if selected_rating < 0:
		change_appearance(selected_appearance(), -1)
		return true
	var key: String = rating_keys()[selected_rating]
	if int(_session_upgrades.get(key, 0)) <= 0 or not profile.refund(key):
		return false
	_session_upgrades[key] = int(_session_upgrades[key]) - 1
	_refresh_labels()
	return true


func change_archetype(step: int) -> void:
	profile.cycle_archetype(step)
	_refresh_labels()


func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed(WEIGHT_DOWN, true):
		change_weight(-1)
	elif event.is_action_pressed(WEIGHT_UP, true):
		change_weight(1)
	elif event.is_action_pressed(CLASS_PREV) and not _typing():
		change_weight_class(-1)
	elif event.is_action_pressed(CLASS_NEXT) and not _typing():
		change_weight_class(1)
	elif event.is_action_pressed(KEYBOARD) and not _typing():
		open_keyboard()
	elif event.is_action_pressed(ARCHETYPE_NEXT) and not _typing():
		change_archetype(1)
	elif event.is_action_pressed(SELECT_PREV, true) and not _typing():
		select_rating(-1)
	elif event.is_action_pressed(SELECT_NEXT, true) and not _typing():
		select_rating(1)
	elif event.is_action_pressed(UPGRADE, true) and not _typing():
		upgrade_selected()
	elif event.is_action_pressed(REFUND, true) and not _typing():
		refund_selected()
	elif event.is_action_pressed(&"ui_cancel"):
		if _typing():
			get_viewport().gui_release_focus()
		else:
			close(false)
	elif event.is_action_pressed(&"ui_accept") and not _typing():
		close(true)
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
	profile.first_name = first_name_edit.text.strip_edges()
	profile.last_name = last_name_edit.text.strip_edges()
	profile.nickname = nickname_edit.text.strip_edges()
	profile.country = CafProfile.COUNTRIES[maxi(country_button.selected, 0)]
	profile.clamp_values()


func _refresh_labels() -> void:
	if physique_label == null:
		return
	physique_label.text = "PHYSIQUE  X %d  ·  Y %d" % [roundi(profile.physique_x()), roundi(profile.physique_y())]
	height_label.text = "HEIGHT  %d CM  (%s)" % [profile.height_cm, profile.height_feet_inches()]
	weight_label.text = "WEIGHT  %d LBS" % profile.weight_lbs
	class_label.text = "L2  ◀  %s  ▶  R2" % profile.weight_class().to_upper()
	if appearance_label != null:
		var marks: Array[String] = []
		for key: String in APPEARANCE_ROWS:
			marks.append("▶ " if selected_appearance() == key else "   ")
		appearance_label.text = "%sFACE  %d / %d\n%sSKIN  %s\n%sHAIR  %s" % [
			marks[0], profile.face + 1, CafProfile.FACE_COUNT,
			marks[1], CafProfile.SKIN_NAMES[profile.skin_shade],
			marks[2], CafProfile.HAIR_NAMES[profile.hair_color],
		]
	_refresh_archetype()
	physique_grid.queue_redraw()


func _build_preview() -> void:
	var container: SubViewportContainer = SubViewportContainer.new()
	container.stretch = true
	container.position = Vector2(620.0, 120.0)
	container.size = Vector2(680.0, 840.0)
	container.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(container)
	var viewport: SubViewport = SubViewport.new()
	viewport.own_world_3d = true
	viewport.transparent_bg = true
	container.add_child(viewport)
	var world: Node3D = Node3D.new()
	viewport.add_child(world)
	var camera: Camera3D = Camera3D.new()
	camera.position = Vector3(0.0, 1.05, 3.4)
	camera.fov = 42.0
	world.add_child(camera)
	var key_light: DirectionalLight3D = DirectionalLight3D.new()
	key_light.rotation_degrees = Vector3(-30.0, 30.0, 0.0)
	world.add_child(key_light)
	var environment: WorldEnvironment = WorldEnvironment.new()
	environment.environment = Environment.new()
	environment.environment.background_mode = Environment.BG_CLEAR_COLOR
	environment.environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.environment.ambient_light_color = Color(0.55, 0.55, 0.6)
	world.add_child(environment)
	preview_rig = FighterRig.new()
	preview_rig.name = "PreviewFighter"
	world.add_child(preview_rig)
	preview_rig.setup(Color(0.18, 0.42, 0.82), profile.character(), profile.appearance())
	_dressed_appearance = _appearance_key()
	preview_rig.play_clip(PREVIEW_CLIP)
	var card: PanelContainer = TitlePresentation._card_box(Vector2(330.0, 120.0), BroadcastStyle.PANEL)
	card.position = Vector2(640.0, 820.0)
	add_child(card)
	appearance_label = _caption("", 19, Color.WHITE)
	card.add_child(appearance_label)


func _build_basic_panel() -> void:
	var box: PanelContainer = TitlePresentation._card_box(Vector2(480.0, 430.0), BroadcastStyle.PANEL)
	box.position = Vector2(88.0, 150.0)
	add_child(box)
	var stack: VBoxContainer = VBoxContainer.new()
	stack.add_theme_constant_override("separation", 10)
	box.add_child(stack)
	stack.add_child(_caption("BASIC INFO"))
	stack.add_child(_caption("□  EDIT NAMES (FIRST · LAST · NICKNAME)", 16, Color(0.76, 0.78, 0.84)))
	first_name_edit = _line_edit(stack, "FIRST NAME", profile.first_name, CafProfile.NAME_MAX)
	last_name_edit = _line_edit(stack, "LAST NAME", profile.last_name, CafProfile.NAME_MAX)
	nickname_edit = _line_edit(stack, "NICKNAME", profile.nickname, CafProfile.NICKNAME_MAX)
	stack.add_child(_caption("COUNTRY", 16))
	country_button = OptionButton.new()
	for code: String in CafProfile.COUNTRIES:
		country_button.add_icon_item(BroadcastStyle.flag(code), COUNTRY_NAMES.get(code, code.to_upper()))
	country_button.selected = maxi(CafProfile.COUNTRIES.find(profile.country), 0)
	country_button.add_theme_font_override("font", BroadcastStyle.font(true))
	country_button.add_theme_font_size_override("font_size", 20)
	country_button.add_theme_constant_override("icon_max_width", 42)
	country_button.custom_minimum_size = Vector2(420.0, 48.0)
	country_button.get_popup().add_theme_constant_override("icon_max_width", 42)
	stack.add_child(country_button)


func _line_edit(parent: Control, caption: String, value: String, max_length: int) -> LineEdit:
	parent.add_child(_caption(caption, 16))
	var edit: LineEdit = LineEdit.new()
	edit.text = value
	edit.max_length = max_length
	edit.custom_minimum_size = Vector2(420.0, 44.0)
	edit.add_theme_font_override("font", BroadcastStyle.font(true))
	edit.add_theme_font_size_override("font_size", 22)
	edit.text_submitted.connect(func(_text: String) -> void: get_viewport().gui_release_focus())
	parent.add_child(edit)
	return edit


func _build_physique_panel() -> void:
	var box: PanelContainer = TitlePresentation._card_box(Vector2(480.0, 760.0), BroadcastStyle.PANEL)
	box.position = Vector2(1920.0 - 480.0 - 88.0, 150.0)
	add_child(box)
	var stack: VBoxContainer = VBoxContainer.new()
	stack.add_theme_constant_override("separation", 12)
	box.add_child(stack)
	stack.add_child(_caption("HEIGHT / PHYSIQUE"))
	physique_grid = Control.new()
	physique_grid.custom_minimum_size = Vector2(GRID_PIXELS, GRID_PIXELS)
	physique_grid.draw.connect(_draw_grid)
	physique_grid.gui_input.connect(_on_grid_input)
	stack.add_child(physique_grid)
	physique_label = _caption("", 20, Color.WHITE)
	stack.add_child(physique_label)
	height_label = _caption("", 24, Color.WHITE)
	stack.add_child(height_label)
	weight_label = _caption("", 24, Color.WHITE)
	stack.add_child(weight_label)
	class_label = _caption("", 18, BroadcastStyle.RED)
	stack.add_child(class_label)
	var spacer: Control = Control.new()
	spacer.custom_minimum_size = Vector2(0.0, 18.0)
	stack.add_child(spacer)
	stack.add_child(_caption("SIGNATURE TECHNIQUES", 18))
	for i: int in range(4):
		var technique: Label = _caption("", 17, Color(0.86, 0.88, 0.92))
		technique.clip_text = true
		technique.custom_minimum_size = Vector2(430.0, 0.0)
		stack.add_child(technique)
		signature_labels.append(technique)


func _draw_grid() -> void:
	var size_px: float = GRID_PIXELS
	physique_grid.draw_rect(Rect2(Vector2.ZERO, Vector2(size_px, size_px)), Color(0.08, 0.08, 0.1))
	for line: int in range(0, CafPhysique.GRID_CELLS + 1, 5):
		var at: float = size_px * line / CafPhysique.GRID_CELLS
		var tint: Color = Color(1, 1, 1, 0.22 if line == 20 else 0.08)
		physique_grid.draw_line(Vector2(at, 0.0), Vector2(at, size_px), tint)
		physique_grid.draw_line(Vector2(0.0, at), Vector2(size_px, at), tint)
	var cursor: Vector2 = Vector2(profile.physique_cell) / CafPhysique.GRID_CELLS * size_px
	physique_grid.draw_circle(cursor, 11.0, BroadcastStyle.RED)
	physique_grid.draw_arc(cursor, 15.0, 0.0, TAU, 24, Color.WHITE, 2.0)


func _on_grid_input(event: InputEvent) -> void:
	if event is InputEventMouseButton and event.pressed or event is InputEventMouseMotion and event.button_mask:
		var local: Vector2 = (event as InputEventMouse).position / GRID_PIXELS * CafPhysique.GRID_CELLS
		set_physique_cell(Vector2i(roundi(local.x), roundi(local.y)))


static func _caption(text: String, size: int = 22, color: Color = BroadcastStyle.RED) -> Label:
	var label: Label = BroadcastStyle.label(text, size, color, true)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	return label


func _build_archetype_panel() -> void:
	var box: PanelContainer = TitlePresentation._card_box(Vector2(480.0, 400.0), BroadcastStyle.PANEL)
	box.position = Vector2(88.0, 560.0)
	add_child(box)
	var stack: VBoxContainer = VBoxContainer.new()
	stack.add_theme_constant_override("separation", 4)
	box.add_child(stack)
	stack.add_child(_caption("ARCHETYPE   △ CHANGE", 18))
	archetype_label = _caption("", 26, Color.WHITE)
	stack.add_child(archetype_label)
	style_label = _caption("", 14, Color(0.70, 0.72, 0.78))
	stack.add_child(style_label)
	progress_label = _caption("", 17, Color(1.0, 0.80, 0.30))
	stack.add_child(progress_label)
	for key: String in CafArchetype.PHYSICAL:
		rating_rows[key] = _rating_row(stack, CafArchetype.PHYSICAL_LABELS[key])
	for area: String in CafArchetype.SKILL_AREAS:
		rating_rows[area] = _rating_row(stack, CafArchetype.SKILL_LABELS[area])


func _rating_row(parent: Control, caption: String) -> Dictionary:
	var row: HBoxContainer = HBoxContainer.new()
	row.add_theme_constant_override("separation", 10)
	parent.add_child(row)
	var name_label: Label = _caption(caption, 15, Color(0.82, 0.84, 0.88))
	name_label.custom_minimum_size = Vector2(210.0, 24.0)
	row.add_child(name_label)
	var track: ColorRect = ColorRect.new()
	track.color = Color(0.20, 0.21, 0.24)
	track.custom_minimum_size = Vector2(120.0, 10.0)
	track.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	row.add_child(track)
	var fill: ColorRect = ColorRect.new()
	fill.size = Vector2(0.0, 10.0)
	track.add_child(fill)
	var value: Label = _caption("", 17, Color.WHITE)
	value.custom_minimum_size = Vector2(80.0, 26.0)
	row.add_child(value)
	return {"fill": fill, "value": value, "name": name_label}


func _refresh_archetype() -> void:
	if archetype_label == null:
		return
	var archetype: CafArchetype = profile.archetype()
	archetype_label.text = archetype.display_name() + ("  ·  LOCKED" if profile.archetype_locked() else "")
	progress_label.text = "OVERALL %d   ·   SKILL POINTS %d   ·   RECORD %s" % [
		profile.overall(), profile.skill_points, profile.record_text()
	]
	style_label.text = "BASE STYLE: %s  ·  %d TECHNIQUES" % [
		archetype.style(), archetype.technique_levels().size()
	]
	var ratings: Dictionary = profile.ratings()
	var selected: String = rating_keys()[selected_rating] if selected_rating >= 0 else ""
	for key: String in CafArchetype.PHYSICAL:
		_set_row(rating_rows[key], [ratings[key]], [key == selected])
	for area: String in CafArchetype.SKILL_AREAS:
		_set_row(
			rating_rows[area],
			[ratings[area + "_offense"], ratings[area + "_defense"]],
			[selected == area + "_offense", selected == area + "_defense"]
		)
	var signature: PackedStringArray = archetype.signature_techniques(signature_labels.size())
	for i: int in range(signature_labels.size()):
		signature_labels[i].text = ("·  " + signature[i]) if i < signature.size() else ""


func _set_row(row: Dictionary, values: Array, selected: Array) -> void:
	## Offense drives the bar; the text shows "offense / defense" for skills and
	## brackets the rating under the upgrade cursor with its point cost.
	var lead: int = int(values[0])
	var fill: ColorRect = row["fill"]
	fill.size.x = 120.0 * lead / 100.0
	fill.color = TIER_COLORS[CafArchetype.rating_tier(lead)]
	var parts: PackedStringArray = []
	var any_selected: bool = false
	for i: int in range(values.size()):
		var text: String = str(int(values[i]))
		if selected[i]:
			any_selected = true
			text = "[%s]" % text
		parts.append(text)
	(row["name"] as Label).add_theme_color_override(
		"font_color", Color.WHITE if any_selected else Color(0.82, 0.84, 0.88)
	)
	var text: String = " / ".join(parts)
	if any_selected:
		var value: int = int(values[selected.find(true)])
		text += "   +%d PT" % CafProfile.upgrade_cost(value)
	(row["value"] as Label).text = text
	(row["value"] as Label).add_theme_color_override("font_color", fill.color)
