class_name PracticeProgress
extends RefCounted
## What the player has finished in Learn to Play, kept in user://learn_to_play.cfg: the lessons by
## name, and the commands already done of a position he has not finished.
## Example: progress.mark("double_leg"); progress.done.has("double_leg") -> true

const SAVE_PATH: String = "user://learn_to_play.cfg"
const SECTION: String = "learn_to_play"
## v3: the lessons are other ones since 29/12/2026 and go by name.
const DONE_KEY: String = "done_v3"
const MOVES_KEY: String = "moves_v1"

## Lesson id -> true.
var done: Dictionary = {}
## Position lesson id -> commands done, PackedStringArray.
var moves: Dictionary = {}
var _path: String = ""


func _init(path: String = SAVE_PATH) -> void:
	## "" keeps nothing on the disk.
	_path = path
	var file: ConfigFile = ConfigFile.new()
	if path.is_empty() or file.load(path) != OK:
		return
	for id: Variant in file.get_value(SECTION, DONE_KEY, []):
		if PracticeLessons.index(str(id)) >= 0:
			done[str(id)] = true
	moves = file.get_value(SECTION, MOVES_KEY, {})


func mark(id: String) -> void:
	moves.erase(id)
	done[id] = true
	_save()


func mark_moves(id: String, made: PackedStringArray) -> void:
	moves[id] = made
	_save()


func forget_moves(id: String) -> void:
	if moves.erase(id):
		_save()


func moves_of(id: String) -> PackedStringArray:
	return moves.get(id, PackedStringArray())


func _save() -> void:
	if _path.is_empty():
		return
	var file: ConfigFile = ConfigFile.new()
	file.set_value(SECTION, DONE_KEY, done.keys())
	file.set_value(SECTION, MOVES_KEY, moves)
	var error: Error = file.save(_path)
	if error != OK:
		push_warning("Learn to Play was not saved to %s: %s" % [_path, error_string(error)])
