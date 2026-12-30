extends SceneTree
## Turns the original's cutscenes, read by tools/pms_scene, into the shots of the game (CutsceneShot):
## a clip for each person of the scene, the camera, and where the referee's hands hold a wrist.
## The face bones are left out: the base human has none.
## Usage: tools/pms_scene/target/release/pms_scene export analysis/cache/cutscenes/all.json <scene>…
##   godot --headless --path godot -s tools/build_cutscenes.gd -- <json> [scene…]
## The scenes the game plays are PostBoutScenes.all().

const ROOT_BONE: String = "Bip"
## The bone above it, which the bout's clips turn for the second fighter: here it is at rest.
const BASE_BONE: String = "null"
const REFEREE: int = 2
const SIDES: PackedStringArray = ["L", "R"]
## The people kept: the two fighters, the referee and the one who brings the belt; not the corner men
## nor the announcer.
const PEOPLE: PackedInt32Array = [0, 1, 2, 12]
## A hand this near a wrist holds it, and lets go of it by the second distance, from bone to bone
## (calibration: seen on the frames, a hold is 6 to 20 cm).
const HELD_M: float = 0.22
const FREE_M: float = 0.36
## A hold comes and goes over this many frames, and a shorter touch than this is no hold.
const EASE_FRAMES: int = 5
const SHORTEST_HOLD: int = 12


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	var parsed: Variant = (
		JSON.parse_string(FileAccess.get_file_as_string(args[0])) if args.size() else null
	)
	if not parsed is Dictionary:
		push_error("build_cutscenes: %s; expected the JSON of tools/pms_scene export" % [args])
		quit(1)
		return
	var wanted: Array = Array(args.slice(1)).map(func(id: String) -> int: return int(id))
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	DirAccess.make_dir_recursive_absolute(CutsceneShot.FOLDER)
	var failed: int = 0
	for scene: Dictionary in parsed["scenes"]:
		if wanted.is_empty() or int(scene["scene"]) in wanted:
			var shot: CutsceneShot = shot_of(scene, rig)
			failed += int(
				(
					ResourceSaver.save(
						shot, CutsceneShot.path_of(shot.scene), ResourceSaver.FLAG_COMPRESS
					)
					!= OK
				)
			)
	print("build_cutscenes: %d scenes, %d failed" % [parsed["scenes"].size(), failed])
	quit(1 if failed else 0)


static func shot_of(scene: Dictionary, rig: FighterRig) -> CutsceneShot:
	var shot: CutsceneShot = CutsceneShot.new()
	shot.scene = int(scene["scene"])
	shot.clips = library_of([scene], rig.skeleton)
	var camera: Dictionary = scene["camera"]
	for frame: int in int(scene["frames"]):
		shot.positions.append(point_at(camera["position"], frame))
		shot.targets.append(point_at(camera["target"], frame))
		shot.lenses.append(rad_to_deg(float(_around(camera["lens"], frame)[0][1][2])))
	if shot.has_cast(REFEREE):
		shot.grips = _grips(shot, rig)
	return shot


static func library_of(scenes: Array, skeleton: Skeleton3D) -> AnimationLibrary:
	var bones: Dictionary[int, String] = {}
	for index: int in skeleton.get_bone_count():
		var bone: String = skeleton.get_bone_name(index)
		if bone.begins_with(ROOT_BONE):
			bones[bone_hash(bone)] = bone
	var library: AnimationLibrary = AnimationLibrary.new()
	for scene: Dictionary in scenes:
		for cast: Dictionary in scene["casts"]:
			if int(cast["cast"]) not in PEOPLE:
				continue
			var clip: Animation = _clip(
				cast, float(scene["frames"]) / CutsceneShot.FPS, bones, skeleton
			)
			library.add_animation(
				CutsceneShot.clip_name(int(scene["scene"]), int(cast["cast"])), clip
			)
	return library


static func bone_hash(bone: String) -> int:
	## The name of a bone in the original's tracks. Example: bone_hash("Bip Pelvis") -> 0x347D3654
	var value: int = 0
	for byte: int in bone.to_ascii_buffer():
		value = (((value << 7) | (value >> 25)) & 0xFFFFFFFF) ^ byte
	return value


static func _clip(
	cast: Dictionary, length: float, bones: Dictionary[int, String], skeleton: Skeleton3D
) -> Animation:
	var clip: Animation = Animation.new()
	clip.length = length
	_add_base(clip, skeleton)
	for track: Dictionary in cast["bones"]:
		var bone: String = bones.get(int(track["bone"]), "")
		if bone.is_empty():
			continue
		var rest: Vector3 = skeleton.get_bone_rest(skeleton.find_bone(bone)).origin
		if bone == ROOT_BONE:
			_add_root(clip, cast, track, rest)
			continue
		if not (track["positions"] as Array).is_empty():
			var moves: int = _track(clip, Animation.TYPE_POSITION_3D, bone)
			for key: Array in track["positions"]:
				clip.position_track_insert_key(
					moves, float(key[0]) / CutsceneShot.FPS, rest + _point(key)
				)
		if not (track["rotations"] as Array).is_empty():
			var turns: int = _track(clip, Animation.TYPE_ROTATION_3D, bone)
			for key: Array in track["rotations"]:
				clip.rotation_track_insert_key(turns, float(key[0]) / CutsceneShot.FPS, _turn(key))
	return clip


