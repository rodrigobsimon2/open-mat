class_name CornerTeam
extends Node3D
## Each fighter's corner (coach, second and cutman) standing on the studio
## floor right behind the bowl rim on their fighter's side, leaning on the
## edge (chest-high), as at UFC BJJ where the teams coach from the Bowl's edge.
## Prototype (no original corner crew exists for this venue): the fighter
## mesh dressed by RefereeOutfit in the corner's T-shirt and black trousers,
## animated with original clips: referee JA000 (standing) and JA020 (bent
## forward over the edge) during the bout; at the end the winner's corner celebrates with the
## in-place JB05x celebrations and the loser's corner settles (JB000).
## Example: CornerTeam.create(arena)

const CHARACTERS: PackedStringArray = ["corner_a", "corner_b"]
const MEMBERS: int = 3
## Standing spot (apothem, m): on the outer floor, just behind the rim.
const RIM_APOTHEM_M: float = BowlGeometry.HALF_WIDTH_M + 0.3
## They stand on a low step so the rim (1.43 m above the studio floor) meets
## their chest and they can lean on it.
const STEP_M: float = 0.3
const SPACING_RAD: float = 0.16
const REST_APOTHEM_M: float = BowlGeometry.CENTER_APOTHEM_M - 0.75
const STAND_CLIP: String = "JA000_00_A"
const CROUCH_CLIP: String = "JA020_00_A"
const SETTLE_CLIP: String = "JB000_00_A"
## Celebrations that stay in place (travel < 0.5 m, BoutCeremony.CELEBRATION_TRAVEL).
const CELEBRATIONS: PackedStringArray = ["JB050_00_A", "JB050_01_A", "JB051_00_A", "JB052_00_A"]
const SKIN_TONES: Array[Color] = [
	Color(0.82, 0.64, 0.52), Color(0.62, 0.44, 0.32), Color(0.45, 0.30, 0.21)
]
const RED_SHIRT: Color = Color(0.72, 0.10, 0.14)
const BLUE_SHIRT: Color = Color(0.10, 0.22, 0.62)


class Member:
	var rig: FighterRig
	var crouched: bool = false


var arena: GrapplingArena
var red_members: Array[Member] = []
var blue_members: Array[Member] = []
var blue_direction: Vector2 = Vector2(-1.0, 0.0)
var _was_finished: bool = false
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()


static func create(owner_arena: GrapplingArena) -> CornerTeam:
	var corners: CornerTeam = CornerTeam.new()
	corners.name = "Corners"
	corners.arena = owner_arena
	owner_arena.add_child(corners)
	return corners


static func rim_spot(direction: Vector2, offset_rad: float) -> Vector2:
	## Point on the rim along `direction` rotated by offset_rad.
	var along: Vector2 = direction.normalized().rotated(offset_rad)
	var reach: float = BowlGeometry.apothem_distance(along)  # apothem of a unit step
	return along * (RIM_APOTHEM_M / maxf(reach, 0.01))


func _ready() -> void:
	_rng.seed = 7
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		ExtraMotion.install(rig, Referee.LIBRARY_PATH)
	var blue: Vector3 = arena.fighter_a.get_bip_world_position()
	var red: Vector3 = arena.fighter_b.get_bip_world_position()
	var axis: Vector2 = Vector2(blue.x - red.x, blue.z - red.z)
	if axis.length() < 0.1:
		axis = Vector2(-1.0, 0.0)
	blue_direction = axis.normalized()
	blue_members = _team(blue_direction, BLUE_SHIRT)
	red_members = _team(-blue_direction, RED_SHIRT)


func send_fighters_to_corners() -> void:
	## Between rounds (REST): each fighter faces his corner team while the referee waits at centre.
	if arena == null or arena.fighter_a == null or arena.fighter_b == null:
		return
	arena.grapple_anchor.global_transform = Transform3D.IDENTITY
	var blue_spot: Vector2 = blue_direction * REST_APOTHEM_M
	var red_spot: Vector2 = -blue_direction * REST_APOTHEM_M
	_place_resting_fighter(arena.fighter_a, blue_spot, blue_direction)
	_place_resting_fighter(arena.fighter_b, red_spot, -blue_direction)
	var referee: Referee = arena.get_node_or_null("Referee") as Referee
	if referee != null:
		referee.stand_at(Vector2.ZERO)


