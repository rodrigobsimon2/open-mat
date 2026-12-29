class_name PadDemo
extends Control
## The little pad beside a lesson that plays the gesture over and over (operator 28/12/2026: "coloque
## um mini controle do lado ensinando como é que faz, tipo o movimento"): what is held lights up
## first, then the stick moves or the button goes down, and the line under it says it in words.
## The drawings are gamepad-viewer's (MIT, NOTICE.md) without the makers' marks. With a keyboard the
## keys themselves go down. Nothing here reads the player's hands.
## Example: demo.show_inputs(PackedStringArray(["LS", "L2 + RS ↑"]))

const DIR: String = "res://assets/ui/pad_demo/"
## Drawing size, then [file, x, y, w, h of the piece in the file, x, y on the pad, mirrored].
## The triggers and bumpers are drawn over the base, REST until they are used: on the dark card the
## base's black ones could not be seen, and the Xbox one brings half of its right trigger.
const PADS: Dictionary = {
	"playstation":
	{
		"size": Vector2(806.0, 599.0),
		"stick": Vector2(94.0, 94.0),
		"stick_rest": 0.0,
		"stick_lit": 96.0,
		"sticks": "sticks",
		"LS": Vector2(228.0, 308.0),
		"RS": Vector2(484.0, 308.0),
		"button": 56.0,
		"✕": [0, Vector2(623.0, 273.0)],
		"○": [1, Vector2(681.0, 215.0)],
		"□": [2, Vector2(567.0, 215.0)],
		"△": [3, Vector2(623.0, 159.0)],
		"L2": ["triggers", Rect2(0.0, 0.0, 99.0, 90.0), Vector2(109.0, 0.0), false],
		"R2": ["triggers", Rect2(101.0, 0.0, 99.0, 90.0), Vector2(598.0, 0.0), false],
		"L1": ["bumper", Rect2(0.0, 0.0, 99.0, 23.0), Vector2(109.0, 94.0), false],
		"R1": ["bumper", Rect2(0.0, 0.0, 99.0, 23.0), Vector2(598.0, 94.0), true],
	},
	"xbox":
	{
		"size": Vector2(750.0, 630.0),
		"stick": Vector2(83.0, 83.0),
		"stick_rest": 85.0,
		"stick_lit": 0.0,
		"sticks": "stick",
		"LS": Vector2(144.0, 239.0),
		"RS": Vector2(432.0, 352.0),
		"button": 53.0,
		"✕": [0, Vector2(540.0, 303.0)],
		"○": [1, Vector2(590.0, 253.0)],
		"□": [2, Vector2(490.0, 253.0)],
		"△": [3, Vector2(540.0, 202.0)],
		"L2": ["trigger", Rect2(0.0, 0.0, 89.0, 122.0), Vector2(151.0, 0.0), false],
		"R2": ["trigger", Rect2(0.0, 0.0, 89.0, 122.0), Vector2(510.0, 0.0), true],
		"L1": ["bumper", Rect2(0.0, 0.0, 170.0, 61.0), Vector2(107.0, 129.0), false],
		"R1": ["bumper", Rect2(0.0, 0.0, 170.0, 61.0), Vector2(473.0, 129.0), true],
	},
}
const LIT: Color = UiTokens.BRAND_BLUE
const REST: Color = UiTokens.ACCENT_MUTED
## One turn of the film, in seconds: what is held, then the gesture, then a rest. Calibration.
const LOOP_SEC: float = 2.2
const HOLD: Vector2 = Vector2(0.25, 1.65)
const ACT: Vector2 = Vector2(0.65, 1.3)
const EASE_SEC: float = 0.12
## How far a stick goes, and where its arrow stands, in the drawing's pixels.
const TILT_PX: float = 30.0
const ARROW_PX: float = 88.0
const KEY_PX: float = 64.0
const KEY_ARROW_PX: float = 58.0
const SHOULDERS: PackedStringArray = ["L2", "R2", "L1", "R1"]
const FLICKS: Dictionary = {"↑": Vector2.UP, "↓": Vector2.DOWN}
const WORDS: Dictionary = {
	"flick_up": "Flick %s up",
	"flick_down": "Flick %s down",
	"press": "Press %s",
	"move": "Move %s",
	"hold": "Hold %s",
	"push": "Push %s",
}
const WITH: String = "Hold %s, then %s"
const TOGETHER: String = "%s and %s together"

static var _textures: Dictionary = {}

var inputs: PackedStringArray = []
var clock: float = 0.0


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	texture_filter = CanvasItem.TEXTURE_FILTER_LINEAR_WITH_MIPMAPS


