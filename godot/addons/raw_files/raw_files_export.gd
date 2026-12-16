@tool
extends EditorExportPlugin
## An export keeps the imported texture of an SVG and drops the SVG, and skips folders
## with a .gdignore, even when include_filter names them. The game reads both as bytes:
## in the builds up to 0.4.0 no drawn icon showed (trait badges, medals, camp actions;
## operator 15/12/2026) and no song played.

const RawFiles: GDScript = preload("raw_files.gd")


func _get_name() -> String:
	return "OpenMatRawFiles"


func _export_begin(_features: PackedStringArray, _is_debug: bool, _path: String, _flags: int) -> void:
	for path: String in RawFiles.paths():
		add_file(path, FileAccess.get_file_as_bytes(path), false)
