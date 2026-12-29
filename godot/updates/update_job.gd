class_name UpdateJob
extends RefCounted
## Brings one build to this computer, on a thread: asks the server for it, fetches the
## parts that changed, puts the pack together and checks its SHA-256.
## Example: job.run() in a Thread, then job.result -> "ready"

const BOOT: Script = preload("res://updates/update_boot.gd")
const ENDINGS: String = ".part"
const ATTEMPTS: int = 4

## Where to ask, and what the server wants to hear (UpdateJob.address).
var question: String
var key: String
var my_pack: String
var installed: int
var folder: String = BOOT.FOLDER
var http: UpdateHttp = UpdateHttp.new()
## What the server answered: version, build, engine, size, sha256, url.
var found: Dictionary = {}
## "none", "ready", "engine" (a full download is needed), "offline" (no answer) or "failed"; read
## it once the thread is done.
var result: String = ""
## Called on the main thread with (stage, version, build): "fetching", then the result.
var news: Callable = Callable()
var done_bytes: int = 0
var total_bytes: int = 0


func run() -> void:
	result = _run()
	_tell(result)


func _tell(stage: String) -> void:
	if news.is_valid():
		news.call_deferred(stage, str(found.get("version", "")), int(found.get("build", 0)))


func _run() -> String:
	found = http.json(question, ["X-OpenMat-Key: " + key])
	if found.is_empty():
		return "offline"
	var state: Dictionary = BOOT.read_state(_state_path())
	match wanted(found, installed, state, _engine()):
		"none":
			return "none"
		"engine":
			return "engine"
		"ready":
			return "ready"
	DirAccess.make_dir_recursive_absolute(folder)
	_clear(state)
	_tell("fetching")
	var out: String = _part()
	if not _assemble(UpdatePack.read_directory(my_pack), out):
		return "failed"
	if UpdatePack.sha256(out) != str(found["sha256"]):
		# A file that did not match its listing: next time from zero, all of it.
		DirAccess.remove_absolute(out)
		_remember(0)
		return "failed"
	return "ready" if _install(out, state) else "failed"


static func wanted(answer: Dictionary, installed_build: int, state: Dictionary, engine: String) -> String:
	## What to do with the server's answer: "fetch", "none", "ready" (already here) or
	## "engine" (made for another Godot, or it failed to start here: only the whole download
	## helps, and the player has to be told).
	var build: int = int(answer.get("build", 0))
	if build <= installed_build or not str(answer.get("url", "")).begins_with("http"):
		return "none"
	if Array(state.get("refused", [])).any(func(b: Variant) -> bool: return int(b) == build):
		return "engine"
	if int(state.get("build", 0)) == build:
		return "ready"
	return "fetch" if str(answer.get("engine", "")) == engine else "engine"


static func _engine() -> String:
	var version: Dictionary = Engine.get_version_info()
	return "%d.%d.%d" % [version["major"], version["minor"], version["patch"]]


func _assemble(mine: Dictionary, out: String) -> bool:
	var size: int = int(found["size"])
	var header: PackedByteArray = _range(0, UpdatePack.HEADER)
	var end: int = UpdatePack.directory_at(header)
	if end <= 0 or end >= size:
		return false
	var listing: PackedByteArray = _range(end, size - end)
	if listing.size() != size - end:
		return false
	var theirs: Dictionary = UpdatePack.directory(header, listing)
	var steps: Dictionary = UpdatePack.plan(mine, theirs, end)
	var begun: int = _begun() if FileAccess.file_exists(out) else 0
	var file: FileAccess = FileAccess.open(out, FileAccess.READ_WRITE if begun > 0 else FileAccess.WRITE_READ)
	if file == null or file.resize(size) != OK:
		return false
	_store(file, 0, header)
	_store(file, end, listing)
	if begun == 0 and not UpdatePack.copy_files(my_pack, file, steps["copy"]):
		return false
	if not _fetch(file, steps["fetch"], begun):
		return false
	file.close()
	return true


func _fetch(file: FileAccess, spans: Array, begun: int) -> bool:
	total_bytes = spans.reduce(func(sum: int, span: Array) -> int: return sum + int(span[1]), 0)
	for index: int in spans.size():
		var span: Array = spans[index]
		if index >= begun:
			var bytes: PackedByteArray = _range(span[0], span[1])
			if bytes.size() != int(span[1]):
				return false
			_store(file, span[0], bytes)
			file.flush()
			_remember(index + 1)
		done_bytes += int(span[1])
	return file.get_error() == OK


func _range(from: int, length: int) -> PackedByteArray:
	## The link lasts minutes: a refused range asks the server for another.
	for attempt: int in ATTEMPTS:
		if http.stopped:
			return []
		var bytes: PackedByteArray = []
		var status: int = http.read(str(found["url"]), ["Range: bytes=%d-%d" % [from, from + length - 1]],
			func(piece: PackedByteArray) -> void: bytes.append_array(piece))
		if status == 206 and bytes.size() == length:
			return bytes
		OS.delay_msec(500 * attempt)
		var again: Dictionary = http.json(question, ["X-OpenMat-Key: " + key])
		if not again.is_empty() and str(again.get("sha256", "")) != str(found["sha256"]):
			return []
		found["url"] = str(again.get("url", found["url"]))
	return []


static func _store(file: FileAccess, at: int, bytes: PackedByteArray) -> void:
	file.seek(at)
	file.store_buffer(bytes)


func _install(out: String, state: Dictionary) -> bool:
	# "relaunch" makes the installed UpdateBoot start on --main-pack, which the executable refuses:
	# UpdateSettings does that part.
	var name: String = "build_%d.pck" % int(found["build"])
	if DirAccess.rename_absolute(out, folder.path_join(name)) != OK:
		return false
	DirAccess.remove_absolute(_progress_path())
	BOOT.write_state({"build": int(found["build"]), "version": str(found["version"]), "file": name, "size": int(found["size"]),
		"relaunch": false, "tries": 0, "refused": state.get("refused", [])}, _state_path())
	return true


func _clear(state: Dictionary) -> void:
	## Parts of other builds. The pack in use stays until the next start: it is open.
	for name: String in DirAccess.get_files_at(folder):
		var path: String = folder.path_join(name)
		if name.get_extension() in ["part", "pck"] and path != _part() and name != str(state.get("file", "")) and name != my_pack.get_file():
			DirAccess.remove_absolute(path)


func _part() -> String:
	return folder.path_join("build_%d.pck%s" % [int(found["build"]), ENDINGS])


func _state_path() -> String:
	return folder.path_join(BOOT.STATE.get_file())


func _progress_path() -> String:
	return folder.path_join("progress.json")


func _begun() -> int:
	## Fetches already written to the part of this very pack.
	var kept: Dictionary = BOOT.read_state(_progress_path())
	return int(kept.get("done", 0)) if kept.get("sha256", "") == found["sha256"] and kept.get("from", "") == my_pack else 0


func _remember(count: int) -> void:
	BOOT.write_state({"sha256": found["sha256"], "from": my_pack, "done": count}, _progress_path())
