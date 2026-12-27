class_name IbjjfBackgroundBouts
extends Node3D
## Simulated bouts on the other IBJJF mats (operator 29/11/2026: "mais pessoas
## e lutas simuladas em outros tatames"). Each mat gets two generic CAF
## fighters (face_NN characters, random rash-guard colours) and a referee in
## black. The pair chains real moves of the game's route table
## (GrapplingRoutes.STATE_TRANSITIONS: paired A/B original clips), the fighter
## on top choosing at random, aligned like the arena does (PairedPoseAlignment
## on pelvis / spine / head); a submission is held a moment, then they restart
## standing. Prototype: background pairs ignore stamina and the bottom
## fighter's own routes, and pose at 30 Hz to save CPU on the operator's
## integrated GPU machine.
## Example: IbjjfBackgroundBouts.create(arena)

## MAT 07, MAT 09 (beside the main mat) and MAT 03, MAT 04 (behind it).
const MAT_CENTERS: Array[Vector2] = [
	Vector2(-10.0, 0.0), Vector2(10.0, 0.0), Vector2(0.0, -10.0), Vector2(10.0, -10.0)
]
const POSE_STEP_SEC: float = 1.0 / 30.0
const HOLD_IDLE_SEC: Vector2 = Vector2(1.2, 3.2)
const SUBMIT_HOLD_SEC: float = 3.5
const MAX_MOVES: int = 7
const MAT_RADIUS_M: float = 3.2
const BACKGROUND_LOD_BIAS: float = 0.35
const RASHGUARDS: Array[Color] = [
	Color("#1f2937"),
	Color("#7f1d1d"),
	Color("#1e3a8a"),
	Color("#065f46"),
	Color("#e5e7eb"),
	Color("#4c1d95"),
	Color("#9a3412"),
	Color("#111827"),
]
const ROUTES: Script = preload("res://arena/grappling_routes.gd")


class Pair:
	var center: Vector2
	var anchor: Node3D
	var rigs: Array[FighterRig] = []
	## Track ("A" / "B") each rig plays; A is on top on the ground.
	var tracks: PackedStringArray = PackedStringArray(["A", "B"])
	var state: String = "NEUTRAL"
	var pending: String = ""
	var wait: float = 0.0
	var moves: int = 0
	var referee: FighterRig
	var deferred_seconds: float = 0.0


## The mat this bout is called to, from the hall's default one (EventVenue.mat_center): the
## pair that would fight there fights on the default mat instead. EventVenue sets it around
## the venue's build.
# ponytail: a static, read once in create(); pass it down the three venue installs if a
# second hall is ever built at the same time.
static var in_play: Vector2 = Vector2.ZERO

var pairs: Array[Pair] = []
var mat_centers: Array[Vector2] = []
var adaptive_pose_rate: bool = false
## Everybody on the mats is in the gi (VenueStaff.gi_event when the hall was built).
var in_gi: bool = false
var _accumulator: float = 0.0
var _pose_phase: int = -1
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()


static func create(parent: Node3D, centers: Array[Vector2] = [], adaptive: bool = false) -> IbjjfBackgroundBouts:
	var bouts: IbjjfBackgroundBouts = IbjjfBackgroundBouts.new()
	bouts.name = "LutasFundo"
	var placed: Array[Vector2] = []
	for center: Vector2 in MAT_CENTERS if centers.is_empty() else centers:
		placed.append(Vector2.ZERO if not in_play.is_zero_approx() and center.is_equal_approx(in_play) else center)
	bouts.mat_centers = kept(placed, float(GraphicsQuality.knob("bouts")))
	bouts.adaptive_pose_rate = adaptive
	bouts.in_gi = VenueStaff.gi_event
	parent.add_child(bouts)
	return bouts


static func kept(centers: Array[Vector2], share: float) -> Array[Vector2]:
	## The share of the mats that keeps a bout, the ones nearest to the fight first
	## (OPTIONS → GRAPHICS, low). Example: kept(nine_centers, 0.34).size() -> 4
	if share >= 1.0:
		return centers
	var near: Array[Vector2] = centers.duplicate()
	near.sort_custom(func(a: Vector2, b: Vector2) -> bool: return (a - in_play).length_squared() < (b - in_play).length_squared())
	return near.slice(0, ceili(near.size() * share))