func show_inputs(next: PackedStringArray) -> void:
	## Plays each one in turn, for ever; nothing to show hides the pad.
	if next == inputs:
		return
	inputs = next
	clock = 0.0
	queue_redraw()


func playing() -> String:
	return "" if inputs.is_empty() else inputs[int(clock / LOOP_SEC) % inputs.size()]


static func parse(input: String) -> Dictionary:
	## {"held", "act", "way"}: parse("L2 + RS ↑") -> {"held": ["L2"], "act": "RS", "way": Vector2.UP}.
	## Of two ways to do it ("L3 / ○") the last one is shown, the simpler button.
	var chosen: String = input.get_slice(" / ", input.get_slice_count(" / ") - 1)
	var parts: PackedStringArray = chosen.split(" + ")
	var last: PackedStringArray = parts[-1].split(" ")
	var way: Vector2 = FLICKS.get(last[1], Vector2.ZERO) if last.size() > 1 else Vector2.ZERO
	return {"held": parts.slice(0, parts.size() - 1), "act": last[0], "way": way}


static func says(input: String) -> String:
	## The gesture in words, glyphs in it. says("L1 + RS ↓") -> "Hold L1, then flick RS down"
	var gesture: Dictionary = parse(input)
	var act: String = gesture["act"]
	var word: String = "press"
	if act in ["LS", "RS"]:
		word = (
			"flick_up"
			if gesture["way"] == Vector2.UP
			else (
				"flick_down"
				if gesture["way"] == Vector2.DOWN
				else ("move" if act == "LS" else "push")
			)
		)
	elif act in ["L1", "L2", "R1", "R2"]:
		word = "hold"
	var text: String = LocalText.message(WORDS[word]) % act
	if (gesture["held"] as PackedStringArray).is_empty():
		return text
	var held: String = " + ".join(gesture["held"])
	var then: String = text.left(1).to_lower() + text.substr(1)
	if at_once(gesture):
		return LocalText.message(TOGETHER) % [LocalText.message(WORDS["press"]) % held, then]
	return LocalText.message(WITH) % [held, then]


static func at_once(gesture: Dictionary) -> bool:
	## R2 and RS turn a move around only when they come together: no holding first.
	return gesture["act"] == "RS" and gesture["held"] == PackedStringArray(["R2"])


func _process(delta: float) -> void:
	if inputs.is_empty() or not is_visible_in_tree():
		return
	clock += delta
	queue_redraw()


static func share(at: float, window: Vector2) -> float:
	## How far into a press: 0 before and after it, 1 while it lasts.
	return clampf(minf(at - window.x, window.y - at) / EASE_SEC, 0.0, 1.0)


func _draw() -> void:
	if inputs.is_empty():
		return
	var gesture: Dictionary = parse(playing())
	var at: float = fmod(clock, LOOP_SEC)
	if PadGlyphs.style in PADS:
		_draw_pad(PADS[PadGlyphs.style], gesture, at)
	else:
		_draw_keys(gesture, at)


func _draw_pad(pad: Dictionary, gesture: Dictionary, at: float) -> void:
	var drawing: Vector2 = pad["size"]
	var zoom: float = minf(size.x / drawing.x, size.y / drawing.y)
	draw_set_transform((size - drawing * zoom) * 0.5, 0.0, Vector2.ONE * zoom)
	draw_texture_rect(_texture("base"), Rect2(Vector2.ZERO, drawing), false)
	for token: String in ["✕", "○", "□", "△"]:
		_draw_button(pad, token, share(at, ACT) if gesture["act"] == token else 0.0)
	var pressed: Vector2 = ACT if at_once(gesture) else HOLD
	for token: String in SHOULDERS:
		var used: bool = token in gesture["held"] or token == gesture["act"]
		_draw_piece(pad[token], REST.lerp(LIT, share(at, pressed) if used else 0.0))
	for token: String in ["LS", "RS"]:
		_draw_stick(pad, token, gesture, at)


func _draw_piece(piece: Array, colour: Color) -> void:
	var box: Rect2 = piece[1]
	var place: Rect2 = Rect2(piece[2], Vector2(-box.size.x if piece[3] else box.size.x, box.size.y))
	draw_texture_rect_region(_texture(piece[0]), place, box, colour)


