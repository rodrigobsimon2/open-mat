class_name UpdatePack
extends RefCounted
## The files inside a Godot pack (.pck), to fetch only those a new build changed and put
## the rest together from the pack already on this computer.
## Example: UpdatePack.plan(mine, theirs, size)["fetch"] -> [[offset, length], ...]

## Pack format of Godot 4.7: header, files, and a directory at the end.
const MAGIC: int = 0x43504447
const FORMAT: int = 4
const HEADER: int = 112
const RELATIVE: int = 2
## Fetches closer than this are one request.
const GAP: int = 256 * 1024
const PIECE: int = 8 * 1024 * 1024
const BLOCK: int = 4 * 1024 * 1024
## Read by the engine before UpdateBoot runs (UpdateBoot reloads the translations itself).
const EARLY: PackedStringArray = [".godot/extension_list.cfg", "default_bus_layout.tres", "updates/update_boot.gdc", "updates/update_boot.gd"]
const EARLY_ENDINGS: PackedStringArray = ["gdextension", "dll", "so", "dylib"]
const SETTINGS: String = "project.binary"


static func directory_at(header: PackedByteArray) -> int:
	## Where the directory starts, -1 for a pack of another format.
	if header.size() < HEADER or header.decode_u32(0) != MAGIC or header.decode_u32(4) != FORMAT:
		return -1
	return header.decode_u64(32)


static func directory(header: PackedByteArray, listing: PackedByteArray) -> Dictionary:
	## path -> [offset in the pack, size, MD5 in hex]
	var base: int = header.decode_u64(24) if header.decode_u32(20) & RELATIVE else 0
	var out: Dictionary = {}
	var at: int = 4
	for _file: int in listing.decode_u32(0):
		var length: int = listing.decode_u32(at)
		var path: String = listing.slice(at + 4, at + 4 + length).get_string_from_utf8()
		at += 4 + length
		out[path] = [base + listing.decode_u64(at), listing.decode_u64(at + 8), listing.slice(at + 16, at + 32).hex_encode()]
		at += 36
	return out


static func read_directory(path: String) -> Dictionary:
	## The directory of a pack on this computer, {} when it cannot be read.
	var file: FileAccess = FileAccess.open(path, FileAccess.READ)
	if file == null:
		return {}
	var header: PackedByteArray = file.get_buffer(HEADER)
	var at: int = directory_at(header)
	if at < 0 or at >= file.get_length():
		return {}
	file.seek(at)
	return directory(header, file.get_buffer(file.get_length() - at))


static func plan(mine: Dictionary, theirs: Dictionary, end: int) -> Dictionary:
	## {"copy": [[from, to, size], ...], "fetch": [[offset, length], ...]}: every file of the
	## new pack that this computer has goes to `copy`. `end` is where the directory starts.
	var known: Dictionary = {}
	for path: String in mine:
		known["%s/%d" % [mine[path][2], mine[path][1]]] = mine[path][0]
	var copy: Array = []
	var wanted: Array = []
	for path: String in theirs:
		var file: Array = theirs[path]
		if int(file[1]) == 0:
			continue
		var key: String = "%s/%d" % [file[2], file[1]]
		if known.has(key):
			copy.append([known[key], file[0], file[1]])
		else:
			wanted.append([file[0], file[1]])
	return {"copy": copy, "fetch": _joined(wanted, end)}


static func _joined(wanted: Array, end: int) -> Array:
	wanted.sort_custom(func(a: Array, b: Array) -> bool: return a[0] < b[0])
	var out: Array = []
	for span: Array in wanted:
		var last: Array = out.back() if not out.is_empty() else [-GAP - 1, 0]
		if int(span[0]) - int(last[0]) - int(last[1]) <= GAP and int(span[0]) + int(span[1]) - int(last[0]) <= PIECE:
			last[1] = int(span[0]) + int(span[1]) - int(last[0])
		else:
			for from: int in range(0, int(span[1]), PIECE):
				out.append([int(span[0]) + from, mini(PIECE, mini(int(span[1]), end - int(span[0])) - from)])
	return out


static func copy_files(from_path: String, into: FileAccess, copies: Array) -> bool:
	var from: FileAccess = FileAccess.open(from_path, FileAccess.READ)
	if from == null:
		return copies.is_empty()
	for step: Array in copies:
		from.seek(step[0])
		into.seek(step[1])
		var left: int = step[2]
		while left > 0:
			var block: PackedByteArray = from.get_buffer(mini(left, BLOCK))
			if block.is_empty():
				return false
			into.store_buffer(block)
			left -= block.size()
	return into.get_error() == OK


static func sha256(path: String) -> String:
	var file: FileAccess = FileAccess.open(path, FileAccess.READ)
	var hash: HashingContext = HashingContext.new()
	hash.start(HashingContext.HASH_SHA256)
	while file != null and file.get_position() < file.get_length():
		hash.update(file.get_buffer(BLOCK))
	return hash.finish().hex_encode()


static func settings(binary: PackedByteArray) -> Dictionary:
	## project.binary without the two values that change in every build.
	var out: Dictionary = {}
	var at: int = 8
	for _value: int in binary.decode_u32(4) if binary.size() >= 8 else 0:
		var length: int = binary.decode_u32(at)
		var key: String = binary.slice(at + 4, at + 4 + length).get_string_from_utf8()
		at += 4 + length
		var size: int = binary.decode_u32(at)
		out[key] = binary.slice(at + 4, at + 4 + size)
		at += 4 + size
	out.erase("open_mat/build")
	out.erase("application/config/version")
	return out


static func needs_relaunch(mine: Dictionary, theirs: Dictionary, my_pack: String, their_pack: String) -> bool:
	## True when the new build changes something the engine read before UpdateBoot could
	## load it: autoloads, input, rendering, extensions.
	for path: String in theirs:
		if (path in EARLY or path.get_extension() in EARLY_ENDINGS) and (not mine.has(path) or mine[path][2] != theirs[path][2]):
			return true
	return settings(_bytes(mine, my_pack)) != settings(_bytes(theirs, their_pack))


static func _bytes(listing: Dictionary, pack: String) -> PackedByteArray:
	var file: FileAccess = FileAccess.open(pack, FileAccess.READ)
	if file == null or not listing.has(SETTINGS):
		return []
	file.seek(listing[SETTINGS][0])
	return file.get_buffer(listing[SETTINGS][1])
