@tool
extends EditorPlugin
## Adds RawFilesExport to every export of the project.

const RawFilesExport: GDScript = preload("raw_files_export.gd")

var _export: EditorExportPlugin


func _enter_tree() -> void:
	_export = RawFilesExport.new()
	add_export_plugin(_export)


func _exit_tree() -> void:
	remove_export_plugin(_export)
	_export = null
