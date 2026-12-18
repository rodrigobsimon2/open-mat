class_name DojoRoom
extends TrainingRoom
## The academy of the career (operator 16/12/2026: "um da propria academia para
## treinarmos os especificos de jj tipo sparring e treino tecnico"): the mats inside
## padded walls, the trophies and the academy's logo, and a wooden lane by the door with
## the shelves, the lockers and the fountain. On the mats there are only mats and people
## in training clothes (operator 17/12/2026: "no tatame só tem tatame e pessoas mesmo",
## "ninguem pode usar tenis ou estar de calça jeans").
## Example: var room: DojoRoom = DojoRoom.new(); room.logo = gym_logo; add_child(room)

const HALF: Vector2 = Vector2(8.0, 6.0)
const DOOR: Vector2 = Vector2(6.5, 5.2)
const START: Vector2 = Vector2(6.5, 4.0)
## The mats run from the left wall to this x; the wooden lane takes the rest.
const MAT_EDGE_X: float = 5.0
const MAT_CENTER: Vector2 = Vector2(-1.5, 0.0)
const TILE: Vector2 = Vector2(1.0, 2.0)
const MAT_COLORS: Array[Color] = [Color("#2a4d6b"), Color("#30566f")]
## The trophy shelves hang this far from the logo's edge, and never nearer its middle
## than SHELF_MIN_M (operator 17/12/2026: "está tapando a logo").
const SHELF_GAP_M: float = 0.9
const SHELF_MIN_M: float = 3.6
const LOGO_HEIGHT_M: float = 1.5
const WOOD_COLOR: Color = Color("#6b4f34")
const MAT_TOP_M: float = 0.04
const PAD_SIZE: Vector3 = Vector3(1.0, 1.5, 0.07)
const PAD_COLOR: Color = Color("#23272c")
## The front wall keeps its pads up to here; the door wall takes the rest.
const PAD_FRONT_END_X: float = 2.6
const FURNITURE: Array = [
	["dojo-grappling-dummy", Vector3(5.6, 0.0, 2.2), -PI / 2.0],
	["dojo-grappling-dummy", Vector3(5.6, 0.0, 1.2), -PI / 2.0],
	["dojo-interval-timer", Vector3(-1.5, 3.5, -5.94), 0.0],
	["gym-floor-fan", Vector3(5.6, 0.0, -4.2), -PI / 5.0],
	["dojo-cubby-shelf", Vector3(7.72, 0.0, 2.6), -PI / 2.0],
	["team-bench", Vector3(7.6, 0.0, 0.6), -PI / 2.0],
	["team-bench", Vector3(7.6, 0.0, -0.6), -PI / 2.0],
	["gym-lockers", Vector3(7.65, 0.0, -2.6), -PI / 2.0],
	["dojo-water-fountain", Vector3(7.7, 0.0, -4.4), -PI / 2.0],
	["dojo-cleaning-cart", Vector3(5.8, 0.0, -5.4), 0.0],
	["mat-stack", Vector3(6.9, 0.0, -5.3), 0.0],
	["hanging-speaker", Vector3(-7.4, 3.2, -5.5), PI / 4.0],
	["hanging-speaker", Vector3(4.4, 3.2, -5.5), -PI / 4.0],
]
const PEOPLE: Array = [
	["athlete_4", -5.6, 3.4, 1, 0, "MX_ARM_STRETCH"],
	["athlete_5", -4.4, 4.2, 0, -1, "MX_NECK_STRETCH"],
	["athlete_6", -5.8, -2.8, 1, 0, "MX_SITUP"],
	["athlete_1", 6.3, -1.6, 1, 0, "UA_TALK"],
	["athlete_2", 6.3, -3.0, 0, 1, "UA_TALK"],
]

## The academy's logo, drawn on the back wall over the pads.
var logo: Texture2D


func _ready() -> void:
	raise(HALF, WOOD_COLOR, START)
	_mats()
	_pads()
	furnish(FURNITURE)
	VenueExitDoor.build(self, Vector3(DOOR.x - 1.3, 0.0, HALF.y - 0.2), PI, WALL_COLOR)
	lamps([Vector2(-5, -3), Vector2(-1, -3), Vector2(3, -3), Vector2(-5, 3), Vector2(-1, 3), Vector2(3, 3), Vector2(6.5, 0)], 1.4, 1)
	people(PEOPLE)
	if logo != null:
		_logo()
	for side: float in [-1.0, 1.0]:
		VenueProps.put(self, "dojo-trophy-shelf", Vector3(MAT_CENTER.x + side * shelf_offset(), 2.0, -HALF.y + 0.16), 0.0)


func shelf_offset() -> float:
	## How far from the logo's middle each trophy shelf hangs.
	var half_logo: float = 0.0 if logo == null else LOGO_HEIGHT_M * logo.get_width() / maxf(logo.get_height(), 1.0) * 0.5
	var half_shelf: float = VenueProps.size("dojo-trophy-shelf").x * 0.5
	return minf(maxf(SHELF_MIN_M, half_logo + SHELF_GAP_M + half_shelf), MAT_EDGE_X - MAT_CENTER.x - half_shelf - 0.2)


