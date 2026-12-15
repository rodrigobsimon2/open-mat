class_name FaceCache
extends RefCounted
## Scans downloaded to this computer, one folder per account and capture. A
## folder is written whole under a temporary name and renamed, so a broken
## download never replaces a good one.

const ROOT: String = "user://faces"
const MANIFEST: String = "face.json"

## Scans written or removed since the game opened; who keeps a read compares it.
static var stored: int = 0


static func folder(account: String, scan_id: String, root: String = ROOT) -> String:
	return root.path_join(account.validate_filename()).path_join(scan_id.validate_filename())


static func store(account: String, scan_id: String, manifest: Dictionary, files: Dictionary,
		root: String = ROOT) -> String:
	## `files` is {name: bytes}, already checked with FaceManifest. Returns the
	## folder, or "" when the disk refused.
	var final: String = folder(account, scan_id, root)
	var draft: String = final + ".part"
	_remove(draft)
	if DirAccess.make_dir_recursive_absolute(draft) != OK:
		return ""
	var all: Dictionary = files.duplicate()
	all[MANIFEST] = JSON.stringify(manifest).to_utf8_buffer()
	for name: String in all:
		var file: FileAccess = FileAccess.open(draft.path_join(name), FileAccess.WRITE)
		if file == null or not file.store_buffer(all[name]):
			_remove(draft)
			return ""
		file.close()
	_remove(final)
	stored += 1
	return final if DirAccess.rename_absolute(draft, final) == OK else ""


static func read(path: String, scan_id: String, mesh_version: String, sliders: PackedStringArray) -> Dictionary:
	## The cached scan if it is still whole and made for this head, else {}.
	if not FileAccess.file_exists(path.path_join(MANIFEST)):
		return {}
	var manifest: Variant = JSON.parse_string(FileAccess.get_file_as_string(path.path_join(MANIFEST)))
	if not FaceManifest.error(manifest, scan_id, mesh_version, sliders).is_empty():
		return {}
	for key: String in FaceManifest.files_of(manifest):
		var bytes: PackedByteArray = FileAccess.get_file_as_bytes(path.path_join(manifest[key]["file"]))
		if not FaceManifest.file_error(manifest, key, bytes).is_empty():
			return {}
	var out: Dictionary = {"weights": FaceManifest.weights_of(manifest), "albedo": path.path_join(FaceManifest.ALBEDO)}
	if manifest.get("residual") != null:
		out["residual"] = path.path_join(FaceManifest.RESIDUAL)
	return out


static func remove_account(account: String, root: String = ROOT) -> void:
	## Logout and account deletion take the copies with them.
	_remove(root.path_join(account.validate_filename()))
	stored += 1


static func remove_scan(account: String, scan_id: String, root: String = ROOT) -> void:
	_remove(folder(account, scan_id, root))
	stored += 1


static func _remove(path: String) -> void:
	if not DirAccess.dir_exists_absolute(path):
		return
	for name: String in DirAccess.get_directories_at(path):
		_remove(path.path_join(name))
	for name: String in DirAccess.get_files_at(path):
		DirAccess.remove_absolute(path.path_join(name))
	DirAccess.remove_absolute(path)