static func _add_base(clip: Animation, skeleton: Skeleton3D) -> void:
	var rest: Transform3D = skeleton.get_bone_rest(skeleton.find_bone(BASE_BONE))
	clip.position_track_insert_key(
		_track(clip, Animation.TYPE_POSITION_3D, BASE_BONE), 0.0, rest.origin
	)
	clip.rotation_track_insert_key(
		_track(clip, Animation.TYPE_ROTATION_3D, BASE_BONE),
		0.0,
		rest.basis.get_rotation_quaternion()
	)


static func _add_root(clip: Animation, cast: Dictionary, track: Dictionary, rest: Vector3) -> void:
	## Where the scene puts the person goes into the root, so the clip stands in the arena by itself.
	var moves: int = _track(clip, Animation.TYPE_POSITION_3D, ROOT_BONE)
	var turns: int = _track(clip, Animation.TYPE_ROTATION_3D, ROOT_BONE)
	for frame: int in roundi(clip.length * CutsceneShot.FPS) + 1:
		var stands: Transform3D = Transform3D(
			Basis(turn_at(cast["turn"], frame)), point_at(cast["at"], frame)
		)
		var body: Transform3D = Transform3D(
			Basis(turn_at(track["rotations"], frame)), rest + point_at(track["positions"], frame)
		)
		var world: Transform3D = stands * body
		clip.position_track_insert_key(moves, frame / CutsceneShot.FPS, world.origin)
		clip.rotation_track_insert_key(
			turns, frame / CutsceneShot.FPS, world.basis.get_rotation_quaternion()
		)


static func _track(clip: Animation, type: Animation.TrackType, bone: String) -> int:
	var index: int = clip.add_track(type)
	clip.track_set_path(index, NodePath("Skeleton3D:" + bone))
	return index


static func _grips(shot: CutsceneShot, rig: FighterRig) -> Array[Dictionary]:
	## Every pair of a referee's hand and a wrist that comes to a hold somewhere in the shot.
	var hands: Dictionary[int, Dictionary] = {}
	for cast: int in REFEREE + 1:
		if shot.has_cast(cast):
			hands[cast] = _wrists(shot, cast, rig)
	var found: Array[Dictionary] = []
	for hand: String in SIDES:
		for cast: int in 2:
			for side: String in SIDES if hands.has(cast) else PackedStringArray():
				var grip: Dictionary = _grip(hands[REFEREE][hand], hands[cast][side])
				if not grip.is_empty():
					grip.merge({"hand": hand, "cast": cast, "side": side})
					found.append(grip)
	return found


static func _wrists(shot: CutsceneShot, cast: int, rig: FighterRig) -> Dictionary:
	## Where both hands of a person are, frame by frame.
	var library: AnimationLibrary = rig.anim_player.get_animation_library("")
	library.add_animation(shot.clip(cast), shot.clips.get_animation(shot.clip(cast)))
	var wrists: Dictionary = {"L": PackedVector3Array(), "R": PackedVector3Array()}
	for frame: int in shot.positions.size():
		rig.pose_clip_at(shot.clip(cast), false, frame / CutsceneShot.FPS)
		for side: String in SIDES:
			wrists[side].append(rig.get_bone_world_position("Bip %s Hand" % side))
	library.remove_animation(shot.clip(cast))
	return wrists


static func _grip(hand: PackedVector3Array, wrist: PackedVector3Array) -> Dictionary:
	var holds: PackedFloat32Array = []
	for frame: int in hand.size():
		holds.append(1.0 - smoothstep(HELD_M, FREE_M, hand[frame].distance_to(wrist[frame])))
	var firm: int = Array(holds).count(1.0)
	return {"holds": _eased(holds)} if firm >= SHORTEST_HOLD else {}


static func _eased(holds: PackedFloat32Array) -> PackedFloat32Array:
	## The mean of the frames around each: a grip that slides a little is not let go.
	var eased: PackedFloat32Array = []
	for frame: int in holds.size():
		var near: PackedFloat32Array = holds.slice(
			maxi(frame - EASE_FRAMES, 0), frame + EASE_FRAMES + 1
		)
		eased.append(
			(
				Array(near).reduce(func(sum: float, hold: float) -> float: return sum + hold, 0.0)
				/ near.size()
			)
		)
	return eased


static func point_at(rows: Array, frame: float) -> Vector3:
	if rows.is_empty():
		return Vector3.ZERO
	var around: Array = _around(rows, frame)
	return _point(around[0]).lerp(_point(around[1]), around[2])


static func turn_at(rows: Array, frame: float) -> Quaternion:
	if rows.is_empty():
		return Quaternion.IDENTITY
	var around: Array = _around(rows, frame)
	return _turn(around[0]).slerp(_turn(around[1]), around[2])


static func _around(rows: Array, frame: float) -> Array:
	## The keys before and after a frame, and how far between them it is.
	var from: int = 0
	var to: int = rows.size()
	while from < to:
		var middle: int = (from + to) / 2
		if float(rows[middle][0]) <= frame:
			from = middle + 1
		else:
			to = middle
	var before: Array = rows[maxi(from - 1, 0)]
	var after: Array = rows[mini(from, rows.size() - 1)]
	var span: float = float(after[0]) - float(before[0])
	return [before, after, 0.0 if span <= 0.0 else clampf((frame - before[0]) / span, 0.0, 1.0)]


static func _point(row: Array) -> Vector3:
	return Vector3(row[1], row[2], row[3])


static func _turn(row: Array) -> Quaternion:
	return Quaternion(row[1], row[2], row[3], row[4]).normalized()