func _mats() -> void:
	## 1 × 2 m tiles in two blues, laid like bricks.
	var tiles: Array[Array] = [[], []]
	var row: int = 0
	var z: float = -HALF.y + TILE.y * 0.5
	while z < HALF.y:
		var x: float = -HALF.x + TILE.x * 0.5
		var column: int = 0
		while x < MAT_EDGE_X:
			tiles[(row + column) % 2].append(Transform3D(Basis.IDENTITY, Vector3(x, 0.02, z)))
			x += TILE.x
			column += 1
		z += TILE.y
		row += 1
	for shade: int in 2:
		var multi: MultiMesh = MultiMesh.new()
		multi.transform_format = MultiMesh.TRANSFORM_3D
		var mesh: BoxMesh = BoxMesh.new()
		mesh.size = Vector3(TILE.x - 0.012, 0.04, TILE.y - 0.012)
		var vinyl: StandardMaterial3D = StandardMaterial3D.new()
		vinyl.albedo_color = MAT_COLORS[shade]
		vinyl.roughness = 0.75
		mesh.material = vinyl
		multi.mesh = mesh
		multi.instance_count = tiles[shade].size()
		for index: int in tiles[shade].size():
			multi.set_instance_transform(index, tiles[shade][index])
		var instance: MultiMeshInstance3D = MultiMeshInstance3D.new()
		instance.multimesh = multi
		add_child(instance)
	# No ring painted on the mats (operator 17/12/2026: "um circulo no meio pode tirar").
	_box(Vector3(0.1, 0.05, HALF.y * 2.0), Vector3(MAT_EDGE_X + 0.05, 0.025, 0), Color("#15181b"), 0.6)


func _pads() -> void:
	## Vinyl wall pads along the three walls that close the mats, in one draw call.
	var spots: Array[Transform3D] = []
	var x: float = -HALF.x + PAD_SIZE.x * 0.5
	while x + PAD_SIZE.x * 0.5 <= MAT_EDGE_X:
		spots.append(VenueProps.spot(Vector3(x, 0.8, -HALF.y + 0.04), 0.0))
		if x < PAD_FRONT_END_X:
			spots.append(VenueProps.spot(Vector3(x, 0.8, HALF.y - 0.04), 0.0))
		x += PAD_SIZE.x
	var z: float = -HALF.y + PAD_SIZE.x * 0.5
	while z + PAD_SIZE.x * 0.5 <= HALF.y:
		spots.append(VenueProps.spot(Vector3(-HALF.x + 0.04, 0.8, z), PI / 2.0))
		z += PAD_SIZE.x
	var multi: MultiMesh = MultiMesh.new()
	multi.transform_format = MultiMesh.TRANSFORM_3D
	var mesh: BoxMesh = BoxMesh.new()
	mesh.size = PAD_SIZE - Vector3(0.015, 0.0, 0.0)
	var vinyl: StandardMaterial3D = StandardMaterial3D.new()
	vinyl.albedo_color = PAD_COLOR
	vinyl.roughness = 0.45
	mesh.material = vinyl
	multi.mesh = mesh
	multi.instance_count = spots.size()
	for index: int in spots.size():
		multi.set_instance_transform(index, spots[index])
	var pads: MultiMeshInstance3D = MultiMeshInstance3D.new()
	pads.name = "WallPads"
	pads.multimesh = multi
	add_child(pads)


func arena_way() -> VenueWalkway:
	## The room's floor in the arena's coordinates (the ring's middle at the origin, the
	## top of the mats at Y = 0), for a VenueStroll there.
	var shift: Vector2 = Vector2(position.x, position.z)
	var out: VenueWalkway = VenueWalkway.new()
	out.floor_height = -MAT_TOP_M
	out.add_area(VenueWalkway.WARMUP, -HALF + Vector2(0.4, 0.4) + shift, HALF - Vector2(0.4, 0.4) + shift)
	out.add_level(Vector2(-HALF.x, -HALF.y) + shift, Vector2(MAT_EDGE_X, HALF.y) + shift, 0.0)
	for rect: Rect2 in way.blocked:
		out.blocked.append(Rect2(rect.position + shift, rect.size))
	return out


static func install(parent: Node3D, gym_id: String) -> DojoRoom:
	## The academy as the venue of a GrapplingArena: the ring's middle at the arena's
	## centre and the top of the mats on the physical floor (Y = 0).
	var room: DojoRoom = DojoRoom.new()
	room.name = "DojoRoom"
	room.standalone = false
	var path: String = CareerCatalog.gym_logo(gym_id)
	if not path.is_empty():
		room.logo = load(path)
	room.position = Vector3(-MAT_CENTER.x, -MAT_TOP_M, -MAT_CENTER.y)
	parent.add_child(room)
	return room


func _logo() -> void:
	var sign: Sprite3D = Sprite3D.new()
	sign.texture = logo
	sign.pixel_size = LOGO_HEIGHT_M / maxf(logo.get_height(), 1.0)
	sign.position = Vector3(MAT_CENTER.x, 2.4, -HALF.y + 0.02)
	sign.shaded = true
	add_child(sign)
