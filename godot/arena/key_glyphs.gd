class_name KeyGlyphs
extends RefCounted
## The keyboard and mouse glyphs of the prompts (operator 19/12/2026: "adicione os
## glyphs"). They are drawn here, when the game runs, because the keys can be changed in
## OPTIONS → KEYS: a keycap with the key's letter in the stroked alphabet of
## tools/build_pad_glyphs.py (no font), or a mouse with the button lit. Each texture
## takes the path a file of that set would have ("res://assets/ui/pad_keyboard/cross.svg"),
## so PadGlyphs only changes folder, as it does for the Xbox set.
## Example: KeyGlyphs.build(); PadGlyphs.restyle(PadGlyphs.KEYBOARD, get_tree().root)

const HEIGHT: float = 64.0
## Pixels drawn per unit: prompts show a glyph at 20 to 60 px.
const SHARPNESS: float = 2.0
const BODY: String = "#1c2029"
const RIM: String = "#5a6274"
const INK: String = "#f5f7fa"
const LETTER_W: float = 10.0
const LETTER_H: float = 16.0
const LETTER_GAP: float = 3.4
## Stroked letters in a 10 x 16 box (y down); A B L R S T X Y 1 2 3 are the pad set's.
const LETTERS: Dictionary = {
	"A": "M0.6 16 L5 0 L9.4 16 M2.3 10.6 H7.7",
	"B": "M1 0 V16 H6 C10.8 16 10.8 8 6 8 H1 M6 8 C10 8 10 0 6 0 H1",
	"C": "M9.4 3.4 C7.6 -1 0.8 -0.8 0.8 8 C0.8 16.8 7.6 17 9.4 12.6",
	"D": "M1 0 V16 H4.4 C11 16 11 0 4.4 0 H1",
	"E": "M9 0 H1 V16 H9 M1 8 H7.4",
	"F": "M9 0 H1 V16 M1 8 H7.4",
	"G": "M9.4 3.4 C7.6 -1 0.8 -0.8 0.8 8 C0.8 16.8 8.2 17 9.4 12.4 V8.8 H5.6",
	"H": "M1 0 V16 M9 0 V16 M1 8 H9",
	"I": "M5 0 V16 M2 0 H8 M2 16 H8",
	"J": "M8.6 0 V11.4 C8.6 17.6 1.2 17.6 0.8 12",
	"K": "M1 0 V16 M9.2 0 L1 9.4 M4.2 6 L9.4 16",
	"L": "M1 0 V16 H9.5",
	"M": "M0.8 16 V0 L5 9 L9.2 0 V16",
	"N": "M1 16 V0 L9 16 V0",
	"O": "M5 0 C-0.6 0 -0.6 16 5 16 C10.6 16 10.6 0 5 0 Z",
	"P": "M1 16 V0 H6 C10.5 0 10.5 8.6 6 8.6 H1",
	"Q": "M5 0 C-0.6 0 -0.6 16 5 16 C10.6 16 10.6 0 5 0 Z M6 11.4 L9.6 16.4",
	"R": "M1 16 V0 H6 C10.5 0 10.5 8 6 8 H1 M5.5 8 L9.8 16",
	"S": "M9.2 2.6 C7.6 -0.3 1 -0.4 1 4 C1 8.2 9.4 7.6 9.4 12 C9.4 16.6 2.2 16.6 0.6 13.4",
	"T": "M0.5 0 H9.5 M5 0 V16",
	"U": "M1 0 V11 C1 17.6 9 17.6 9 11 V0",
	"V": "M0.6 0 L5 16 L9.4 0",
	"W": "M0.3 0 L2.6 16 L5 5 L7.4 16 L9.7 0",
	"X": "M0.8 0 L9.2 16 M9.2 0 L0.8 16",
	"Y": "M0.6 0 L5 8 L9.4 0 M5 8 V16",
	"Z": "M0.8 0 H9.2 L0.8 16 H9.2",
	"0": "M5 0 C0.4 0 0.4 16 5 16 C9.6 16 9.6 0 5 0 Z",
	"1": "M1.6 3.6 L5.6 0 V16",
	"2": "M0.9 4 C1.1 -1.2 9.6 -1.2 9.4 4.4 C9.1 8.2 0.6 11.8 0.6 16 H9.6",
	"3": "M0.9 1.8 C3.8 -1 9.5 -0.2 9.1 4 C8.8 7 5.4 7.7 3.6 7.8 C7.2 8 9.9 9.6 9.6 12.4 C9.2 16.9 2.6 16.9 0.5 14",
	"4": "M7 16 V0 L0.6 11 H9.6",
	"5": "M8.8 0 H2 L1.2 7 C4 5 9.4 6 9.4 10.8 C9.4 17 2.4 17 0.6 13.6",
	"6": "M8.6 1.4 C4 -1.4 0.8 3 0.8 10 C0.8 17.6 9.4 17.6 9.4 11 C9.4 5.4 2.4 5.6 0.9 9.6",
	"7": "M0.6 0 H9.4 L4 16",
	"8": "M5 7.6 C0.4 7.6 0.4 0 5 0 C9.6 0 9.6 7.6 5 7.6 C-0.4 7.6 -0.4 16 5 16 C10.4 16 10.4 7.6 5 7.6 Z",
	"9": "M9.1 6.4 C7.6 10.4 0.6 10.6 0.6 5 C0.6 -1.6 9.2 -1.6 9.2 6 C9.2 13 6 17.4 1.4 14.6",
	"↑": "M5 16 V1 M0.8 6 L5 1 L9.2 6",
	"↓": "M5 0 V15 M0.8 10 L5 15 L9.2 10",
	"←": "M10 8 H0.6 M5 3.4 L0.6 8 L5 12.6",
	"→": "M0 8 H9.4 M5 3.4 L9.4 8 L5 12.6",
}
## What a keycap reads for the keys that are not one letter.
const KEY_NAMES: Dictionary = {
	KEY_SPACE: "SPACE", KEY_ENTER: "ENTER", KEY_KP_ENTER: "ENTER", KEY_ESCAPE: "ESC",
	KEY_BACKSPACE: "BKSP", KEY_TAB: "TAB", KEY_SHIFT: "SHIFT", KEY_CTRL: "CTRL", KEY_ALT: "ALT",
	KEY_DELETE: "DEL", KEY_CAPSLOCK: "CAPS", KEY_UP: "↑", KEY_DOWN: "↓", KEY_LEFT: "←", KEY_RIGHT: "→",
}
const MOUSE_NAMES: Dictionary = {
	MOUSE_BUTTON_LEFT: "Left click", MOUSE_BUTTON_RIGHT: "Right click", MOUSE_BUTTON_MIDDLE: "Middle click",
	MOUSE_BUTTON_WHEEL_UP: "Wheel up", MOUSE_BUTTON_WHEEL_DOWN: "Wheel down",
	MOUSE_BUTTON_WHEEL_LEFT: "Wheel left", MOUSE_BUTTON_WHEEL_RIGHT: "Wheel right",
	MOUSE_BUTTON_XBUTTON1: "Side button 1", MOUSE_BUTTON_XBUTTON2: "Side button 2",
}
## Glyph files of a set (PadGlyphs.TOKENS), and the inputs of the ones that are several keys.
const NAMES: PackedStringArray = [
	"cross", "circle", "square", "triangle", "l1", "r1", "l2", "r2", "ls", "rs", "l3", "r3", "options",
	"dpad", "dpad_ud", "dpad_lr", "dpad_up", "dpad_down", "dpad_left", "dpad_right",
]
const GROUPS: Dictionary = {
	"ls": ["ls_up", "ls_left", "ls_down", "ls_right"],
	"rs": ["rs_up", "rs_left", "rs_down", "rs_right"],
	"dpad": ["dpad_up", "dpad_left", "dpad_down", "dpad_right"],
	"dpad_ud": ["dpad_up", "dpad_down"],
	"dpad_lr": ["dpad_left", "dpad_right"],
}

