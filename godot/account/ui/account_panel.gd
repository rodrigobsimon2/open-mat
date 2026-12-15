class_name AccountPanel
extends Control
## A desk panel of the account screens (DESIGN.md "Mesa de arbitragem"): a
## title, what to do, a QR or a picture, one line of state and a few actions.
## OPTIONS -> Account is this class; FaceScanPanel builds on it.

signal closed

const WIDTH: float = 760.0
const PICTURE: float = 420.0
const POLL_SEC: float = 2.0
const POLL_MAX_SEC: float = 10.0

var client: AccountClient
var title_label: Label
var instruction: Label
var picture: TextureRect
var code_label: Label
var status_label: Label
var actions: VBoxContainer
## Between the status and the actions, for what a state wants to show there.
var detail: VBoxContainer
var _session: Dictionary = {}
## The last row of every state; ○ does the same.
var back_label: String = "Back"
var _remake: Callable = Callable()
var _wait: float = 0.0
var _interval: float = POLL_SEC
var _busy: bool = false


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	var ground: ColorRect = ColorRect.new()
	ground.color = UiTokens.PAPER
	ground.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(ground)
	var column: VBoxContainer = VBoxContainer.new()
	column.add_theme_constant_override("separation", 16)
	column.position = Vector2(UiTokens.SAFE_X + 24.0, 180.0)
	column.size = Vector2(WIDTH, 0.0)
	add_child(column)
	title_label = UiKit.screen_title("Account")
	column.add_child(title_label)
	instruction = _prose(column, UiTokens.INK)
	code_label = _prose(column, UiTokens.INK)
	status_label = _prose(column, UiTokens.MUTED)
	detail = VBoxContainer.new()
	column.add_child(detail)
	actions = VBoxContainer.new()
	actions.add_theme_constant_override("separation", 0)
	column.add_child(actions)
	picture = TextureRect.new()
	picture.position = Vector2(1920.0 - UiTokens.SAFE_X - PICTURE - 120.0, 260.0)
	picture.size = Vector2(PICTURE, PICTURE)
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	add_child(picture)
	var prompts: RichTextLabel = UiKit.prompt_bar([["✕", "Select"], ["○", "Back"]])
	prompts.fit_content = false
	prompts.position = Vector2(UiTokens.SAFE_X + 24.0, 1080.0 - UiTokens.SAFE_Y - 48.0)
	prompts.size = Vector2(1100.0, 48.0)
	add_child(prompts)
	if client == null:
		client = AccountClient.create()
	add_child(client)
	open()


func _prose(column: VBoxContainer, color: Color) -> Label:
	var label: Label = Label.new()
	label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	label.custom_minimum_size = Vector2(WIDTH, 0.0)
	label.add_theme_color_override("font_color", color)
	label.add_theme_font_size_override("font_size", UiTokens.BODY)
	column.add_child(label)
	return label


func open() -> void:
	## The first state; FaceScanPanel replaces it.
	if client.state.linked():
		show_state("Account", LocalText.message("Linked as %s.") % client.state.username,
			[["Sign out", sign_out], ["Delete account", explain_deletion]])
	else:
		show_state("Account", LocalText.message("Link your phone to use Face Scan."), [["Link phone", link_phone]])


func show_state(title: String, text: String, choices: Array) -> void:
	## choices: [[label, Callable]]; Back always closes.
	title_label.text = LocalText.label(title)
	instruction.text = text
	code_label.text = ""
	status_label.text = ""
	picture.texture = null
	for old: Node in actions.get_children():
		actions.remove_child(old)
		old.queue_free()
	for choice: Array in choices + [[back_label, close]]:
		var row: Button = UiKit.menu_row(choice[0], WIDTH)
		row.pressed.connect(choice[1])
		actions.add_child(row)
	(actions.get_child(0) as Button).grab_focus()


func show_qr(title: String, text: String, data: Dictionary, remake: Callable) -> void:
	_remake = remake
	show_state(title, text, [["New QR code", renew_qr]])
	var png: PackedByteArray = Marshalls.base64_to_raw(str(data.get("qr_png", "")))
	var image: Image = Image.new()
	if not png.is_empty() and image.load_png_from_buffer(png) == OK:
		picture.texture = ImageTexture.create_from_image(image)
	var lines: PackedStringArray = [LocalText.message("Screen %s") % data.get("screen_id", "")]
	if data.has("code"):
		lines.append(LocalText.message("Code %s") % data["code"])
	code_label.text = "\n".join(lines)
	status_label.text = LocalText.message("Waiting for the phone.")
	_session = data
	_interval = POLL_SEC
	_wait = POLL_SEC


func link_phone() -> void:
	var answer: Dictionary = await client.start_link()
	if answer["ok"]:
		show_qr("Link phone", LocalText.message("Point the phone camera at the QR code and confirm your e-mail."), answer["data"], link_phone)
	else:
		status_label.text = answer["message"]


func renew_qr() -> void:
	cancel_session()
	_remake.call()


func sign_out() -> void:
	await client.unlink()
	open()


func explain_deletion() -> void:
	show_state("Delete account", LocalText.message("Open %s on your phone, confirm your e-mail and choose Delete account.") % (client.server + "/conta"), [])


func cancel_session() -> void:
	if not _session.is_empty():
		client.cancel(_session["session_id"], _session["secret"])
		_session = {}


func _process(delta: float) -> void:
	if _session.is_empty() or _busy:
		return
	_wait -= delta
	if _wait > 0.0:
		return
	_busy = true
	await tick()
	_busy = false
	_interval = minf(_interval * 1.25, slowest_poll())
	_wait = _interval


func slowest_poll() -> float:
	return POLL_MAX_SEC


func tick() -> void:
	## One poll of the QR on screen.
	var session: Dictionary = _session
	var answer: Dictionary = await client.poll(session["session_id"], session["secret"])
	if session != _session:
		return
	if not answer["ok"]:
		status_label.text = answer["message"]
		return
	match str(answer["data"].get("state", "")):
		"linked":
			_session = {}
			client.adopt(answer["data"], session["secret"])
			open()
		"captured":
			_session = {}
			on_captured(str(answer["data"].get("capture_id", "")))
		"expired", "cancelled":
			_session = {}
			status_label.text = LocalText.message("The QR code expired. Make a new one.")


func on_captured(_capture_id: String) -> void:
	pass


func close() -> void:
	cancel_session()
	closed.emit()


func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed(&"ui_cancel"):
		get_viewport().set_input_as_handled()
		close()
