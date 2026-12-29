class_name UpdateSettings
extends RefCounted
## Brings to a downloaded build what the engine had already read from the installed one before
## UpdateBoot loaded it: project settings, input map, audio buses and autoloads.
## The game used to start again with --main-pack for that, and the official Godot 4.7 executables
## abort on it ("compiled without support for path overrides"): 1.0.12 brought an autoload, so
## whoever had installed 1.0.11 or older saw two starts fail, lost the build and went on playing
## the installed one without a word (operator 29/12/2026: "meu amigo que está com um save avançado
## está conseguindo entrar em kanibasami na ibjjf, sendo que bloqueamos essa rota").
## Example: UpdateSettings.catch_up(get_tree().root) as the first thing of an autoload

const BINARY: String = "res://project.binary"
const BUSES: String = "res://default_bus_layout.tres"
const AUTOLOAD: String = "autoload/"
const INPUT: String = "input/"


static func catch_up(root: Window) -> void:
	## Nothing to do when the installed build is the one running.
	var boot: Node = root.get_node_or_null(^"UpdateBoot")
	if boot == null or int(boot.get(&"running")) <= 0:
		return
	apply(UpdatePack.settings(FileAccess.get_file_as_bytes(BINARY)), root)
	if ResourceLoader.exists(BUSES):
		AudioServer.set_bus_layout(load(BUSES) as AudioBusLayout)


static func apply(theirs: Dictionary, root: Window) -> void:
	## `theirs` is UpdatePack.settings of the build that is running.
	var inputs: bool = false
	for key: String in theirs:
		var value: Variant = bytes_to_var_with_objects(theirs[key])
		if key.begins_with(AUTOLOAD):
			_autoload(key.trim_prefix(AUTOLOAD), str(value), root)
		elif (
			not key.begins_with("_")
			and var_to_bytes_with_objects(ProjectSettings.get_setting(key)) != theirs[key]
		):
			ProjectSettings.set_setting(key, value)
			inputs = inputs or key.begins_with(INPUT)
	if inputs:
		InputMap.load_from_project_settings()


static func _autoload(name: String, path: String, root: Window) -> void:
	## "*res://arena/ui_audio.gd" is a node of the root named after the setting.
	if root.has_node(NodePath(name)):
		return
	var source: Resource = load(path.trim_prefix("*"))
	var node: Node = (
		(source as PackedScene).instantiate()
		if source is PackedScene
		else (source as GDScript).new()
	)
	node.name = name
	root.add_child.call_deferred(node)
