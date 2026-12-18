class_name TrainingRoom
extends Node3D
## A closed room of the career built in code (floor, walls, ceiling, lights) and
## furnished from VenueProps (operator 16/12/2026: "as duas gyms tem que ter o máximo de
## detalhismo, tem que ficar pratica e bonita"). GymRoom and DojoRoom say what stands
## where; the walkway keeps the athlete off every footprint.
## Example: var room: TrainingRoom = GymRoom.new(); add_child(room); room.way.contains(point)

const WALL_HEIGHT_M: float = 4.2
const WALL_COLOR: Color = Color("#3a3f44")
## The creme of the referee's table (DESIGN.md), as the line along the walls.
const ACCENT: Color = Color("#e8dcc0")
const LAMP_COLOR: Color = Color("#fff3df")

var way: VenueWalkway = VenueWalkway.new()
var staff: VenueStaff
## Where a camera may be: inside the walls (VenueStroll.camera_room).
var inside: Rect2
## False inside a GrapplingArena, which brings its own sky and key light.
var standalone: bool = true


func raise(half: Vector2, floor_color: Color, start: Vector2) -> void:
	## The shell of a room of 2 × `half` metres and its walkable floor.
	_box(Vector3(half.x * 2.0, 0.2, half.y * 2.0), Vector3(0, -0.1, 0), floor_color, 0.85)
	_box(Vector3(half.x * 2.0, 0.2, half.y * 2.0), Vector3(0, WALL_HEIGHT_M + 0.1, 0), WALL_COLOR.darkened(0.45), 1.0)
	for side: float in [-1.0, 1.0]:
		_wall(Vector3(half.x * 2.0, 0.2, 0.0), Vector3(0, 0, side * (half.y + 0.1)))
		_wall(Vector3(0.2, 0.0, half.y * 2.0), Vector3(side * (half.x + 0.1), 0, 0))
	way.floor_height = 0.0
	inside = Rect2(-half, half * 2.0).grow(-0.3)
	way.add_area(VenueWalkway.WARMUP, -half + Vector2(0.4, 0.4), half - Vector2(0.4, 0.4))
	way.warmup_start = start
	way.warmup_facing = Vector2(0, -1)
	if standalone:
		_environment()


func _wall(run: Vector3, at: Vector3) -> void:
	## One wall with its dark wainscot, the accent line and the skirting.
	var along_x: bool = run.x > run.z
	var thick: Vector3 = Vector3(run.x, 0.0, 0.2) if along_x else Vector3(0.2, 0.0, run.z)
	var inward: Vector3 = -Vector3(at.x, 0, at.z).normalized() * 0.11
	_box(thick + Vector3.UP * WALL_HEIGHT_M, at + Vector3.UP * WALL_HEIGHT_M * 0.5, WALL_COLOR, 0.9)
	var face: Vector3 = Vector3(run.x, 0.0, 0.02) if along_x else Vector3(0.02, 0.0, run.z)
	_box(face + Vector3.UP * 1.1, at + inward + Vector3.UP * 0.55, WALL_COLOR.darkened(0.35), 0.8)
	_box(face + Vector3.UP * 0.04, at + inward * 1.05 + Vector3.UP * 1.12, ACCENT, 0.6)
	_box(face + Vector3.UP * 0.12, at + inward * 1.1 + Vector3.UP * 0.06, Color("#0e1012"), 0.7)


func furnish(rows: Array) -> void:
	## [asset, where, yaw] rows of VenueProps; each one on the floor blocks its footprint.
	for row: Array in rows:
		VenueProps.put(self, row[0], row[1], row[2])
		if (row[1] as Vector3).y < 0.5:
			way.blocked.append(footprint(row[0], row[1], row[2]))


func people(rows: Array) -> void:
	## [person of HumanStaff, x, z, facing x, facing z, clip]: who trains around him.
	staff = VenueStaff.create(self)
	for row: Array in rows:
		staff.post(row[0], Vector3(row[1], 0.0, row[2]), Vector2(row[3], row[4]), "", row[5])
		way.blocked.append(Rect2(Vector2(row[1], row[2]) - Vector2(0.6, 0.6), Vector2(1.2, 1.2)))


func lamps(spots: Array[Vector2], energy: float, shadow_at: int) -> void:
	## High-bay lamps hanging over `spots`; only the one of `shadow_at` casts shadow.
	for index: int in spots.size():
		var at: Vector3 = Vector3(spots[index].x, WALL_HEIGHT_M - 1.0, spots[index].y)
		VenueProps.put(self, "highbay-light", at, 0.0, Vector3(0.6, 0.6, 0.6))
		var lamp: OmniLight3D = OmniLight3D.new()
		lamp.position = at + Vector3.DOWN * 0.15
		lamp.omni_range = 9.5
		lamp.light_energy = energy
		lamp.light_color = LAMP_COLOR
		lamp.shadow_enabled = index == shadow_at
		add_child(lamp)


static func footprint(asset: String, at: Vector3, yaw: float) -> Rect2:
	## The floor a prop takes. Example: footprint("team-bench", Vector3(2, 0, 3), PI)
	var size: Vector3 = VenueProps.size(asset)
	var turned: bool = absf(sin(yaw)) > 0.7
	var half: Vector2 = Vector2(size.z if turned else size.x, size.x if turned else size.z) * 0.5
	return Rect2(Vector2(at.x, at.z) - half, half * 2.0)


func _box(size: Vector3, at: Vector3, color: Color, roughness: float) -> MeshInstance3D:
	var mesh: BoxMesh = BoxMesh.new()
	mesh.size = size
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_color = color
	material.roughness = roughness
	mesh.material = material
	var instance: MeshInstance3D = MeshInstance3D.new()
	instance.mesh = mesh
	instance.position = at
	# Nothing of the shell shades the room: the lamps hang inside it.
	instance.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
	add_child(instance)
	return instance


func _environment() -> void:
	var world: WorldEnvironment = WorldEnvironment.new()
	var environment: Environment = Environment.new()
	environment.background_mode = Environment.BG_COLOR
	environment.background_color = Color("#0b0d0f")
	environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.ambient_light_color = Color("#aeb6bd")
	environment.ambient_light_energy = 0.5
	environment.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	FullQualityLook.apply_environment(environment)
	world.environment = environment
	add_child(world)
