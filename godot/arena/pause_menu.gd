class_name PauseMenu
extends CanvasLayer
## Pauses the scene tree. Navigate with the directional pad, Cross confirms
## and Circle goes back.
## Example: PauseMenu.create(arena)

const ACTION: StringName = &"pause_menu"
const TITLE_SCENE_PATH: String = "res://arena/title_presentation.tscn"
## No RESTART (operator 18/12/2026: "restart do que? não tem que ter restart", "bugou o
## jogo por completo"). The last row is the way out of where the arena is: QUIT TO MAIN
## MENU only in Learn to Play; a career bout and the academy set their own (set_leave).
const ITEMS: PackedStringArray = ["RESUME", "MOVES", "QUIT TO MAIN MENU"]
const MOVES: int = 1
const LEAVE: int = 2
const MAIN_WIDTH: float = 440.0
const MOVES_WIDTH: float = 800.0
const HEADER_HEIGHT: float = 100.0
const MENU_MARKS: Array[BroadcastStyle.Mark] = [
	BroadcastStyle.Mark.PLAY,
	BroadcastStyle.Mark.MOVES, BroadcastStyle.Mark.EXIT,
]
const MOVES_PADDING_X: float = 28.0
const MOVES_PADDING_Y: float = 18.0

var arena: GrapplingArena
var buttons: Array[Button] = []
var main_page: VBoxContainer
var moves_page: VBoxContainer
var moves_sheet: MovesSheet
var opened: bool = false
var leave_label: String = ITEMS[LEAVE]
## Empty: back to the main menu (Learn to Play).
var leave_action: Callable
var leave_confirm: String = ""
var _asked: bool = false


static func create(owner_arena: GrapplingArena) -> PauseMenu:
	var menu: PauseMenu = PauseMenu.new()
	menu.name = "PauseMenu"
	menu.arena = owner_arena
	owner_arena.add_child(menu)
	return menu


static func install(parent: Node, label: String, action: Callable) -> PauseMenu:
	## The pause of a place that is not an arena (the strength gym had none: operator
	## 18/12/2026, "não consigo apertar pause menu para sair da sessão"): RESUME and the
	## way out, no MOVES.
	## Example: PauseMenu.install(gym, "LEAVE THE GYM", gym.finish)
	var menu: PauseMenu = PauseMenu.new()
	menu.name = "PauseMenu"
	menu.set_leave(label, action)
	parent.add_child(menu)
	return menu


static func ensure_pad_buttons() -> void:
	## Install the DualSense confirm/back mapping and remove keyboard bindings.
	for action: StringName in [&"ui_accept", &"ui_cancel", &"ui_up", &"ui_down", &"ui_left", &"ui_right", &"ui_focus_next", &"ui_focus_prev", &"ui_select"]:
		for event: InputEvent in InputMap.action_get_events(action):
			if event is InputEventKey:
				InputMap.action_erase_event(action, event)
	_ensure_button(&"ui_accept", JOY_BUTTON_A)
	_ensure_button(&"ui_cancel", JOY_BUTTON_B)


static func _ensure_button(action: StringName, button: JoyButton) -> void:
	for event: InputEvent in InputMap.action_get_events(action):
		if event is InputEventJoypadButton and event.button_index == button:
			return
	var pad: InputEventJoypadButton = InputEventJoypadButton.new()
	pad.button_index = button
	pad.device = -1
	InputMap.action_add_event(action, pad)


