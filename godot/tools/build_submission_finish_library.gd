extends SceneTree
## Offline converter; the game consumes native AnimationLibrary resources.


func _init() -> void:
	var arguments: PackedStringArray = OS.get_cmdline_user_args()
	if arguments.size() != 2:
		push_error("Expected source JSON and destination AnimationLibrary paths")
		quit(1)
		return
	var parsed: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(arguments[0])) as Dictionary
	var library: AnimationLibrary = AnimationLibrary.new()
	for clip: Dictionary in parsed["clips"]:
		library.add_animation(StringName(clip["name"]), _build_animation(clip))
	var result: Error = ResourceSaver.save(library, arguments[1], ResourceSaver.FLAG_COMPRESS)
	quit(0 if result == OK else 1)


func _build_animation(clip: Dictionary) -> Animation:
	var animation: Animation = Animation.new()
	animation.length = float(clip["length"])
	animation.loop_mode = Animation.LOOP_NONE
	for channel: Dictionary in clip["tracks"]:
		var rotation: bool = channel["type"] == "rotation"
		var index: int = animation.add_track(Animation.TYPE_ROTATION_3D if rotation else Animation.TYPE_POSITION_3D)
		animation.track_set_path(index, NodePath("Skeleton3D:" + str(channel["bone"])))
		_insert_keys(animation, index, channel, rotation)
	return animation


func _insert_keys(animation: Animation, index: int, channel: Dictionary, rotation: bool) -> void:
	for key: int in range(channel["times"].size()):
		var components: Array = channel["values"][key]
		var time: float = float(channel["times"][key])
		if rotation:
			animation.rotation_track_insert_key(index, time, Quaternion(components[0], components[1], components[2], components[3]))
		else:
			animation.position_track_insert_key(index, time, Vector3(components[0], components[1], components[2]))
