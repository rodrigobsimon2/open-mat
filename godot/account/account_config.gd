class_name AccountConfig
extends RefCounted
## Where the account service is. Without it the game shows no account rows and
## stays fully offline. tools/setup_mac.sh writes LOCAL_PATH, so the address
## holds however the game is started; OPENMAT_SERVER or [account] server in
## options.cfg win over it. Headless runs (suites, tools) ignore the file.

const LOCAL_PATH: String = "res://account_server.cfg"


static func local_path() -> String:
	return "" if DisplayServer.get_name() == "headless" else LOCAL_PATH


static func server(local: String = local_path()) -> String:
	var url: String = OS.get_environment("OPENMAT_SERVER")
	if url.is_empty():
		var file: ConfigFile = ConfigFile.new()
		if file.load(GamePreferences.SAVE_PATH) == OK:
			url = str(file.get_value("account", "server", ""))
	if url.is_empty() and not local.is_empty():
		var written: ConfigFile = ConfigFile.new()
		if written.load(local) == OK:
			url = str(written.get_value("account", "server", ""))
	return url.trim_suffix("/") if url.begins_with("https://") or url.begins_with("http://") else ""


static func configured() -> bool:
	return not server().is_empty()