func _ready() -> void:
	_rng.seed = 2026
	for index: int in range(mat_centers.size()):
		pairs.append(_make_pair(mat_centers[index], index))
	ShadowBudget.stop_casting(self)
	simplify(self)


static func simplify(root: Node) -> int:
	## Background people are drawn cheaply (operator 29/11/2026: "as lutas que
	## rodam em background podem ter ... menor resolução"): light per vertex
	## instead of per pixel, no normal map, rim or subsurface, plain mipmaps and
	## coarser mesh LODs. Ten metres away the difference does not read; the
	## 12 rigs cost about 1 ms of GPU in a wide shot of the hall (Iris Xe).
	## Returns the number of materials replaced.
	var replaced: int = 0
	for node: Node in root.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		if mesh.name == HumanAssembler.LYCRA_NODE:
			mesh.queue_free()  # nobody sees under the shorts from ten metres
			continue
		mesh.lod_bias = BACKGROUND_LOD_BIAS
		var source: StandardMaterial3D = mesh.material_override as StandardMaterial3D
		if source != null:
			mesh.material_override = cheap_copy(source)
			replaced += 1
	return replaced


static func cheap_copy(source: StandardMaterial3D) -> StandardMaterial3D:
	var cheap: StandardMaterial3D = source.duplicate() as StandardMaterial3D
	cheap.shading_mode = BaseMaterial3D.SHADING_MODE_PER_VERTEX
	cheap.normal_enabled = false
	cheap.rim_enabled = false
	cheap.subsurf_scatter_enabled = false
	cheap.clearcoat_enabled = false
	cheap.next_pass = null  # the trunks' lining (CompressionShorts)
	cheap.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR_WITH_MIPMAPS
	return cheap


func _make_pair(center: Vector2, index: int) -> Pair:
	var pair: Pair = Pair.new()
	pair.center = center
	pair.anchor = Node3D.new()
	pair.anchor.name = "Par%d" % index
	add_child(pair.anchor)
	pair.anchor.position = Vector3(center.x, 0.0, center.y)
	pair.anchor.rotation.y = _rng.randf_range(-PI, PI)
	for side: int in range(2):
		var rig: FighterRig = FighterRig.new()
		rig.name = "Lutador%d" % side
		pair.anchor.add_child(rig)
		var face: String = "face_%02d" % ((index * 3 + side * 5) % CafProfile.FACE_COUNT)
		rig.setup(RASHGUARDS[(index * 2 + side) % RASHGUARDS.size()], face, clothes_of(index, side))
		# The rig's own library already holds every curated route clip (A and B):
		# no extra libraries or mirror aliases (each install cost more per rig,
		# 6.7 s for the hall's 12 rigs before, 29/11/2026).
		pair.rigs.append(rig)
	pair.rigs[0].clip_finished.connect(_on_clip_finished.bind(pair))
	pair.referee = _make_referee(center)
	_restart(pair)
	pair.wait = _rng.randf_range(0.0, 2.0)
	return pair


func clothes_of(index: int, side: int) -> Dictionary:
	## Two gis of different colours on each mat, nothing over the tints without the gi.
	return {HumanClothes.GI: GiWear.COLOURS[(index + side) % GiWear.COLOURS.size()]} if in_gi else {}


func _make_referee(center: Vector2) -> FighterRig:
	var rig: FighterRig = FighterRig.new()
	rig.name = "Arbitro"
	add_child(rig)
	rig.setup(Referee.TINT)
	HumanAssembler.dress(rig, HumanStaff.named(HumanStaff.official(BoutRules.named("ibjjf_open"), _rng.randi())))
	ExtraMotion.install(rig, Referee.LIBRARY_PATH)
	var spot: Vector2 = center + Vector2(2.2, 1.6)
	rig.position = Vector3(spot.x, 0.0, spot.y)
	rig.rotation.y = atan2(center.x - spot.x, center.y - spot.y)
	rig.crossfade_to(Referee.IDLE_CLIP, true, 0.0)
	return rig