static var _textures: Dictionary = {}


static func built() -> bool:
	return not _textures.is_empty()


static func build() -> void:
	## Draws both sets again from KeyboardPad's table (also after a key changes: the
	## textures on screen are the same objects, redrawn).
	for style: String in [PadGlyphs.KEYBOARD, PadGlyphs.KEYBOARD_MOUSE]:
		for name: String in NAMES:
			_draw(str(PadGlyphs.DIRS[style]) + name + ".svg", svg_for(name, style == PadGlyphs.KEYBOARD_MOUSE))


static func _draw(path: String, drawing: String) -> void:
	var image: Image = Image.new()
	var error: Error = image.load_svg_from_string(drawing, SHARPNESS)
	if error != OK:
		push_error("Could not draw the glyph %s: %s" % [path, error_string(error)])
		return
	if _textures.has(path):
		(_textures[path] as ImageTexture).set_image(image)
		return
	var texture: ImageTexture = ImageTexture.create_from_image(image)
	texture.take_over_path(path)
	_textures[path] = texture


static func key_name(code: int) -> String:
	## What the keycap of a key reads. Example: key_name(KEY_SPACE) -> "SPACE"
	if KEY_NAMES.has(code):
		return KEY_NAMES[code]
	var out: String = ""
	for letter: String in OS.get_keycode_string(code).to_upper():
		if LETTERS.has(letter):
			out += letter
	return "KEY" if out.is_empty() else out.left(5)


static func mouse_name(button: int) -> String:
	return str(MOUSE_NAMES.get(button, "Mouse button %d" % button))


