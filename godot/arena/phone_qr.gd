class_name PhoneQr
extends RefCounted
## Local QR, version 4-L, byte mode, one block, mask 0. No pairing URL
## leaves the computer to be rendered by a QR service.
const SIZE := 33
const DATA := 80
const PARITY := 20
const FORMAT := 0x77c4
const SCALE := 10

var modules := PackedByteArray()
var reserved := PackedByteArray()


func render(url: String) -> ImageTexture:
	var payload := url.to_utf8_buffer()
	assert(payload.size() <= DATA - 2)
	modules.resize(SIZE * SIZE)
	reserved.resize(SIZE * SIZE)
	reserved.fill(0)
	for i in SIZE:
		_module(6, i, i % 2 == 0)
		_module(i, 6, i % 2 == 0)
	for corner: Vector2i in [Vector2i(3, 3), Vector2i(29, 3), Vector2i(3, 29)]:
		for y in range(-4, 5):
			for x in range(-4, 5):
				_module(corner.x + x, corner.y + y, maxi(absi(x), absi(y)) in [0, 1, 3])
	for y in range(-2, 3):
		for x in range(-2, 3):
			_module(26 + x, 26 + y, maxi(absi(x), absi(y)) != 1)
	for i in 15:
		var dark := (FORMAT & (1 << i)) != 0
		if i < 8:
			_module(8, i if i < 6 else i + 1, dark)
			_module(SIZE - 1 - i, 8, dark)
		else:
			_module(7 if i == 8 else 14 - i, 8, dark)
			_module(8, SIZE - 15 + i, dark)
	_module(8, SIZE - 8, true)
	_place(_codewords(payload))
	var side := (SIZE + 8) * SCALE
	var image := Image.create(side, side, false, Image.FORMAT_RGB8)
	image.fill(Color.WHITE)
	for y in SIZE:
		for x in SIZE:
			if modules[y * SIZE + x]:
				image.fill_rect(Rect2i((x + 4) * SCALE, (y + 4) * SCALE, SCALE, SCALE), Color.BLACK)
	return ImageTexture.create_from_image(image)


func _module(x: int, y: int, dark: bool) -> void:
	if x >= 0 and x < SIZE and y >= 0 and y < SIZE:
		reserved[y * SIZE + x] = 1
		modules[y * SIZE + x] = int(dark)


func _place(words: PackedByteArray) -> void:
	var bit := 0
	var right := SIZE - 1
	var upwards := true
	while right > 0:
		if right == 6:
			right -= 1
		for row in SIZE:
			var y := SIZE - 1 - row if upwards else row
			for x in [right, right - 1]:
				var index: int = y * SIZE + x
				if reserved[index]:
					continue
				var dark := bit < words.size() * 8 and (words[bit >> 3] & (128 >> (bit % 8))) != 0
				modules[index] = int(dark != ((x + y) % 2 == 0))
				bit += 1
		upwards = not upwards
		right -= 2


static func _codewords(payload: PackedByteArray) -> PackedByteArray:
	var data := PackedByteArray([0x40 | (payload.size() >> 4)])
	var carry := payload.size() & 15
	for byte in payload:
		data.append((carry << 4) | (byte >> 4))
		carry = byte & 15
	data.append(carry << 4)
	var pad := 0xec
	while data.size() < DATA:
		data.append(pad)
		pad ^= 0xec ^ 0x11
	# Reed-Solomon error correction over the QR field.
	var generator := PackedByteArray([1])
	var root := 1
	for degree in PARITY:
		generator.append(0)
		for j in range(degree + 1, 0, -1):
			generator[j] ^= _multiply(generator[j - 1], root)
		root = _multiply(root, 2)
	var work := data.duplicate()
	work.resize(DATA + PARITY)
	for i in DATA:
		var factor := work[i]
		for j in range(1, PARITY + 1):
			work[i + j] ^= _multiply(generator[j], factor)
	data.append_array(work.slice(DATA))
	return data


static func _multiply(a: int, b: int) -> int:
	var result := 0
	while b:
		if b & 1:
			result ^= a
		b >>= 1
		a <<= 1
		if a & 256:
			a ^= 0x11d
	return result
