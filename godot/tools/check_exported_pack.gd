extends SceneTree
## Run by tools/export_game.sh on the exported pack: every file the game reads as bytes is
## inside, the icons can be drawn and the songs can be played. The list comes from the
## project the pack was made of, one path per line.
## Example: godot --headless --main-pack OpenMat.pck -s <project>/tools/check_exported_pack.gd -- raw.txt

const LIST_ARGUMENT: String = "--list"


func _initialize() -> void:
	var file: String = OS.get_cmdline_user_args()[0]
	if file == LIST_ARGUMENT:
		for path: String in load("res://addons/raw_files/raw_files.gd").paths():
			print("raw ", path)
		quit()
		return
	var failures: PackedStringArray = problems(FileAccess.get_file_as_string(file).split("\n", false))
	for failure: String in failures:
		printerr("ERROR: ", failure)
	quit(0 if failures.is_empty() else 1)


static func problems(paths: PackedStringArray) -> PackedStringArray:
	var found: PackedStringArray = []
	if paths.is_empty():
		found.append("the list of raw files is empty")
	for path: String in paths:
		if not FileAccess.file_exists(path):
			found.append("%s is not in the pack" % path)
		elif path.get_extension() == "html":
			var page := FileAccess.get_file_as_string(path)
			if not "__PORT__" in page or not "__LOGO__" in page or not "__BUTTONS__" in page:
				found.append("%s is missing the phone controller template" % path)
		elif path.get_extension() == "svg":
			if Image.new().load_svg_from_buffer(FileAccess.get_file_as_bytes(path)) != OK:
				found.append("%s cannot be drawn" % path)
		elif path.get_extension() == "bin":  # a roster head shape (FaceResidual)
			if FileAccess.get_file_as_bytes(path).slice(0, 4).get_string_from_ascii() != "OMF1":
				found.append("%s is not a head shape" % path)
		elif path.get_extension() == "webp":  # a roster skin or eye (HumanMaterials)
			if Image.new().load_webp_from_buffer(FileAccess.get_file_as_bytes(path)) != OK:
				found.append("%s cannot be drawn" % path)
		elif load("res://arena/soundtrack_player.gd").load_stream(path) == null:
			found.append("%s cannot be played" % path)
	return found
