class_name AccountConfig
extends RefCounted
## Where the account service is. Without it the game shows no account rows and
## stays fully offline. Set OPENMAT_SERVER, or [account] server in options.cfg.


static func server() -> String:
	var url: String = OS.get_environment("OPENMAT_SERVER")
	if url.is_empty():
		var file: ConfigFile = ConfigFile.new()
		if file.load(GamePreferences.SAVE_PATH) == OK:
			url = str(file.get_value("account", "server", ""))
	return url.trim_suffix("/") if url.begins_with("https://") or url.begins_with("http://") else ""


static func configured() -> bool:
	return not server().is_empty()