func _restart(pair: Pair) -> void:
	pair.state = "NEUTRAL"
	pair.tracks = PackedStringArray(["A", "B"])
	pair.moves = 0
	pair.pending = ""
	pair.anchor.position = Vector3(pair.center.x, 0.0, pair.center.y)
	_play(pair, GrapplingArena.idle_clip("NEUTRAL", "AA000_00"), true, 0.3, false)
	pair.wait = _rng.randf_range(HOLD_IDLE_SEC.x, HOLD_IDLE_SEC.y)


func _process(delta: float) -> void:
	var pose_step: float = pose_step_sec(get_viewport().scaling_3d_scale if adaptive_pose_rate else 1.0)
	_accumulator += delta
	if _accumulator < pose_step:
		return
	var step: float = _accumulator
	_accumulator = 0.0
	var camera: Camera3D = get_viewport().get_camera_3d()
	var planes: Array[Plane] = []
	if camera != null and _pose_phase >= 0 and step < 2.0 * POSE_STEP_SEC:
		planes = camera.get_frustum()
	_pose_phase = (_pose_phase + 1) % 2
	for index: int in pairs.size():
		var pair: Pair = pairs[index]
		# Stagger the cheaper off-camera updates. Both athletes and the
		# referee keep the same clock and catch up together on a camera cut.
		if index % 2 == _pose_phase and pair.deferred_seconds == 0.0 and _outside_shot(pair, planes):
			pair.deferred_seconds = step
			continue
		_advance(pair, step + pair.deferred_seconds)
		pair.deferred_seconds = 0.0


func _outside_shot(pair: Pair, planes: Array[Plane]) -> bool:
	if planes.is_empty():
		return false
	var center: Vector3 = to_global(Vector3(pair.center.x, 1.0, pair.center.y))
	for plane: Plane in planes:
		# Leave room for outstretched limbs beyond the anchor's travel.
		if plane.distance_to(center) > MAT_RADIUS_M + 2.0:
			return true
	return false


static func pose_step_sec(render_scale: float) -> float:
	## Seconds between two poses of the background pairs, longer with the picture scaled
	## down (RenderBudget). Example: pose_step_sec(0.5) -> 4 / 30
	var pose_step: float = POSE_STEP_SEC
	# Never stopped: with the picture this small they stood frozen, or in the rest pose
	# when they had not been posed once (operator 18/12/2026: "todo mundo ficou
	# congelado", "todos os personagens ficam em A POSE"). RenderBudget lowers the scale
	# on late frames since that day, and nothing raises it in a stopped arena.
	if render_scale <= 0.62:
		pose_step *= 4.0
	elif render_scale <= 0.75:
		pose_step *= 2.0
	return pose_step


func _advance(pair: Pair, step: float) -> void:
	for rig: FighterRig in pair.rigs:
		rig.advance_pose(step)
	pair.referee.advance_pose(step)
	if not pair.pending.is_empty():
		return  # the move is playing; _on_clip_finished lands it
	pair.wait -= step
	if pair.wait > 0.0:
		return
	if pair.state.begins_with("SUBMIT_") or pair.moves >= MAX_MOVES:
		_restart(pair)
		return
	_next_move(pair)


func _next_move(pair: Pair) -> void:
	var options: Dictionary = ROUTES.STATE_TRANSITIONS.get(pair.state, {})
	var slots: Array = options.keys()
	slots.shuffle()
	for slot: Variant in slots:
		var entry: Dictionary = options[slot]
		if _start(pair, entry):
			return
	_restart(pair)


