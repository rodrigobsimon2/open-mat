extends Node
## Loads the newest downloaded build over the installed one, before anything else of the
## game exists (operator 15/12/2026: "tem que ter um autoupdater, quem já tem uma versão
## do game não precisa ficar baixando toda hora um novo"). It is the first autoload and
## names no other script: whatever it touched would stay at the installed version.
## The installed files are never changed, so the Mac app keeps its signature.
## A build that does not reach the menu TRIES times is deleted and never fetched again.

const FOLDER: String = "user://updates"
const STATE: String = "user://updates/update.json"
const BUILD: String = "open_mat/build"
const VERSION: String = "application/config/version"
## Godot hides --main-pack from OS.get_cmdline_args, so a start on a downloaded pack
## also carries this mark and the file's name, after the "--" of the user's arguments.
const MARK: String = "--open-mat-pack"
const TRIES: int = 2

## The downloaded build in use, 0 when the installed one runs.
var running: int = 0
var _leaving: bool = false


func _init() -> void:
	# Only an exported game has this file; the editor and the suites run from the project.
	if FileAccess.file_exists("res://project.binary"):
		_start()


func _start() -> void:
	var state: Dictionary = read_state()
	var build: int = int(state.get("build", 0))
	if build <= 0:
		return
	var installed: int = int(ProjectSettings.get_setting(BUILD, 0))
	if from_pack(OS.get_cmdline_user_args(), str(state["file"])):
		running = build
		return
	match verdict(state, installed, _size_of(FOLDER.path_join(str(state["file"])))):
		"drop":
			drop(state, false)
		"refuse":
			drop(state, true)
		"load":
			_load(state)


static func verdict(state: Dictionary, installed: int, size: int) -> String:
	## What to do with the downloaded build. Example: verdict({"build": 4, ...}, 5, n) -> "drop"
	if int(state.get("build", 0)) <= installed or size != int(state.get("size", -1)):
		return "drop"
	return "refuse" if int(state.get("tries", 0)) >= TRIES else "load"


static func from_pack(arguments: PackedStringArray, file: String) -> bool:
	## Whether this process was started on the downloaded pack itself.
	var at: int = arguments.find(MARK)
	return at >= 0 and at + 1 < arguments.size() and arguments[at + 1] == file


static func start_arguments(path: String) -> PackedStringArray:
	## What starts the game on the pack at `path`, a full path on disk.
	return PackedStringArray(["--main-pack", path, "--", MARK, path.get_file()])


static func mac_reopen(program: String, arguments: PackedStringArray) -> PackedStringArray:
	## The /bin/sh arguments that open the app bundle of `program` again a second from now,
	## when this process is gone; empty when `program` is not inside a bundle.
	## Example: mac_reopen("/Applications/Open Mat.app/Contents/MacOS/Open Mat", []) ->
	## ["-c", "sleep 1; open -n '/Applications/Open Mat.app'"]
	var at: int = program.find(".app/Contents/MacOS/")
	if at < 0:
		return PackedStringArray()
	var words: PackedStringArray = [program.left(at + 4)]
	if not arguments.is_empty():
		words.append("--args")
		words.append_array(arguments)
	var line: String = "sleep 1; open -n"
	for word: String in words:
		line += " " + ("--args" if word == "--args" and words.find(word) == 1 else "'%s'" % word.replace("'", "'\\''"))
	return PackedStringArray(["-c", line])


static func reopen(arguments: PackedStringArray) -> bool:
	## Starts the game again with `arguments`; the caller quits. On the Mac the system's
	## `open` does it after this process ends (operator 17/12/2026: "no mac atualizar e
	## reiniciar não reabre o jogo"): the engine's own launch of the bundle, from a
	## process that is starting or quitting, did not bring the game back there.
	var shell: PackedStringArray = mac_reopen(OS.get_executable_path(), arguments) if OS.get_name() == "macOS" else PackedStringArray()
	if not shell.is_empty():
		return OS.create_process("/bin/sh", shell) > 0
	return OS.create_instance(arguments) > 0


func _load(state: Dictionary) -> void:
	state["tries"] = int(state.get("tries", 0)) + 1
	write_state(state)
	var path: String = FOLDER.path_join(str(state["file"]))
	if bool(state.get("relaunch", false)):
		# The build changes what the engine reads before this script: start again on it.
		_leaving = reopen(start_arguments(ProjectSettings.globalize_path(path)))
		return
	if not ProjectSettings.load_resource_pack(path, true):
		return
	running = int(state["build"])
	ProjectSettings.set_setting(BUILD, running)
	ProjectSettings.set_setting(VERSION, str(state["version"]))
	_reload_translations()


func _ready() -> void:
	if _leaving:
		get_tree().quit()


func _reload_translations() -> void:
	## The engine read them from the installed pack.
	TranslationServer.clear()
	for path: String in ProjectSettings.get_setting("internationalization/locale/translations", PackedStringArray()):
		var words: Translation = ResourceLoader.load(path, "", ResourceLoader.CACHE_MODE_IGNORE) as Translation
		if words != null:
			TranslationServer.add_translation(words)


func confirm() -> void:
	## The menu is up: this build works.
	var state: Dictionary = read_state()
	if running > 0 and int(state.get("build", 0)) == running and int(state.get("tries", 0)) > 0:
		state["tries"] = 0
		write_state(state)
		_sweep(str(state["file"]))


static func _sweep(used: String) -> void:
	## The packs of earlier builds: closed now, and 700 MB each.
	for name: String in DirAccess.get_files_at(FOLDER):
		if name.get_extension() == "pck" and name != used:
			DirAccess.remove_absolute(FOLDER.path_join(name))


static func drop(state: Dictionary, refused: bool) -> void:
	DirAccess.remove_absolute(FOLDER.path_join(str(state.get("file", "none"))))
	var kept: Array = state.get("refused", [])
	if refused:
		kept.append(int(state["build"]))
	write_state({"refused": kept})


static func read_state(path: String = STATE) -> Dictionary:
	if not FileAccess.file_exists(path):
		return {}
	var found: Variant = JSON.parse_string(FileAccess.get_file_as_string(path))
	return found if found is Dictionary else {}


static func write_state(state: Dictionary, path: String = STATE) -> void:
	DirAccess.make_dir_recursive_absolute(path.get_base_dir())
	var file: FileAccess = FileAccess.open(path, FileAccess.WRITE)
	if file != null:
		file.store_string(JSON.stringify(state))


static func _size_of(path: String) -> int:
	var file: FileAccess = FileAccess.open(path, FileAccess.READ)
	return file.get_length() if file != null else -1