func _draw_button(pad: Dictionary, token: String, lit: float) -> void:
	var side: float = pad["button"]
	var button: Array = pad[token]
	var middle: Vector2 = (button[1] as Vector2) + Vector2.ONE * side * 0.5
	if lit > 0.0:
		draw_circle(middle, side * (0.5 + 0.28 * lit), Color(LIT, lit))
	var shown: float = side * (1.0 - 0.1 * lit)
	draw_texture_rect_region(
		_texture("buttons"),
		Rect2(middle - Vector2.ONE * shown * 0.5, Vector2.ONE * shown),
		Rect2(side * int(button[0]), 0.0, side, side)
	)


func _draw_stick(pad: Dictionary, token: String, gesture: Dictionary, at: float) -> void:
	var click: bool = gesture["act"] == token.left(1) + "3"
	var used: bool = click or gesture["act"] == token
	var lit: float = share(at, ACT) if used else 0.0
	var tilt: Vector2 = Vector2.ZERO
	if at_once(gesture) and used:
		tilt = Vector2.UP * lit  # any side does, and it does not go round
	elif used and not click:
		tilt = (
			(gesture["way"] as Vector2) * lit
			if gesture["way"] != Vector2.ZERO
			else Vector2.UP.rotated(TAU * at / LOOP_SEC)
		)
		lit = lit if gesture["way"] != Vector2.ZERO else 1.0
	var side: Vector2 = pad["stick"]
	var middle: Vector2 = (pad[token] as Vector2) + side * 0.5
	if click and lit > 0.0:
		draw_arc(middle, side.x * (0.5 + 0.22 * lit), 0.0, TAU, 48, Color(LIT, lit), 9.0, true)
	if used and gesture["way"] != Vector2.ZERO:
		_draw_arrow(middle, gesture["way"], 0.35 + 0.65 * lit)
	var shown: Vector2 = side * (1.0 - (0.14 * lit if click else 0.0))
	var place: Rect2 = Rect2(middle + tilt * TILT_PX - shown * 0.5, shown)
	draw_texture_rect_region(
		_texture(pad["sticks"]), place, Rect2(Vector2(pad["stick_rest"], 0.0), side)
	)
	if lit > 0.0:
		draw_texture_rect_region(
			_texture(pad["sticks"]),
			place,
			Rect2(Vector2(pad["stick_lit"], 0.0), side),
			Color(LIT, lit)
		)


func _draw_arrow(middle: Vector2, way: Vector2, alpha: float, away: float = ARROW_PX) -> void:
	var tip: Vector2 = middle + way * away * 1.52
	var foot: Vector2 = middle + way * away
	var across: Vector2 = way.orthogonal() * away * 0.45
	draw_colored_polygon(PackedVector2Array([tip, foot + across, foot - across]), Color(LIT, alpha))


func _draw_keys(gesture: Dictionary, at: float) -> void:
	## Keyboard: the keys of the gesture side by side, going down when their turn comes.
	draw_set_transform(Vector2.ZERO)
	var tokens: PackedStringArray = (gesture["held"] as PackedStringArray).duplicate()
	tokens.append(gesture["act"])
	var widths: Array = Array(tokens).map(func(token: String) -> float: return _key_width(token))
	var left: float = (
		(
			size.x
			- widths.reduce(func(sum: float, each: float) -> float: return sum + each + 24.0, -24.0)
		)
		* 0.5
	)
	for index: int in tokens.size():
		var held: bool = index < tokens.size() - 1
		var lit: float = share(at, HOLD if held and not at_once(gesture) else ACT)
		var way: Vector2 = Vector2.ZERO if held else (gesture["way"] as Vector2)
		var shift: Vector2 = way * 14.0 * lit if way != Vector2.ZERO else Vector2(0.0, 6.0 * lit)
		var place: Rect2 = Rect2(
			Vector2(left, (size.y - KEY_PX) * 0.5) + shift, Vector2(widths[index], KEY_PX)
		)
		if lit > 0.0:
			draw_rect(place.grow(8.0), Color(LIT, lit))
		draw_texture_rect(PadGlyphs.texture(tokens[index]), place, false)
		if way != Vector2.ZERO:
			_draw_arrow(place.get_center() - shift, way, 0.35 + 0.65 * lit, KEY_ARROW_PX)
		left += widths[index] + 24.0


static func _key_width(token: String) -> float:
	var key: Texture2D = PadGlyphs.texture(token)
	return KEY_PX * key.get_width() / key.get_height() if key != null else KEY_PX


static func _texture(name: String) -> Texture2D:
	var path: String = "%s%s/%s.svg" % [DIR, PadGlyphs.style, name]
	if not _textures.has(path):
		_textures[path] = load(path)
	return _textures[path]