func _start(pair: Pair, entry: Dictionary) -> bool:
	## The fighter on track A acts; the entry's tracks are relative to the actor.
	var clip: String = str(entry.get("clip", ""))
	var next_state: String = str(entry.get("next", pair.state))
	if clip.is_empty() or GrapplingArena.idle_clip(next_state).is_empty():
		return false
	var actor: int = 0 if pair.tracks[0] == "A" else 1
	var actor_track: String = str(entry.get("blue", "A"))
	var clip_tracks: PackedStringArray = PackedStringArray(["", ""])
	clip_tracks[actor] = actor_track
	clip_tracks[1 - actor] = _other(actor_track)
	if not _has_pair(pair, clip, clip_tracks):
		return false
	var then_track: String = str(entry.get("then", "A"))
	pair.tracks[actor] = then_track
	pair.tracks[1 - actor] = _other(then_track)
	pair.pending = next_state
	pair.moves += 1
	_play_tracks(pair, clip, clip_tracks, false, 0.2)
	return true


func _on_clip_finished(_clip: String, pair: Pair) -> void:
	if not pair.pending.is_empty():
		_arrive(pair)


func _arrive(pair: Pair) -> void:
	pair.state = pair.pending
	pair.pending = ""
	var idle: String = GrapplingArena.idle_clip(pair.state)
	if not _has_pair(pair, idle, pair.tracks):
		_restart(pair)
		return
	_play_tracks(pair, idle, pair.tracks, true, 0.15)
	var ground: bool = pair.state.begins_with("GROUND_") or pair.state.begins_with("SUBMIT_")
	pair.referee.crossfade_to(Referee.WATCH_CLIP if ground else Referee.IDLE_CLIP, true, 0.4)
	pair.wait = (
		SUBMIT_HOLD_SEC
		if pair.state.begins_with("SUBMIT_")
		else _rng.randf_range(HOLD_IDLE_SEC.x, HOLD_IDLE_SEC.y)
	)


func _play(pair: Pair, clip: String, looped: bool, blend: float, align: bool) -> void:
	if _has_pair(pair, clip, pair.tracks):
		_play_tracks(pair, clip, pair.tracks, looped, blend, align)


func _play_tracks(
	pair: Pair,
	clip: String,
	tracks: PackedStringArray,
	looped: bool,
	blend: float,
	align: bool = true
) -> void:
	## Like GrapplingArena._play_paired_aligned: pose the new clip's start, fit it
	## onto the current landmarks, then blend from the old world pose.
	var before: PackedVector3Array = _landmarks(pair)
	var old_poses: Array = [pair.rigs[0].snapshot_world_pose(), pair.rigs[1].snapshot_world_pose()]
	for side: int in range(2):
		pair.rigs[side].pose_clip_at(clip + "_" + tracks[side], looped, 0.0)
	if align:
		_align(pair, before)
	for side: int in range(2):
		pair.rigs[side].crossfade_to(clip + "_" + tracks[side], looped, 0.0)
		pair.rigs[side].blend_from_world(old_poses[side], blend)


func _align(pair: Pair, before: PackedVector3Array) -> void:
	## Keep the pair where it was, inside the mat.
	var fitted: Transform3D = PairedPoseAlignment.fit(_landmarks(pair), before)
	pair.anchor.global_transform = fitted * pair.anchor.global_transform
	var offset: Vector2 = Vector2(pair.anchor.position.x, pair.anchor.position.z) - pair.center
	if offset.length() > MAT_RADIUS_M:
		offset = offset.normalized() * MAT_RADIUS_M
	pair.anchor.position = Vector3(pair.center.x + offset.x, 0.0, pair.center.y + offset.y)


func _landmarks(pair: Pair) -> PackedVector3Array:
	var points: PackedVector3Array = PackedVector3Array()
	for rig: FighterRig in pair.rigs:
		for bone: String in ["Bip Pelvis", "Bip Spine1", "Bip Head"]:
			points.append(rig.get_bone_world_position(bone))
	return points


static func _has_pair(pair: Pair, clip: String, tracks: PackedStringArray) -> bool:
	return (
		pair.rigs[0].has_clip(clip + "_" + tracks[0])
		and pair.rigs[1].has_clip(clip + "_" + tracks[1])
	)


static func _other(track: String) -> String:
	return "B" if track == "A" else "A"