static func svg_for(name: String, with_mouse: bool) -> String:
	## The drawing of one glyph. Example: svg_for("ls", false) -> the W A S D keycaps
	if name == "rs" and with_mouse:
		return _svg(64.0, _mouse(32.0, 0.62, -1) + _move_marks())
	if GROUPS.has(name):
		var caps: PackedStringArray = PackedStringArray()
		for id: String in GROUPS[name]:
			caps.append(key_name(KeyboardPad.keys[id]))
		return _keycaps(caps)
	if with_mouse and KeyboardPad.mouse.has(name):
		return _mouse_button(KeyboardPad.mouse[name])
	return _keycaps(PackedStringArray([key_name(KeyboardPad.keys[name])]))


static func _svg(width: float, body: String) -> String:
	return '<svg xmlns="http://www.w3.org/2000/svg" width="%s" height="64" viewBox="0 0 %s 64">%s</svg>' % [width, width, body]


static func _stroke(color: String, width: float) -> String:
	return 'fill="none" stroke="%s" stroke-width="%.2f" stroke-linecap="round" stroke-linejoin="round"' % [color, width]


static func _label(text: String, center_x: float, center_y: float, height: float, width: float, color: String = INK) -> String:
	var scale: float = height / LETTER_H
	var total: float = text.length() * LETTER_W + (text.length() - 1) * LETTER_GAP
	var left: float = center_x - total * scale / 2.0
	var out: String = ""
	for index: int in range(text.length()):
		var x: float = left + index * (LETTER_W + LETTER_GAP) * scale
		out += '<path transform="translate(%.2f %.2f) scale(%.4f)" d="%s" %s/>' % [
			x, center_y - height / 2.0, scale, LETTERS.get(text[index], ""), _stroke(color, width / scale),
		]
	return out


static func _label_width(text: String, height: float) -> float:
	return (text.length() * LETTER_W + (text.length() - 1) * LETTER_GAP) * height / LETTER_H


static func _keycaps(caps: PackedStringArray) -> String:
	## One keycap per text, side by side: the key's side walls and its lighter top.
	var body: String = ""
	var x: float = 0.0
	for text: String in caps:
		var tall: float = 24.0 if text.length() == 1 else 17.0
		var width: float = maxf(58.0, _label_width(text, tall) + 30.0)
		body += '<rect x="%.1f" y="5" width="%.1f" height="55" rx="11" fill="%s" stroke="%s" stroke-width="2.5"/>' % [x + 3.0, width - 6.0, BODY, RIM]
		body += '<rect x="%.1f" y="9" width="%.1f" height="42" rx="7" fill="none" stroke="%s" stroke-width="1.5" opacity="0.7"/>' % [x + 8.0, width - 16.0, RIM]
		body += _label(text, x + width / 2.0, 30.0, tall, 4.6 if text.length() == 1 else 3.4)
		x += width
	return _svg(x, body)


static func _mouse(center_x: float, scale: float, lit: int) -> String:
	## A mouse seen from above, `lit` button in white (-1 none; the wheel for the wheel).
	var shell: String = '<rect x="-17" y="-28" width="34" height="56" rx="17" fill="%s" stroke="%s" stroke-width="%.2f"/>' % [BODY, RIM, 2.5 / scale]
	var halves: Dictionary = {
		MOUSE_BUTTON_LEFT: "M-1.5 -27 C-10 -26 -16 -20 -16 -11 V-4 H-1.5 Z",
		MOUSE_BUTTON_RIGHT: "M1.5 -27 C10 -26 16 -20 16 -11 V-4 H1.5 Z",
	}
	if halves.has(lit):
		shell += '<path d="%s" fill="%s"/>' % [halves[lit], INK]
	shell += '<path d="M-16 -3 H16 M0 -27 V-3" %s/>' % _stroke(RIM, 1.8 / scale)
	var wheel_lit: bool = lit in KeyboardPad.WHEEL or lit == MOUSE_BUTTON_MIDDLE
	shell += '<rect x="-3.4" y="-21" width="6.8" height="13" rx="3.4" fill="%s" stroke="%s" stroke-width="1.2"/>' % [INK if wheel_lit else RIM, BODY]
	return '<g transform="translate(%.1f 32) scale(%.3f)">%s</g>' % [center_x, scale, shell]


static func _mouse_button(button: int) -> String:
	var arrows: Dictionary = {
		MOUSE_BUTTON_WHEEL_UP: "↑", MOUSE_BUTTON_WHEEL_DOWN: "↓",
		MOUSE_BUTTON_WHEEL_LEFT: "←", MOUSE_BUTTON_WHEEL_RIGHT: "→",
		MOUSE_BUTTON_XBUTTON1: "4", MOUSE_BUTTON_XBUTTON2: "5",
	}
	if not arrows.has(button):
		return _svg(44.0, _mouse(22.0, 1.0, button))
	return _svg(66.0, _mouse(22.0, 1.0, button) + _label(arrows[button], 54.0, 32.0, 24.0, 4.4))


static func _move_marks() -> String:
	## Four chevrons around the small mouse: "move it".
	return '<path d="M26 8 L32 2.5 L38 8 M26 56 L32 61.5 L38 56 M8 26 L2.5 32 L8 38 M56 26 L61.5 32 L56 38" %s/>' % _stroke(INK, 3.6)
