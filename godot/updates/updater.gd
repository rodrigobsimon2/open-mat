class_name Updater
extends Node
## Looks for a newer build when the main menu opens and brings it in the background. It is
## used from the next start, or right away with □ (UpdateToast) or from OPTIONS.
## Off in the editor, in headless runs and in builds exported without an update key.
## Example: Updater.ensure(get_tree())

const BOOT: Script = preload("res://updates/update_boot.gd")
const NODE: String = "Updater"
const SETTINGS: String = "res://account_server.cfg"

var job: UpdateJob
## What the job last said: the thread writes the job, the menu reads these.
var stage: String = ""
var version: String = ""
var build: int = 0
var _thread: Thread = Thread.new()


static func ensure(tree: SceneTree) -> Updater:
	## One per run, kept across scenes; null where updates are off.
	var known: Updater = tree.root.get_node_or_null(NODE) as Updater
	if known != null or not enabled():
		return known
	var updater: Updater = Updater.new()
	updater.name = NODE
	tree.root.add_child.call_deferred(updater)
	return updater


static func enabled() -> bool:
	return FileAccess.file_exists("res://project.binary") and not key().is_empty() and AccountConfig.configured() and platform() != ""


static func key(path: String = SETTINGS) -> String:
	var file: ConfigFile = ConfigFile.new()
	return str(file.get_value("updates", "key", "")) if file.load(path) == OK else ""


static func platform() -> String:
	return {"macOS": "macos", "Windows": "windows"}.get(OS.get_name(), OS.get_environment("OPENMAT_UPDATE_PLATFORM"))


static func installed_pack() -> String:
	## The pack the game is running from.
	var state: Dictionary = BOOT.read_state()
	if int(state.get("build", 0)) == int(ProjectSettings.get_setting(BOOT.BUILD, 0)) and state.has("file"):
		return BOOT.FOLDER.path_join(str(state["file"]))
	var program: String = OS.get_executable_path()
	var beside: String = program.get_basename() + ".pck"
	return beside if FileAccess.file_exists(beside) else program.get_base_dir().path_join("../Resources").path_join(program.get_file().get_basename() + ".pck")


func _ready() -> void:
	_start()


func _start() -> void:
	job = UpdateJob.new()
	job.question = "%s/updates/%s" % [AccountConfig.server(), platform()]
	job.key = key()
	job.my_pack = installed_pack()
	job.installed = int(ProjectSettings.get_setting(BOOT.BUILD, 0))
	job.news = _heard
	stage = "asking"
	_thread.start(job.run, Thread.PRIORITY_LOW)


func check() -> void:
	## OPTIONS → Check for updates: asks again now. A build refused after failed starts gets
	## another chance, because the player is asking for it. Nothing while one is on its way.
	if busy() or ready_to_restart():
		return
	_thread.wait_to_finish()
	var state: Dictionary = BOOT.read_state()
	if not Array(state.get("refused", [])).is_empty():
		state["refused"] = []
		BOOT.write_state(state)
	_start()


func busy() -> bool:
	return stage in ["asking", "fetching"]


func _heard(next: String, its_version: String, its_build: int) -> void:
	stage = next
	version = its_version
	build = its_build


func _exit_tree() -> void:
	if _thread.is_started():
		job.http.stopped = true
		_thread.wait_to_finish()


func ready_to_restart() -> bool:
	return stage == "ready"


func share() -> float:
	## How much of the download has come, 0 to 1.
	return float(job.done_bytes) / job.total_bytes if job != null and job.total_bytes > 0 else 0.0


static func status(now: String, done: float) -> String:
	## The value beside "Check for updates" in OPTIONS, before translation.
	## Example: Updater.status("fetching", 0.43) -> "43%"
	match now:
		"asking":
			return "Checking"
		"fetching":
			return "%d%%" % int(done * 100.0)
		"ready":
			return "Restart and update"
		"engine":
			return "Get it on the download page"
		"none":
			return "Up to date"
	return "Could not check"


func restart() -> void:
	## Opens the game again, now on the new build.
	# Without arguments: UpdateBoot chooses the pack.
	if OS.get_name() == "macOS" and BOOT.reopen(PackedStringArray()):
		get_tree().quit()
		return
	OS.set_restart_on_exit(true)
	get_tree().quit()
