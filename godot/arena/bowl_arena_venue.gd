class_name BowlArenaVenue
extends RefCounted
## Installs the operator's bowl (assets/venues/bowl, built by tools/build_bowl_arena.gd)
## in place of the original octagon/stadium, and keeps the fighters on the flat
## centre (the foot of the graduated walls). Example: BowlArenaVenue.install(arena) -> the instanced Node3D.

const SCENE_PATH: String = "res://assets/venues/bowl/bowl_arena.tscn"
## Furthest apothem of the fight camera: 0.35 m inside the rim (6.43 m).
const CAMERA_RIM_M: float = BowlGeometry.HALF_WIDTH_M - 0.35


static func install(parent: Node3D) -> Node3D:
	var scene: PackedScene = load(SCENE_PATH) as PackedScene
	if scene == null:
		push_error("BowlArenaVenue: missing %s; run tools/build_bowl_arena.gd" % SCENE_PATH)
		return null
	var venue: Node3D = scene.instantiate() as Node3D
	parent.add_child(venue)
	_detail_studio(venue)
	_detail_canvas(venue)
	# Fighters stay on the flat centre: they never climb the graduated walls (operator).
	OctagonBoundary.apothem_m = BowlGeometry.CENTER_APOTHEM_M + CageContact.FACE_THICKNESS_M
	OctagonBoundary.diagonal_scale = 1.0  # back to the octagon after an IBJJF bout
	# The camera may ride over the ramps up to just inside the rim.
	OctagonBoundary.camera_room_m = CAMERA_RIM_M - OctagonBoundary.apothem_m
	OctagonBoundary.camera_over_ramps = true
	return venue


static func _detail_studio(venue: Node3D) -> void:
	var strip: Material = IbjjfPavilion.material(Color("#82868a"), 0.58)
	for sector: Node3D in venue.get_node("Estudio").find_children("Setor*", "Node3D", false, false):
		for step: MeshInstance3D in sector.find_children("Degrau*", "MeshInstance3D", false, false):
			var size: Vector3 = (step.mesh as BoxMesh).size
			var lip: Vector3 = step.position + Vector3(0, size.y * 0.5, size.z * 0.5 - 0.02)
			IbjjfPavilion.box(sector, "StepNosing", lip, Vector3(size.x, 0.014, 0.045), strip)
	var section: Node3D = venue.get_node("Estudio/Setor1")
	var desk: Material = IbjjfPavilion.material(Color("#202229"), 0.84)
	IbjjfPavilion.box(section, "DeskPlatform", Vector3(0.25, -0.30, 0.68), Vector3(3.1, 0.60, 1.62), desk)
	IbjjfPavilion.box(section, "JudgesDesk", Vector3(0, 0.34, 0.73), Vector3(1.85, 0.68, 0.67), desk)
	preload("res://arena/ringside_details.gd").scoring_kit(section, Transform3D(Basis.IDENTITY, Vector3(0, 0.68, 0.73)), 0.68)


static func _detail_canvas(venue: Node3D) -> void:
	var floor_mesh: MeshInstance3D = venue.get_node("Bowl/ColisaoBowl/Superficie")
	var canvas: StandardMaterial3D = floor_mesh.get_active_material(0)
	var weave: Image = canvas.albedo_texture.get_image()
	if weave.is_compressed():
		weave.decompress()
	weave.convert(Image.FORMAT_RGB8)
	weave.bump_map_to_normal_map(1.6)
	weave.generate_mipmaps(true)
	var relief: ImageTexture = ImageTexture.create_from_image(weave)
	for index: int in range(floor_mesh.mesh.get_surface_count()):
		var finish: StandardMaterial3D = floor_mesh.get_active_material(index).duplicate()
		finish.normal_enabled = true
		finish.normal_scale = 0.35
		finish.normal_texture = relief
		floor_mesh.set_surface_override_material(index, finish)
