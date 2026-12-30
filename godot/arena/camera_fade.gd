class_name CameraFade
extends RefCounted
## Lets a character melt away when it comes too near the camera.
## With the fight camera low and 3.2 m from the fighters (as in the original
## gameplay), the referee sometimes walks between it and the fight; in a
## capture of 29/11/2026 his shoulder covered half the screen. Prototype rule,
## not read from the original: his materials dither out below FULLY_HIDDEN_M
## and are whole again from FULLY_SHOWN_M.
## Example: CameraFade.apply(referee.rig)

const FULLY_HIDDEN_M: float = 1.5
const FULLY_SHOWN_M: float = 2.6


static func apply(root: Node) -> int:
	## Returns how many materials were set to fade.
	var count: int = 0
	for node: Node in root.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		if mesh.material_override is BaseMaterial3D:
			mesh.material_override = fading(mesh.material_override as BaseMaterial3D)
			count += 1
			continue
		for surface: int in range(mesh.mesh.get_surface_count() if mesh.mesh != null else 0):
			var material: BaseMaterial3D = mesh.get_active_material(surface) as BaseMaterial3D
			if material != null:
				mesh.set_surface_override_material(surface, fading(material))
				count += 1
	return count


static func fading(material: BaseMaterial3D) -> BaseMaterial3D:
	## A copy of `material` that dithers out near the camera.
	var own: BaseMaterial3D = material.duplicate() as BaseMaterial3D
	own.distance_fade_mode = BaseMaterial3D.DISTANCE_FADE_PIXEL_DITHER
	own.distance_fade_min_distance = FULLY_HIDDEN_M
	own.distance_fade_max_distance = FULLY_SHOWN_M
	return own


static func hold(root: Node, whole: bool) -> void:
	## Keeps him whole however near the camera is, or lets him melt again: in the scenes after the
	## bout the original films over his shoulder. Example: CameraFade.hold(referee.rig, true)
	for node: Node in root.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		var materials: Array[Material] = [mesh.material_override]
		for surface: int in mesh.get_surface_override_material_count():
			materials.append(mesh.get_surface_override_material(surface))
		for material: Material in materials:
			var own: BaseMaterial3D = material as BaseMaterial3D
			if own != null and own.distance_fade_mode != BaseMaterial3D.DISTANCE_FADE_DISABLED:
				own.distance_fade_min_distance = 0.0 if whole else FULLY_HIDDEN_M
				own.distance_fade_max_distance = 0.01 if whole else FULLY_SHOWN_M
