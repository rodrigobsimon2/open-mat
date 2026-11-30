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
	ShadowBudget.stop_casting(venue)  # the mat receives the fighters' shadows, casts none
	# Fighters stay on the flat centre: they never climb the graduated walls (operator).
	OctagonBoundary.apothem_m = BowlGeometry.CENTER_APOTHEM_M + CageContact.FACE_THICKNESS_M
	OctagonBoundary.diagonal_scale = 1.0  # back to the octagon after an IBJJF bout
	# The camera may ride over the ramps up to just inside the rim.
	OctagonBoundary.camera_room_m = CAMERA_RIM_M - OctagonBoundary.apothem_m
	OctagonBoundary.camera_over_ramps = true
	return venue
