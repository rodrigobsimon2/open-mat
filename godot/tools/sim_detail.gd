extends SceneTree
## One archetype pairing in depth with BoutSim (AGENTS.md): wins,
## endings, points, time on top / bottom / standing, and per tag what each side
## tried, landed and stopped, plus submission chases and taps.
## Run: godot --headless --path godot -s tools/sim_detail.gd -- wrestler guard_player [bouts] [overall]


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	var ids: Array[String] = [args[0] if args.size() > 0 else "wrestler", args[1] if args.size() > 1 else "guard_player"]
	var bouts: int = int(args[2]) if args.size() > 2 else 20
	var overall: int = int(args[3]) if args.size() > 3 else 70
	var wins: PackedInt32Array = PackedInt32Array([0, 0])
	var points: PackedFloat32Array = PackedFloat32Array([0, 0])
	var top: PackedFloat32Array = PackedFloat32Array([0, 0])
	var standing: float = 0.0
	var holds: float = 0.0
	var methods: Dictionary = {}
	var tried: Array[Dictionary] = [{}, {}]
	var landed: Array[Dictionary] = [{}, {}]
	var stopped: Array[Dictionary] = [{}, {}]
	var chases: PackedInt32Array = PackedInt32Array([0, 0])
	var taps: PackedInt32Array = PackedInt32Array([0, 0])
	var repeat_count: Array[int] = [0, 0]
	var comparisons: Array[int] = [0, 0]
	var longest_run: Array[int] = [0, 0]
	var position_count: int = 0
	for n: int in range(bouts):
		var flip: bool = n % 2 == 1  # both corners
		var a: String = ids[1] if flip else ids[0]
		var b: String = ids[0] if flip else ids[1]
		var sim: BoutSim = BoutSim.new()
		sim.setup(_attrs(a, overall), a, _attrs(b, overall), b, hash("%s-%s-%d" % [a, b, n]))
		var visited: Dictionary = {sim.state: true}
		var previous: Array[String] = ["", ""]
		var streak: Array[int] = [0, 0]
		while not sim.over:
			var serial: int = sim.serial
			sim.step()
			visited[sim.state] = true
			# Count each started route once, including attempts that get blocked.
			# The same slot can mean different moves by position and track.
			if sim.serial != serial:
				var side: int = sim.actor
				var who: int = _who(side, flip)
				var route: String = "%s/%s/%s" % [sim.from_state, sim.track_of(side), sim.slot]
				if not previous[side].is_empty():
					comparisons[who] += 1
				if route == previous[side]:
					repeat_count[who] += 1
					streak[side] += 1
				else:
					streak[side] = 1
				longest_run[who] = maxi(longest_run[who], streak[side])
				previous[side] = route
			if sim.state == "NEUTRAL" or sim.state.begins_with("CLINCH_"):
				standing += BoutSim.FRAME
			elif sim.state.begins_with("SUBMIT_"):
				holds += BoutSim.FRAME
			else:
				for side: int in range(2):
					if sim.on_top(side):
						top[_who(side, flip)] += BoutSim.FRAME
		position_count += visited.size()
		methods[sim.method] = int(methods.get(sim.method, 0)) + 1
		if sim.winner >= 0:
			wins[_who(sim.winner, flip)] += 1
		for side: int in range(2):
			var me: int = _who(side, flip)
			points[me] += sim.points.cards[side].points
			_add(tried[me], sim.stats.attempts[side])
			_add(landed[me], sim.stats.done[side])
			_add(stopped[me], sim.stats.stopped[side])
			for chase: Dictionary in sim.stats.chases[side]:
				chases[me] += 1
				if chase["result"] == "tapout":
					taps[me] += 1
	print("%s vs %s · %d bouts · overall %d · wins %d-%d · %s" % [ids[0], ids[1], bouts, overall, wins[0], wins[1], str(methods)])
	print("per bout: standing %.0fs, in holds %.0fs" % [standing / bouts, holds / bouts])
	print("distinct states per bout: %.1f" % (float(position_count) / bouts))
	for me: int in range(2):
		print("%-16s points %.1f · on top %.0fs · chases %.1f, taps %d" % [ids[me], points[me] / bouts, top[me] / bouts, float(chases[me]) / bouts, taps[me]])
		print("   repeated own route: %d/%d · longest run %d" % [repeat_count[me], comparisons[me], longest_run[me]])
		var parts: PackedStringArray = []
		for tag: String in RouteTags.ALL:
			if tried[me].has(tag) and tag not in ["release", "reset"]:
				parts.append("%s %.1f/%.1f" % [tag, float(landed[me].get(tag, 0)) / bouts, float(tried[me][tag]) / bouts])
		print("   landed/tried: " + ", ".join(parts))
		var stops: PackedStringArray = []
		for tag: String in stopped[me]:
			stops.append("%s %.1f" % [tag, float(stopped[me][tag]) / bouts])
		print("   stopped: " + ", ".join(stops))
	quit(0)


static func _who(side: int, flip: bool) -> int:
	return 1 - side if flip else side


static func _add(into: Dictionary, from: Dictionary) -> void:
	for key: String in from:
		into[key] = int(into.get(key, 0)) + int(from[key])


static func _attrs(archetype_id: String, overall: int) -> GrapplingAttributes:
	return CafArchetype.attributes_from(CafBuild.at_overall(CafBuild.fitted(archetype_id), overall))
