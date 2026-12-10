class_name CornerCoaches
extends Node3D
## Coaches in the corner chairs of the mats nearest the bout (operator,
## 09/12/2026: the crowd models in those chairs cheered like fans, "tá
## estranho"). Each coach is one of the six models generated on Tripo from
## the operator's A-pose images (assets/venues/tripo/coaches, rigged to the
## CAF skeleton by tools/blender/rig_referee.py; the CAF cornerman of
## CornerTeam if a model is missing), animated with Mixamo clips retargeted
## to the CAF skeleton (MixamoMotion): seated (a calm frame of Sitting Angry), now and then
## yelling or protesting during the bout; at the end the winner's coaches
## get up into the Happy Idle.
## Example: CornerCoaches.create(arena)

## Chair name prefixes of coaches (ADCC corners, IBJJF technical seats,
## ringside team seats); Crowd leaves them to this node.
const SEAT_PREFIXES: PackedStringArray = ["AssentoFixoCorner", "AssentoFixoTecnico", "AssentoFixoEquipe"]
## Only the chairs nearest the bout get a full rig (one is ~170 bones).
const MAX_COACHES: int = 6
const MODELS: PackedStringArray = ["coach_1", "coach_2", "coach_3", "coach_4", "coach_5", "coach_6"]
const SIT_CLIP: String = "MX_SIT"
const SHOUTS: PackedStringArray = ["MX_SIT_YELL", "MX_SIT_ANGRY"]
const CHEER_CLIP: String = "MX_HAPPY_IDLE"
const SHOUT_EVERY_SEC: Vector2 = Vector2(3.0, 9.0)
## Seated with the elbows out in Sitting Yell a coach is ~0.8 m wide; chairs
## closer than this let neighbours pass through each other.
const MIN_SPACING_M: float = 1.1
const SEAT_THICKNESS_M: float = 0.09
const PELVIS_ABOVE_SEAT_M: float = 0.1


class Coach:
	var rig: FighterRig
	var blue: bool = false
	var next_shout: float = 0.0


var arena: GrapplingArena
var coaches: Array[Coach] = []
var _was_finished: bool = false
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()


static func create(owner_arena: GrapplingArena) -> CornerCoaches:
	var node: CornerCoaches = CornerCoaches.new()
	node.name = "CornerCoaches"
	node.arena = owner_arena
	owner_arena.add_child(node)
	return node


static func is_coach_seat(seat: Node) -> bool:
	for prefix: String in SEAT_PREFIXES:
		if String(seat.name).begins_with(prefix):
			return true
	return false


static func nearest_seats(root: Node, count: int) -> Array[Node3D]:
	## Coach chairs sorted by distance to the mat in play (the origin),
	## skipping any closer than MIN_SPACING_M to a nearer one.
	var found: Array[Node3D] = []
	for seat: Node3D in Crowd.seats(root):
		if is_coach_seat(seat):
			found.append(seat)
	found.sort_custom(func(a: Node3D, b: Node3D) -> bool: return a.global_position.length() < b.global_position.length())
	var picked: Array[Node3D] = []
	for seat: Node3D in found:
		if picked.size() < count and not picked.any(func(other: Node3D) -> bool: return other.global_position.distance_to(seat.global_position) < MIN_SPACING_M):
			picked.append(seat)
	return picked


func _ready() -> void:
	_rng.seed = 909
	for seat: Node3D in nearest_seats(arena, MAX_COACHES):
		coaches.append(_seat_coach(seat, coaches.size()))