func _ready() -> void:
	ensure_pad_buttons()
	add_to_group(KeyboardPad.GROUP_PLAY)
	layer = 10
	process_mode = Node.PROCESS_MODE_ALWAYS
	var shade: ColorRect = ColorRect.new()
	shade.color = BroadcastStyle.SCRIM
	shade.set_anchors_preset(Control.PRESET_FULL_RECT)
	add_child(shade)
	_build_backdrop(shade)
	main_page = _page(shade, 0.48)
	main_page.add_child(_header("PAUSED", MAIN_WIDTH))
	for index: int in range(ITEMS.size()):
		var button: Button = Button.new()
		button.text = LocalText.label(ITEMS[index])
		button.custom_minimum_size = Vector2(MAIN_WIDTH, 57.0)
		_style_button(button)
		_add_button_mark(button, MENU_MARKS[index])
		button.pressed.connect(choose.bind(index))
		main_page.add_child(button)
		buttons.append(button)
	buttons[MOVES].visible = arena != null  # there are no moves to list outside a bout
	buttons[LEAVE].text = LocalText.label(leave_label)
	moves_page = _page(shade)
	moves_page.add_child(_header("MOVES", MOVES_WIDTH))
	var moves_box: PanelContainer = _moves_panel()
	moves_page.add_child(moves_box)
	moves_sheet = MovesSheet.new()
	moves_box.add_child(moves_sheet)
	var back: CenterContainer = CenterContainer.new()
	back.add_child(HudRows.hints([["◀ ▶", "Category"], ["▲▼", "Move"], ["✕", "Change"], ["○", "Back"], ["OPTIONS", "Resume"]], 16))
	moves_page.add_child(back)
	visible = false


func _build_backdrop(shade: ColorRect) -> void:
	var ruleset: String = arena.ruleset if arena != null else "ufc_bjj"
	var image: TextureRect = BroadcastStyle.photo(shade, BroadcastStyle.venue_photo(ruleset), Rect2())
	image.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	image.anchor_left = 0.48
	var edge: ColorRect = BroadcastStyle.plate(shade, Rect2(), BroadcastStyle.CLOCK_PAPER)
	edge.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	edge.anchor_left = 0.48
	edge.anchor_right = 0.48
	edge.offset_right = 5.0


static func _add_button_mark(button: Button, drawing: BroadcastStyle.Mark) -> void:
	var icon: Control = BroadcastStyle.mark(button, drawing, Vector2(22, 17), Color.WHITE)
	icon.modulate = BroadcastStyle.READOUT
	button.focus_entered.connect(func() -> void: icon.modulate = UiFocus.TEXT)
	button.focus_exited.connect(func() -> void: icon.modulate = BroadcastStyle.READOUT)


func _header(text: String, width: float = MAIN_WIDTH) -> Control:
	var bar: ColorRect = ColorRect.new()
	bar.mouse_filter = Control.MOUSE_FILTER_IGNORE
	bar.color = BroadcastStyle.DESK
	bar.custom_minimum_size = Vector2(width, HEADER_HEIGHT)
	BroadcastStyle.plate(bar, Rect2(0, 96, width, 4), BroadcastStyle.CLOCK_PAPER)
	var logo: TextureRect = TextureRect.new()
	logo.name = "OpenMatLogo"
	logo.texture = preload("res://assets/presentation/open-mat-pause-logo.png")
	logo.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	logo.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	logo.position = Vector2(22.0, 16.0)
	logo.size = Vector2(117.0, 60.0)
	bar.add_child(logo)
	var title: Label = BroadcastStyle.label(LocalText.message(text), 42, Color.WHITE, true)
	title.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	title.position = Vector2(150.0, 0.0)
	title.size = Vector2(width - 177.0, HEADER_HEIGHT)
	bar.add_child(title)
	return bar


static func _moves_panel() -> PanelContainer:
	## Rectangular broadcast card aligned under the MOVES header (StyleBoxFlat.skew
	## scales with height and sheared tall multi-line text outside the panel).
	var box: PanelContainer = PanelContainer.new()
	box.mouse_filter = Control.MOUSE_FILTER_IGNORE
	box.custom_minimum_size = Vector2(MOVES_WIDTH, 0.0)
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = BroadcastStyle.DESK
	style.border_width_left = 4
	style.border_color = BroadcastStyle.DESK_RIM
	style.content_margin_left = MOVES_PADDING_X
	style.content_margin_right = MOVES_PADDING_X
	style.content_margin_top = MOVES_PADDING_Y
	style.content_margin_bottom = MOVES_PADDING_Y
	box.add_theme_stylebox_override("panel", style)
	return box


static func _style_button(button: Button) -> void:
	button.alignment = HORIZONTAL_ALIGNMENT_LEFT
	button.add_theme_font_override("font", BroadcastStyle.font(true))
	button.add_theme_font_size_override("font_size", 24)
	UiFocus.style_list_button(button, BroadcastStyle.DESK, BroadcastStyle.READOUT, BroadcastStyle.DESK_RIM, 0.0, 60)


