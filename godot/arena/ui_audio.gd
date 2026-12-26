class_name UiAudio
extends "res://addons/maaacks_ui_sound_controller/base/scripts/ui_sound_controller.gd"
## One cue per interaction. A rejected purchase overrides the button click,
## and a tab change overrides focus entering the new page.
enum Cue { FOCUS, CONFIRM, SWITCH, BACK, LOCKED }

static var _controller: UiAudio
var _voices: Array[AudioStreamPlayer] = []
var _pending: int = -1
var _last_sound_ms: int = -100


func _ready() -> void:
	process_mode = Node.PROCESS_MODE_ALWAYS
	audio_bus = &"UI"
	button_focused = load("res://assets/audio/ui/focus.wav")
	button_pressed = load("res://assets/audio/ui/confirm.wav")
	tab_changed = load("res://assets/audio/ui/switch.wav")
	super()
	_voices = [
		button_focused_player, button_pressed_player, tab_changed_player,
		_build_stream_player(load("res://assets/audio/ui/back.wav"), "Back"),
		_build_stream_player(load("res://assets/audio/ui/locked.wav"), "Locked"),
	]
	var levels: Array[float] = [-10.0, -6.0, -8.0, -6.0, -6.0]
	for index: int in _voices.size():
		_voices[index].volume_db = levels[index]
	_controller = self


func _exit_tree() -> void:
	_controller = null
	super()


func connect_ui_sounds(node: Node) -> void:
	if node is BaseButton:
		_connect_stream_player(node, button_focused_player, &"focus_entered", _play_stream)
		_connect_stream_player(node, button_focused_player, &"mouse_entered", _play_stream)
		if not node.pressed.is_connected(_pressed.bind(node)):
			node.pressed.connect(_pressed.bind(node))
	elif node is Slider:
		_connect_stream_player(node, button_focused_player, &"focus_entered", _play_stream)
		if not node.value_changed.is_connected(_slider_changed):
			node.value_changed.connect(_slider_changed)
	elif node is TabContainer:
		_connect_stream_player(node, tab_changed_player, &"tab_changed", _tab_event_play_stream)
	else:
		super(node)


func _slider_changed(_value: float) -> void:
	cue(Cue.FOCUS)


func _pressed(button: BaseButton) -> void:
	if button is Button and button.text in [LocalText.label("Back"), LocalText.label("Cancel")]:
		cue(Cue.BACK)
	else:
		cue(Cue.CONFIRM)


func _input(event: InputEvent) -> void:
	if event.is_action_pressed(&"ui_cancel") and get_viewport().gui_get_focus_owner() != null:
		cue(Cue.BACK)


func _play_stream(player: AudioStreamPlayer) -> void:
	cue(Cue.SWITCH if player == tab_changed_player else Cue.FOCUS)


static func cue(sound: Cue) -> void:
	if _controller == null:
		return
	if _controller._pending < 0:
		_controller._flush.call_deferred()
	_controller._pending = maxi(_controller._pending, sound)


func _flush() -> void:
	var sound: int = _pending
	_pending = -1
	var now: int = Time.get_ticks_msec()
	if sound == Cue.FOCUS and now - _last_sound_ms < 65:
		return
	_last_sound_ms = now
	_voices[sound].play()
