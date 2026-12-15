class_name UpdateToast
extends PanelContainer
## The notice at the foot of the main menu that a newer version exists (operator
## 15/12/2026: "deixe um inform embaixo dizendo que tem uma versão nova", "tipo um toast"):
## how much has come and, once it is here, the button that updates. It stays until then.
## Example: toast.tell("fetching", "0.2.1", 0.43)

const SIZE: Vector2 = Vector2(620.0, 100.0)
const BAR_HEIGHT: float = 4.0
## The rise and the fade of the entrance (DESIGN.md, Movimento).
const RISE: float = 16.0
const ENTER_SEC: float = 0.22
const UPDATE: Array = [["□", "Restart and update"]]

var heading: Label
var number: Label
var detail: Label
var prompt: RichTextLabel
var share: float = 0.0
var _rest: float = 0.0
var _shown_sec: float = 0.0


func _init() -> void:
	name = "UpdateToast"
	visible = false
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	custom_minimum_size = SIZE
	add_theme_stylebox_override("panel", UiTokens.box(UiTokens.PAPER_2, UiTokens.RULE, 1, 16.0))
	var rows: VBoxContainer = VBoxContainer.new()
	rows.add_theme_constant_override("separation", 4)
	add_child(rows)
	var top: HBoxContainer = HBoxContainer.new()
	rows.add_child(top)
	heading = UiTokens.head("New version available", UiTokens.LEAD)
	heading.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	top.add_child(heading)
	number = UiTokens.text("", UiTokens.BODY, UiTokens.INK_2)
	number.add_theme_font_override("font", UiTokens.figure_font(600))
	top.add_child(number)
	detail = UiTokens.text("", UiTokens.BODY, UiTokens.INK_2)
	rows.add_child(detail)
	prompt = UiKit.prompt_bar(UPDATE)
	# Only one of the two lines shows; with both, the panel would grow over the prompts below.
	prompt.visible = false
	rows.add_child(prompt)


func place(at: Vector2) -> void:
	## Where it rests: its top left corner.
	position = at
	size = SIZE
	_rest = at.y


func tell(stage: String, version: String, done: float) -> void:
	## The stages of UpdateJob; those with nothing for the player hide it.
	var line: String = message(stage, done)
	var ready: bool = stage == "ready"
	if not visible and (ready or not line.is_empty()):
		_shown_sec = 0.0
		_enter(0.0)
	visible = ready or not line.is_empty()
	number.text = version
	detail.text = line
	prompt.visible = false
	detail.visible = not ready
	prompt.visible = ready
	size = SIZE
	if not is_equal_approx(share, done if stage == "fetching" else 0.0):
		share = done if stage == "fetching" else 0.0
		queue_redraw()


static func message(stage: String, done: float) -> String:
	## Example: UpdateToast.message("fetching", 0.43) -> "DOWNLOADING: 43%"
	match stage:
		"fetching":
			return LocalText.label("Downloading: %d%%") % int(done * 100.0)
		"engine":
			return LocalText.label("Get it on the download page")
	return ""


func _process(delta: float) -> void:
	if visible and _shown_sec < ENTER_SEC:
		_shown_sec += delta
		_enter(_shown_sec / ENTER_SEC)


func _enter(progress: float) -> void:
	UiKit.fade_in(self, progress)
	position.y = _rest + RISE * (1.0 - modulate.a)


func _draw() -> void:
	draw_rect(Rect2(0.0, size.y - BAR_HEIGHT, size.x * share, BAR_HEIGHT), UiTokens.INK)