func _seat_coach(seat: Node3D, index: int) -> Coach:
	var coach: Coach = Coach.new()
	var to_mat: Vector2 = (seat.get_meta("face", Vector2.ZERO) as Vector2) - Vector2(seat.global_position.x, seat.global_position.z)
	coach.blue = Vector2(seat.global_position.x, seat.global_position.z).dot(_blue_side()) > 0.0
	coach.rig = FighterRig.new()
	coach.rig.name = "Coach"
	add_child(coach.rig)
	var shirt: Color = CornerTeam.BLUE_SHIRT if coach.blue else CornerTeam.RED_SHIRT
	coach.rig.setup(shirt)
	if not dress_model(coach.rig, MODELS[index % MODELS.size()]):
		_dress_cornerman(coach.rig, shirt, index)
	MixamoMotion.install(coach.rig)
	coach.rig.play_clip(SIT_CLIP, true, 0.0)
	coach.rig.advance_pose(0.0)
	_sit(coach.rig, seat, to_mat)
	coach.next_shout = _rng.randf_range(SHOUT_EVERY_SEC.x, SHOUT_EVERY_SEC.y)
	return coach


static func model_path(model: String) -> String:
	return TripoVenueModel.ROOT + "coaches/" + model + ".glb"


static func dress_model(rig: FighterRig, model: String) -> bool:
	## Swaps the rig's CAF meshes for the generated coach.
	## Example: dress_model(rig, "coach_4") -> true
	var old_meshes: Array[Node] = rig.get_node("ModelRoot").find_children("*", "MeshInstance3D", true, false)
	if CafCharacter.attach_extra(rig, model_path(model), null, false) == 0:
		return false
	for node: Node in old_meshes:
		node.free()
	return true


static func _dress_cornerman(rig: FighterRig, shirt: Color, index: int) -> void:
	var black: Color = Color(0.05, 0.05, 0.06)
	var colors: Dictionary = {"shirt": shirt, "trunks": black, "trousers": black, "socks": black}
	if CafCharacter.dress(rig, CornerTeam.CHARACTERS[index % CornerTeam.CHARACTERS.size()], colors) == 0:
		RefereeOutfit.apply(rig, shirt, CornerTeam.SKIN_TONES[index % CornerTeam.SKIN_TONES.size()])


func _blue_side() -> Vector2:
	## Blue's half of the hall, from where he stands at the start.
	var blue: Vector3 = arena.fighter_a.get_bip_world_position()
	var side: Vector2 = Vector2(blue.x, blue.z)
	return side.normalized() if side.length() > 0.1 else Vector2(-1, 0)


static func _sit(rig: FighterRig, seat: Node3D, to_mat: Vector2) -> void:
	## Facing the mat, pelvis just above the cushion centre.
	rig.global_rotation = Vector3(0, atan2(to_mat.x, to_mat.y), 0)
	var top: Vector3 = seat.global_position + Vector3.UP * SEAT_THICKNESS_M * 0.5
	var pelvis: Vector3 = rig.get_pelvis_world_position()
	rig.global_position += top + Vector3.UP * PELVIS_ABOVE_SEAT_M - pelvis


func _physics_process(delta: float) -> void:
	if arena == null:
		return
	var finished: bool = arena.bout_finished
	if finished and not _was_finished:
		_react()
	_was_finished = finished
	for coach: Coach in coaches:
		if not finished:
			_coach_bout(coach, delta)
		coach.rig.advance_pose(delta)


func _coach_bout(coach: Coach, delta: float) -> void:
	## Seated; a shout now and then, back to sitting when it ends.
	var clip: String = coach.rig.current_clip()
	if clip in SHOUTS and coach.rig.current_position() >= coach.rig.anim_player.current_animation_length - 0.05:
		coach.rig.play_clip(SIT_CLIP, true, 0.3)
	coach.next_shout -= delta
	if coach.next_shout > 0.0 or clip in SHOUTS:
		return
	coach.rig.play_clip(SHOUTS[_rng.randi_range(0, SHOUTS.size() - 1)], false, 0.3)
	coach.next_shout = _rng.randf_range(SHOUT_EVERY_SEC.x, SHOUT_EVERY_SEC.y)


func _react() -> void:
	## The winner's coaches get up and celebrate; the others stay seated.
	var draw: bool = arena.finish_method == "draw"
	for coach: Coach in coaches:
		var won: bool = not draw and coach.blue != arena.winner_red
		coach.rig.play_clip(CHEER_CLIP if won else SIT_CLIP, true, 0.6)
