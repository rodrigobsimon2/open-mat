class_name AccountState
extends RefCounted
## What this installation remembers of its link. No secrets (SecretVault).

const PATH: String = "user://account.json"

var path: String = PATH
var installation_id: String = ""
var device_id: String = ""
var username: String = ""
## The service the link belongs to.
var server: String = ""
## The first screen was answered (WelcomePanel).
var welcomed: bool = false
## fighter_id -> capture id being processed, followed across screens.
var pending: Dictionary = {}
## capture id -> {"stage", "at"}: since when the capture is where it is (ScanProgress).
var stages: Dictionary = {}


static func load_from(path: String = PATH) -> AccountState:
	var state: AccountState = AccountState.new()
	state.path = path
	var data: Variant = JSON.parse_string(FileAccess.get_file_as_string(path)) if FileAccess.file_exists(path) else null
	if data is Dictionary:
		state.installation_id = str(data.get("installation_id", ""))
		state.device_id = str(data.get("device_id", ""))
		state.username = str(data.get("username", ""))
		state.server = str(data.get("server", ""))
		state.welcomed = bool(data.get("welcomed", false))
		if data.get("pending") is Dictionary:
			state.pending = data["pending"]
		if data.get("stages") is Dictionary:
			state.stages = data["stages"]
	if state.installation_id.is_empty():
		state.installation_id = AccountIds.uuid()
		state.save()
	return state


func linked() -> bool:
	return not device_id.is_empty()


func save() -> void:
	var file: FileAccess = FileAccess.open(path, FileAccess.WRITE)
	if file != null:
		file.store_string(JSON.stringify({"installation_id": installation_id, "device_id": device_id,
			"username": username, "server": server, "pending": pending, "stages": stages, "welcomed": welcomed}, "\t"))


func forget() -> void:
	device_id = ""
	username = ""
	pending = {}
	stages = {}
	save()
