extends SceneTree
## Offline exact-frame skeletal reflection of one-sided paired clips
## (turtle/headlock and side control); list shared with TurtleSide.


func _init() -> void:
	call_deferred("_build")


func _build() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() != 1:
		push_error("Expected one destination path for the reflected turtle library")
		quit(1)
		return
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	SubmissionFinish.install(rig)  # LL020 tapout lives in the finish library.
	var library: AnimationLibrary = AnimationLibrary.new()
	for base: String in TurtleSide.REFLECTED_CLIPS:
		for role: String in ["A", "B"]:
			var name: String = base + "_" + role
			library.add_animation(name, MirrorBaker.bake(rig, name))  # same rule as runtime mirrors
	var result: Error = ResourceSaver.save(library, args[0], ResourceSaver.FLAG_COMPRESS)
	rig.free()
	quit(0 if result == OK else 1)
