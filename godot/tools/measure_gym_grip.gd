extends SceneTree
## How well the athlete holds the weights of the strength gym (operator 17/12/2026: "não
## tá pegando no kettlebell direito, as barras estão atravessando a perna", "muitos
## atravessamentos e gaps"). For each exercise with a weight, over its way in, its
## repetition and its way out: the worst palm-to-weight gap and the deepest the weight
## goes into his body, with the clip's hands alone and with GymGrip; and how far each
## clip carries the pelvis from where the one before left it (the jump GymSession takes
## out). It also prints where the palms are lowest in the ways in and out, which is where
## GymRoom.RESTS lays the weight and GymSession.GRAB_SEC closes the hands.
## Run: godot --headless --path godot -s tools/measure_gym_grip.gd

const STEPS: int = 20


func _init() -> void:
	_run.call_deferred()


static func athlete(tree_root: Node) -> FighterRig:
	var profile: CafProfile = CafProfile.new()
	var rig: FighterRig = FighterRig.new()
	tree_root.add_child(rig)
	rig.setup(Color.BLACK, profile.character(), profile.appearance())
	MixamoMotion.install(rig)
	return rig


static func held_span(id: String, clip: String, length: float) -> Vector2:
	## The seconds of a clip the weight is in his hands (GymSession.GRAB_SEC).
	var times: Array = GymSession.GRAB_SEC[id]
	if clip.ends_with("_START"):
		return Vector2(float(times[0]) + GymSession.EASE_SEC, length)
	return Vector2(0.0, float(times[1]) - GymSession.EASE_SEC if clip.ends_with("_END") else length)


static func worst(rig: FighterRig, id: String, clip: String, bell: bool) -> Dictionary:
	## Over the part of the clip the weight is held. {"gap", "sink"}: the clip's hands
	## alone; {"held_gap", "held_sink"}: with GymGrip.
	var grip: GymGrip = GymGrip.new()
	var out: Dictionary = {"gap": 0.0, "sink": 0.0, "held_gap": 0.0, "held_sink": 0.0, "low": 9.0, "skew": 0.0, "stretch": 0.0}
	var span: Vector2 = held_span(id, clip, rig.anim_player.get_animation(clip).length)
	for step: int in STEPS if span.y > span.x else 0:
		rig.pose_clip_at(clip, false, lerpf(span.x, span.y, float(step) / STEPS))
		var raw: Transform3D = GymGrip.pose_of(rig, bell)
		out["gap"] = maxf(out["gap"], GymGrip.gap(rig, raw, bell))
		out["sink"] = maxf(out["sink"], GymGrip.sink(rig, raw, bell))
		var arms: PackedFloat32Array = arm_lengths(rig)
		var pose: Transform3D = GymSession.hold(rig, grip, raw, bell, 1.0, 1.0)
		out["low"] = minf(out["low"], GymGrip.lowest(pose, bell))
		out["skew"] = maxf(out["skew"], absf(pose.basis.determinant() - 1.0))
		var reached: PackedFloat32Array = arm_lengths(rig)
		for index: int in arms.size():
			out["stretch"] = maxf(out["stretch"], absf(reached[index] - arms[index]))
		out["held_gap"] = maxf(out["held_gap"], GymGrip.gap(rig, pose, bell))
		out["held_sink"] = maxf(out["held_sink"], GymGrip.sink(rig, pose, bell))
		grip.restore()
	return out


static func arm_lengths(rig: FighterRig) -> PackedFloat32Array:
	## Upper arm, forearm and wrist-to-palm of each side, metres: the reach may turn the
	## bones, never stretch them.
	var lengths: PackedFloat32Array = []
	for side: String in GymGrip.ARM_CHAINS:
		var chain: Array = GymGrip.ARM_CHAINS[side]
		var wrist: Vector3 = rig.get_bone_world_position(chain[2])
		lengths.append(rig.get_bone_world_position(chain[0]).distance_to(rig.get_bone_world_position(chain[1])))
		lengths.append(rig.get_bone_world_position(chain[1]).distance_to(wrist))
		lengths.append(wrist.distance_to(GymGrip.palm(rig, side)))
	return lengths


func _lowest(rig: FighterRig, clip: String) -> String:
	var length: float = rig.anim_player.get_animation(clip).length
	var low: Vector3 = Vector3(0, 9, 0)
	var at: float = 0.0
	for step: int in int(length * 30.0):
		rig.pose_clip_at(clip, false, step / 30.0)
		var middle: Vector3 = (GymGrip.palm(rig, "L") + GymGrip.palm(rig, "R")) * 0.5
		if middle.y < low.y:
			low = middle
			at = step / 30.0
	return "palms lowest at %.2f s, x %.2f y %.2f z %.2f" % [at, low.x, low.y, low.z]


func _run() -> void:
	var rig: FighterRig = athlete(root)
	await process_frame
	for id: String in GymRoom.RESTS:
		var base: String = str(CareerTraining.EXERCISES[id][2])
		var bell: bool = GymRoom.RESTS[id][0] == "kettlebell"
		print("%s (%s)" % [id, GymRoom.RESTS[id][0]])
		var before: Vector3 = Vector3.ZERO
		for clip: String in [base + "_START", base, base + "_END"]:
			var row: Dictionary = worst(rig, id, clip, bell)
			var jump: Vector3 = before - GymGrip.root_at(rig, clip, 0.0)
			before = GymGrip.root_at(rig, clip, rig.anim_player.get_animation(clip).length)
			print("  %-20s clip: gap %4.1f cm, in the body %4.1f cm   held: gap %4.1f cm, in the body %4.1f cm   pelvis jump %4.1f cm   lowest %5.1f cm   skew %.3f   arm stretch %4.1f cm" % [
				clip, row["gap"] * 100.0, row["sink"] * 100.0, row["held_gap"] * 100.0, row["held_sink"] * 100.0, Vector2(jump.x, jump.z).length() * 100.0,
				row["low"] * 100.0, row["skew"], row["stretch"] * 100.0,
			])
		for clip: String in [base + "_START", base + "_END"]:
			print("  %-20s %s" % [clip, _lowest(rig, clip)])
	quit()
