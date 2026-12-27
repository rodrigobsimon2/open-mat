class_name CourseMenu
extends Control
## LEARN TO PLAY asks which game to learn, with and without the gi (operator 27/12/2026: "Tem que
## ter um aprenda a jogar de kimono também"). Two rows where the main menu was, each with how many
## of its lessons are done; ○ goes back.
## Example: menu.picked.connect(func(in_gi: bool) -> void: title.launch_practice(in_gi))

signal picked(in_gi: bool)
signal closed

const ROWS: PackedStringArray = ["No-gi", "Gi"]
const PROMPTS: Array = [["▲▼ LS", "Navigate"], ["✕", "Select"], ["○", "Back"]]
const PROGRESS_WIDTH: float = 260.0

var buttons: Array[Button] = []


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(UiKit.scrim(0.55))
	var left: float = UiTokens.SAFE_X + 24.0
	var heading: Label = UiKit.screen_title("Learn to play")
	heading.position = Vector2(left, TitlePresentation.MENU_TOP - 96.0)
	add_child(heading)
	var stack: VBoxContainer = UiKit.menu_list(ROWS, TitlePresentation.MENU_WIDTH)
	stack.position = Vector2(left, TitlePresentation.MENU_TOP)
	add_child(stack)
	buttons = UiKit.buttons_of(stack)
	for index: int in buttons.size():
		_show_progress(buttons[index], index == 1)
		buttons[index].pressed.connect(picked.emit.bind(index == 1))
	var footer: RichTextLabel = UiKit.prompt_bar(PROMPTS)
	footer.fit_content = false
	footer.position = Vector2(left, 1080.0 - UiTokens.SAFE_Y - 48.0)
	footer.size = Vector2(TitlePresentation.LETTERING_LEFT - left, 48.0)
	add_child(footer)
	buttons[0].grab_focus()


func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed(&"ui_cancel"):
		get_viewport().set_input_as_handled()
		closed.emit()


static func progress_text(in_gi: bool, path: String = PracticeCoach.SAVE_PATH) -> String:
	## Example: progress_text(true) -> "4 OF 28 DONE"
	return LocalText.label("%d of %d done") % [PracticeCoach.saved_progress(in_gi, path).size(), PracticeLessons.course(in_gi).size()]


func _show_progress(row: Button, in_gi: bool) -> void:
	## On the cream plate of the focused row the text is dark, as the row's own.
	var label: Label = _progress(in_gi)
	row.add_child(label)
	row.focus_entered.connect(label.add_theme_color_override.bind("font_color", UiFocus.TEXT))
	row.focus_exited.connect(label.add_theme_color_override.bind("font_color", UiTokens.MUTED))


static func _progress(in_gi: bool) -> Label:
	var label: Label = Label.new()
	label.text = progress_text(in_gi)
	label.add_theme_font_override("font", UiTokens.body_font(600))
	label.add_theme_font_size_override("font_size", UiTokens.CAPTION)
	label.add_theme_color_override("font_color", UiTokens.MUTED)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	label.mouse_filter = Control.MOUSE_FILTER_IGNORE
	label.set_anchors_and_offsets_preset(Control.PRESET_RIGHT_WIDE)
	label.offset_left = -PROGRESS_WIDTH
	label.offset_right = -UiTokens.SPACE_LG
	return label
