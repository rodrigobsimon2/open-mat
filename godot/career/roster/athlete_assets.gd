class_name AthleteAssets
extends RefCounted
## Plug-and-play files of a roster athlete: drop them in
## assets/athletes/<athlete id>/ and the game uses them, no code change.
##   model.glb     the athlete's body, skinned to the fighter skeleton (bone
##                 names "Bip Pelvis", "Bip L Thigh"... as in the template
##                 assets/caf/characters/face_00.glb, same rest pose, metres,
##                 Y up). CafCharacter re-binds its meshes to the animated rig,
##                 exactly like the generic CAF fighters, and keeps the model's
##                 own materials.
##   model.json    optional, the CafCharacter report ("skin", "hair",
##                 "hair_color"...) when the model should be painted like a CAF
##                 fighter instead of keeping its materials ("keep_materials": false).
##   card.png      optional full-body card (fight day, loading); .jpg/.webp too.
## Without model.glb the athlete fights as a generic CAF fighter
## (RosterAthlete.generic_look). validate_model() lists what a new model gets
## wrong against the skeleton. See docs/roster.md.
## Example: fighter_b.setup(tint, AthleteAssets.character(athlete), AthleteAssets.appearance(athlete))

const ROOT: String = "res://assets/athletes/"
const MODEL: String = "model"
const IMAGE_EXTENSIONS: PackedStringArray = ["png", "jpg", "webp"]
const REFERENCE_RIG: String = "res://assets/fighters/001/fighter_001.glb"
## Bones a body must be skinned to so every limb follows the animation.
const CORE_BONES: PackedStringArray = [
	"Bip Pelvis", "Bip Spine", "Bip Spine1", "Bip Spine2", "Bip Neck", "Bip Head",
	"Bip L Clavicle", "Bip L UpperArm", "Bip L Forearm", "Bip L Hand",
	"Bip R Clavicle", "Bip R UpperArm", "Bip R Forearm", "Bip R Hand",
	"Bip L Thigh", "Bip L Calf", "Bip L Foot", "Bip R Thigh", "Bip R Calf", "Bip R Foot",
]

static var _rig_bones: PackedStringArray = []


static func folder(athlete_id: String) -> String:
	return ROOT + athlete_id + "/"


static func model_base(athlete_id: String) -> String:
	## Path without extension, the form CafCharacter takes for a full path.
	return folder(athlete_id) + MODEL


static func has_model(athlete_id: String) -> bool:
	return ResourceLoader.exists(model_base(athlete_id) + ".glb")


static func character(athlete: RosterAthlete) -> String:
	## What FighterRig.setup dresses: the athlete's model, else his generic CAF face.
	if has_model(athlete.id):
		return model_base(athlete.id)
	return "face_%02d" % posmod(int(athlete.generic_look()["face"]), CafProfile.FACE_COUNT)


static func appearance(athlete: RosterAthlete) -> Dictionary:
	## CafCharacter colours: an own model keeps its materials (unless its
	## model.json says otherwise); a generic body takes skin shade, haircut and
	## the gear colours of the CAF profile.
	if has_model(athlete.id):
		var report: Dictionary = _report(athlete.id)
		return {"keep_materials": bool(report.get("keep_materials", true))}
	return athlete.to_profile().appearance()


static func _report(athlete_id: String) -> Dictionary:
	var path: String = model_base(athlete_id) + ".json"
	if not FileAccess.file_exists(path):
		return {}
	var data: Variant = JSON.parse_string(FileAccess.get_file_as_string(path))
	return data if data is Dictionary else {}


static func image_path(athlete_id: String, kind: String) -> String:
	## kind: "card"; "" when the file is not there yet.
	for extension: String in IMAGE_EXTENSIONS:
		var path: String = folder(athlete_id) + kind + "." + extension
		if ResourceLoader.exists(path):
			return path
	return ""


static func card(athlete_id: String) -> Texture2D:
	var path: String = image_path(athlete_id, "card")
	return load(path) as Texture2D if not path.is_empty() else null


static func status(athlete_id: String) -> Dictionary:
	## What exists for the athlete: {"model": bool, "card": bool}.
	return {
		"model": has_model(athlete_id),
		"card": not image_path(athlete_id, "card").is_empty(),
	}


static func rig_bones() -> PackedStringArray:
	if _rig_bones.is_empty():
		var packed: PackedScene = load(REFERENCE_RIG) as PackedScene
		if packed != null:
			var root: Node = packed.instantiate()
			var found: Array[Node] = root.find_children("*", "Skeleton3D", true, false)
			if not found.is_empty():
				var skeleton: Skeleton3D = found[0] as Skeleton3D
				for bone: int in range(skeleton.get_bone_count()):
					_rig_bones.append(skeleton.get_bone_name(bone))
			root.free()
	return _rig_bones


static func validate_model(glb_path: String) -> Dictionary:
	## Checks a model against the fighter skeleton before it goes in a folder:
	## {"ok": bool, "meshes": n, "unknown_bones": [...], "missing_core": [...]}.
	## Unknown bones would ride on the head (CafCharacter.FALLBACK_BONE);
	## a core bone no mesh is skinned to leaves that limb still.
	var result: Dictionary = {"ok": false, "meshes": 0, "unknown_bones": PackedStringArray(), "missing_core": PackedStringArray()}
	if not ResourceLoader.exists(glb_path):
		result["error"] = "file not found"
		return result
	var packed: PackedScene = load(glb_path) as PackedScene
	if packed == null:
		result["error"] = "not a scene"
		return result
	var root: Node = packed.instantiate()
	var rig: PackedStringArray = rig_bones()
	var bound: Dictionary = {}
	var unknown: PackedStringArray = []
	var meshes: int = 0
	for node: Node in root.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		if mesh.skin == null:
			continue
		meshes += 1
		for bind: int in range(mesh.skin.get_bind_count()):
			var bone: String = String(mesh.skin.get_bind_name(bind))
			bound[bone] = true
			if not bone in rig and not bone in unknown:
				unknown.append(bone)
	root.free()
	var missing: PackedStringArray = []
	for bone: String in CORE_BONES:
		if not bound.has(bone):
			missing.append(bone)
	result["meshes"] = meshes
	result["unknown_bones"] = unknown
	result["missing_core"] = missing
	result["ok"] = meshes > 0 and missing.is_empty()
	return result