static func _place_resting_fighter(rig: FighterRig, spot: Vector2, facing: Vector2) -> void:
	rig.global_transform = Transform3D(
		Basis(Vector3.UP, atan2(facing.x, facing.y)), Vector3(spot.x, 0.0, spot.y)
	)
	rig.crossfade_to(STAND_CLIP, true, 0.0)
	rig.pose_blend.duration = 0.0
	rig.advance_pose(0.0)
	var bip: Vector3 = rig.get_bip_world_position()
	rig.global_position += Vector3(spot.x - bip.x, 0.0, spot.y - bip.z)


func _team(direction: Vector2, shirt: Color) -> Array[Member]:
	var team: Array[Member] = []
	for index: int in range(MEMBERS):
		var member: Member = Member.new()
		var spot: Vector2 = rim_spot(direction, (index - (MEMBERS - 1) * 0.5) * SPACING_RAD)
		member.rig = FighterRig.new()
		member.rig.name = "Cornerman"
		add_child(member.rig)
		member.rig.setup(shirt)
		var skin: Color = SKIN_TONES[_rng.randi_range(0, SKIN_TONES.size() - 1)]
		# Original cornermen (chara/900, 905 .prm) built from CAF parts, with their own
		# composed face/skin; black trousers and socks like the referee.
		var black: Color = Color(0.05, 0.05, 0.06)
		var colors: Dictionary = {"shirt": shirt, "trunks": black, "trousers": black, "socks": black}
		if CafCharacter.dress(member.rig, CHARACTERS[index % CHARACTERS.size()], colors) == 0:
			RefereeOutfit.apply(member.rig, shirt, skin)
		ExtraMotion.install(member.rig, Referee.LIBRARY_PATH)
		ExtraMotion.install(member.rig, BoutCeremony.LIBRARY_PATH)
		member.rig.global_position = Vector3(spot.x, BowlGeometry.OUTER_FLOOR_Y_M + STEP_M, spot.y)
		member.rig.rotation.y = atan2(-spot.x, -spot.y)  # rig forward +Z faces the centre
		_add_step(spot)
		member.crouched = index == 1  # the cutman bends over the edge
		team.append(member)
		_idle(member)
		member.rig.anim_player.seek(_rng.randf() * 2.0, true)
	return team


func _add_step(spot: Vector2) -> void:
	var step: MeshInstance3D = MeshInstance3D.new()
	var box: BoxMesh = BoxMesh.new()
	box.size = Vector3(0.7, STEP_M, 0.55)
	step.mesh = box
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_color = Color("#191b23")
	step.material_override = material
	add_child(step)
	step.global_position = Vector3(spot.x, BowlGeometry.OUTER_FLOOR_Y_M + STEP_M * 0.5, spot.y)
	step.rotation.y = atan2(-spot.x, -spot.y)


func _idle(member: Member) -> void:
	member.rig.play_clip(CROUCH_CLIP if member.crouched else STAND_CLIP, true, 0.3)


func _physics_process(delta: float) -> void:
	if arena == null:
		return
	var finished: bool = arena.bout_finished
	if finished and not _was_finished:
		_react()
	elif not finished and _was_finished:
		for member: Member in red_members + blue_members:
			_idle(member)
	_was_finished = finished
	for member: Member in red_members + blue_members:
		member.rig.advance_pose(delta)


func _react() -> void:
	## Winner's corner celebrates; a draw or the losing corner settles.
	var draw: bool = arena.finish_method == "draw"
	var winners: Array[Member] = red_members if arena.winner_red else blue_members
	for member: Member in red_members + blue_members:
		if not draw and member in winners:
			member.rig.play_clip(
				CELEBRATIONS[_rng.randi_range(0, CELEBRATIONS.size() - 1)], false, 0.3
			)
		else:
			member.rig.play_clip(SETTLE_CLIP, false, 0.3)
