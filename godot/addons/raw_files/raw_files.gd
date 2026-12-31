@tool
extends RefCounted
## The files the game reads as bytes: CareerIcons and IbjjfMatPrint rasterize SVGs at the
## size they are shown; SoundtrackPlayer opens the songs; HumanMaterials the faces of the roster. Read by the export and by
## tools/check_exported_pack.gd.

const FOLDERS: Dictionary = {
	"res://assets/phone/": ["html"],
	"res://assets/career/icons/": ["svg"],
	"res://assets/career/faces/": ["bin", "webp"],
	"res://assets/venues/adcc/": ["svg"],
	"res://assets/presentation/": ["svg"],
	"res://assets/music/tracks/": ["mp3", "ogg", "wav"],
}


static func paths() -> PackedStringArray:
	var found: PackedStringArray = []
	for folder: String in FOLDERS:
		for name: String in DirAccess.get_files_at(folder):
			if name.get_extension().to_lower() in FOLDERS[folder]:
				found.append(folder + name)
	return found
