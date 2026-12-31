extends SceneTree
## The faces rebuilt from the athletes' neutral photos (MICA, FLAME and FreeUV on a GPU, moulded
## onto the game's head outside this repository) as the files RivalBody wears:
## assets/career/faces/<id>.bin (FaceResidual: head, eyeballs and lashes), <id>.webp (skin)
## and <id>_eye.webp (iris and white).
## Each source folder is named <id>_<name> and holds mould.bin (OMF1, the head), eyes.f32 (an
## offset per eyeball vertex), skin_suave.png and eye.png. "Suave" is the operator's choice of
## 30/12/2026: "é um jogo e eu não quero esse realismo extremo".
## Usage: godot --headless --path godot -s tools/build_roster_faces.gd -- <folder of folders>...

const OUT: String = "res://assets/career/faces/"
const BATCH: PackedStringArray = ["mould.bin", "eyes.f32", "skin_suave.png", "eye.png"]
## Calibration: no difference seen beside the PNG, at a fifteenth of its size.
const SKIN_QUALITY: float = 0.9
const EYE_PX: int = 512
## Offsets shorter than this (metres) are dropped.
const STILL_M: float = 0.00002
## Where the head's vertices around the eyes are, in the bind pose (metres).
const EYE_LEVEL_M: float = 1.676
const EYE_REACH_M: float = 0.03
const FRONT_M: float = 0.09

var _neutral: PackedVector3Array = []
## The lashes in the bind pose, and the head vertex each point follows.
var _lashes: PackedVector3Array = []
var _followed: PackedInt32Array = []


func _initialize() -> void:
	var weights: Dictionary = HumanAppearance.new().morph_weights()
	_neutral = HumanAssembler.head_points(HumanAppearance.new(), weights)
	_read_lashes(HumanAssembler.part("eyelashes").mixed_arrays(0, weights))
	var built: int = 0
	for source: String in OS.get_cmdline_user_args():
		for folder: String in DirAccess.get_directories_at(source):
			if not _build(source.path_join(folder), "_".join(folder.split("_").slice(0, 2))):
				quit(1)
				return
			built += 1
	print("%d faces in %s" % [built, OUT])
	quit(0 if built > 0 else 1)


func _build(folder: String, id: String) -> bool:
	for file: String in BATCH:
		if not FileAccess.file_exists(folder.path_join(file)):
			push_error("%s has no %s" % [folder, file])
			return false
	var moves: PackedVector3Array = _head_moves(FileAccess.get_file_as_bytes(folder.path_join("mould.bin")))
	var records: PackedByteArray = _records("head", moves)
	records.append_array(_records("human_eyes", _points(FileAccess.get_file_as_bytes(folder.path_join("eyes.f32")))))
	records.append_array(_records("human_eyelashes", _lash_moves(moves)))
	var bytes: PackedByteArray = FaceResidual.MAGIC.to_ascii_buffer()
	bytes.resize(FaceResidual.HEADER)
	bytes.encode_u32(4, records.size() / FaceResidual.RECORD)
	bytes.append_array(records)
	FileAccess.open(OUT + id + ".bin", FileAccess.WRITE).store_buffer(bytes)
	var skin: Image = Image.load_from_file(folder.path_join("skin_suave.png"))
	var eye: Image = Image.load_from_file(folder.path_join("eye.png"))
	eye.resize(EYE_PX, EYE_PX, Image.INTERPOLATE_LANCZOS)
	return skin.save_webp(OUT + id + ".webp", true, SKIN_QUALITY) == OK and eye.save_webp(OUT + id + "_eye.webp", true, SKIN_QUALITY) == OK


func _head_moves(head: PackedByteArray) -> PackedVector3Array:
	## An offset per head vertex of the moulded file.
	var moves: PackedVector3Array = []
	moves.resize(_neutral.size())
	for row: int in head.decode_u32(4):
		var at: int = FaceResidual.HEADER + FaceResidual.RECORD * row
		moves[head.decode_u32(at + 4)] = FaceResidual._move(head, at)
	return moves


func _read_lashes(arrays: Array) -> void:
	## Each point of the lashes follows the nearest one of the eyelid.
	_lashes = arrays[Mesh.ARRAY_VERTEX]
	for point: Vector3 in _lashes:
		_followed.append(_nearest(point))


func _lash_moves(moves: PackedVector3Array) -> PackedVector3Array:
	var out: PackedVector3Array = []
	for point: int in _lashes.size():
		out.append(moves[_followed[point]])
	return out


func _nearest(point: Vector3) -> int:
	var best: int = -1
	for vertex: int in _neutral.size():
		var at: Vector3 = _neutral[vertex]
		if at.z <= FRONT_M or absf(at.y - EYE_LEVEL_M) >= EYE_REACH_M:
			continue
		if best < 0 or at.distance_squared_to(point) < _neutral[best].distance_squared_to(point):
			best = vertex
	return best


static func _points(bytes: PackedByteArray) -> PackedVector3Array:
	var numbers: PackedFloat32Array = bytes.to_float32_array()
	var out: PackedVector3Array = []
	for first: int in range(0, numbers.size(), 3):
		out.append(Vector3(numbers[first], numbers[first + 1], numbers[first + 2]))
	return out


static func _records(slot: String, moves: PackedVector3Array) -> PackedByteArray:
	var out: PackedByteArray = []
	for vertex: int in moves.size():
		if moves[vertex].length() < STILL_M:
			continue
		var at: int = out.size()
		out.resize(at + FaceResidual.RECORD)
		out.encode_u32(at, FaceResidual.SURFACES[slot])
		out.encode_u32(at + 4, vertex)
		for axis: int in 3:
			out.encode_float(at + 8 + axis * 4, moves[vertex][axis])
	return out
