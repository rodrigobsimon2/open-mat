class_name SecretVault
extends RefCounted
## The device secret in the system's vault: the macOS keychain, or a DPAPI blob
## on Windows. Elsewhere, or when the vault refuses, it lives in memory until
## the game closes (plan v4, section 4).

const SERVICE: String = "openmat-device"
const ENV: String = "OPENMAT_SECRET"
const DPAPI_FILE: String = "user://device.dpapi"

static var _memory: Dictionary = {}


static func store(key: String, secret: String) -> void:
	_memory[key] = secret
	match OS.get_name():
		"macOS":
			OS.execute("security", ["add-generic-password", "-U", "-s", SERVICE, "-a", key, "-w", secret])
		"Windows":
			var blob: String = _powershell(secret, "ConvertFrom-SecureString (ConvertTo-SecureString $env:%s -AsPlainText -Force)" % ENV)
			var file: FileAccess = FileAccess.open(DPAPI_FILE, FileAccess.WRITE)
			if file != null and not blob.is_empty():
				file.store_string(blob)


static func load_secret(key: String) -> String:
	if _memory.has(key):
		return _memory[key]
	var secret: String = ""
	match OS.get_name():
		"macOS":
			var out: Array = []
			if OS.execute("security", ["find-generic-password", "-s", SERVICE, "-a", key, "-w"], out) == 0:
				secret = str(out[0]).strip_edges()
		"Windows":
			var blob: String = FileAccess.get_file_as_string(DPAPI_FILE).strip_edges()
			if not blob.is_empty():
				secret = _powershell(blob, "[Net.NetworkCredential]::new('', (ConvertTo-SecureString $env:%s)).Password" % ENV)
	if not secret.is_empty():
		_memory[key] = secret
	return secret


static func erase(key: String) -> void:
	_memory.erase(key)
	match OS.get_name():
		"macOS":
			OS.execute("security", ["delete-generic-password", "-s", SERVICE, "-a", key])
		"Windows":
			DirAccess.remove_absolute(DPAPI_FILE)


static func _powershell(input: String, command: String) -> String:
	# The value goes in the environment, never on the command line.
	OS.set_environment(ENV, input)
	var out: Array = []
	var code: int = OS.execute("powershell", ["-NoProfile", "-NonInteractive", "-Command", command], out)
	OS.set_environment(ENV, "")
	return str(out[0]).strip_edges() if code == 0 and not out.is_empty() else ""