func _page(parent: Control, right_anchor: float = 1.0) -> VBoxContainer:
	var center: CenterContainer = CenterContainer.new()
	center.set_anchors_preset(Control.PRESET_FULL_RECT)
	center.anchor_right = right_anchor
	parent.add_child(center)
	var box: VBoxContainer = VBoxContainer.new()
	box.add_theme_constant_override("separation", 14)
	center.add_child(box)
	return box


func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed(ACTION):
		toggle()
		get_viewport().set_input_as_handled()
	elif opened and moves_page.get_parent().visible and event.is_action_pressed(&"ui_cancel"):
		show_main()
		get_viewport().set_input_as_handled()
	elif opened and moves_page.get_parent().visible and _tab_step(event) != 0:
		moves_sheet.switch_tab(_tab_step(event))
		get_viewport().set_input_as_handled()
	elif opened and moves_page.get_parent().visible and _pick_move(event):
		get_viewport().set_input_as_handled()
	elif opened and main_page.get_parent().visible and event.is_action_pressed(&"ui_cancel"):
		close()
		get_viewport().set_input_as_handled()


func _pick_move(event: InputEvent) -> bool:
	## D-pad ▲ ▼ and ✕ on the Moves page: the animation of a command (MovesSheet).
	if event.is_action_pressed(&"ui_accept"):
		moves_sheet.change()
	elif event.is_action_pressed(&"ui_up"):
		moves_sheet.move(-1)
	elif event.is_action_pressed(&"ui_down"):
		moves_sheet.move(1)
	else:
		return false
	return true


static func _tab_step(event: InputEvent) -> int:
	## D-pad ◀ ▶ on the Moves page: -1 / +1, 0 for anything else.
	if event.is_action_pressed(&"ui_left"):
		return -1
	return 1 if event.is_action_pressed(&"ui_right") else 0


func toggle() -> void:
	if opened:
		close()
	else:
		open()


func open() -> void:
	opened = true
	visible = true
	get_tree().paused = true
	show_main()


func close() -> void:
	opened = false
	visible = false
	get_tree().paused = false


func show_main() -> void:
	main_page.get_parent().visible = true
	moves_page.get_parent().visible = false
	_asked = false
	buttons[LEAVE].text = LocalText.label(leave_label)
	buttons[0].grab_focus()


func set_leave(label: String, action: Callable, confirm: String = "") -> void:
	## The way out of where this arena is. With `confirm`, the first ✕ only shows it and
	## the second leaves (a bout left is a loss).
	## Example: menu.set_leave("LEAVE FIGHT", exit.forfeit, "FORFEIT? CONFIRM")
	leave_label = label
	leave_action = action
	leave_confirm = confirm
	if not buttons.is_empty():
		buttons[LEAVE].text = LocalText.label(label)


func choose(index: int) -> void:
	match index:
		0:
			close()
		MOVES:
			moves_sheet.show_for(arena)
			main_page.get_parent().visible = false
			moves_page.get_parent().visible = true
		LEAVE:
			leave()


func leave() -> void:
	if not leave_confirm.is_empty() and not _asked:
		_asked = true
		buttons[LEAVE].text = LocalText.label(leave_confirm)
		return
	if not leave_action.is_valid():
		# Whoever set the way out is gone (a warm-up that gave way to the bout): a career
		# bout is still left by forfeit, never to the main menu.
		var career: Node = arena.get_node_or_null("CareerBoutExit") if arena != null else null
		if career != null:
			close()
			career.call("forfeit")
		else:
			quit_to_main_menu()
		return
	close()
	leave_action.call()


func quit_to_main_menu() -> TitlePresentation:
	close()
	var packed: PackedScene = load(TITLE_SCENE_PATH) as PackedScene
	var title: TitlePresentation = packed.instantiate() as TitlePresentation
	title.skip_to_main_menu = true
	if get_tree() != null:
		get_tree().root.add_child(title)
		get_tree().current_scene = title
	if arena != null:
		arena.queue_free()
	return title
