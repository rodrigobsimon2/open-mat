extends SceneTree
## Archetype matchups with BoutSim (AGENTS.md): every pair of CAF
## archetypes at the same overall, both corners, N bouts each. Prints the win
## matrix (row beats column), how bouts end and what each style does.
## Run: godot --headless --path godot -s tools/sim_matchups.gd -- [bouts] [overall] [plans]
## plans = "plans" (default) or "neutral" (every CPU on the neutral plan);
## optional calibration: [aim_noise] [block_scale] (BoutSim).


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	var bouts: int = int(args[0]) if args.size() > 0 else 20
	var overall: int = int(args[1]) if args.size() > 1 else 70
	var neutral: bool = args.size() > 2 and args[2] == "neutral"
	if args.size() > 3:
		BoutSim.aim_noise = float(args[3])
	if args.size() > 4:
		BoutSim.block_scale = float(args[4])
	if args.size() > 5:
		OpponentBrain.read_pace = float(args[5])
	var ids: PackedStringArray = CafArchetype.ids()
	var wins: Dictionary = {}
	var methods: Dictionary = {}
	var per_style: Dictionary = {}
	var total_points: int = 0
	var tries: Dictionary = {}
	var margins: Array[int] = []
	var close: int = 0
	var scoreless: int = 0
	var scored_by: Dictionary = {}
	var made: Dictionary = {}
	var total: int = 0
	var releases: int = 0
	var quick: int = 0
	var started: int = Time.get_ticks_msec()
	for a: String in ids:
		per_style[a] = {}
		for b: String in ids:
			wins[a + ">" + b] = 0
	for i: int in range(ids.size()):
		for j: int in range(ids.size()):
			if i == j:
				continue
			for n: int in range(bouts):
				var sim: BoutSim = BoutSim.run(
					_attrs(ids[i], overall), "" if neutral else ids[i],
					_attrs(ids[j], overall), "" if neutral else ids[j],
					hash("%d-%d-%d" % [i, j, n])
				)
				total += 1
				releases += int(sim.debug.get("let_go", 0))
				quick += int(sim.debug.get("quick", 0))
				methods[sim.method] = int(methods.get(sim.method, 0)) + 1
				total_points += sim.points.cards[0].points + sim.points.cards[1].points
				for entry: Array in sim.points.history:
					scored_by[entry[2]] = int(scored_by.get(entry[2], 0)) + int(entry[1])
				if sim.method != "submission":
					var margin: int = absi(sim.points.cards[0].points - sim.points.cards[1].points)
					margins.append(margin)
					if margin <= 2:
						close += 1
					if sim.points.cards[0].points + sim.points.cards[1].points == 0:
						scoreless += 1
				if sim.winner == 0:
					wins[ids[i] + ">" + ids[j]] += 1
				elif sim.winner == 1:
					wins[ids[j] + ">" + ids[i]] += 1
				for side: int in range(2):
					for tag: String in sim.stats.attempts[side]:
						tries[tag] = int(tries.get(tag, 0)) + int(sim.stats.attempts[side][tag])
						made[tag] = int(made.get(tag, 0)) + int(sim.stats.done[side].get(tag, 0))
					var style: Dictionary = per_style[ids[i] if side == 0 else ids[j]]
					for tag: String in sim.stats.done[side]:
						style[tag] = int(style.get(tag, 0)) + int(sim.stats.done[side][tag])
					style["bouts"] = int(style.get("bouts", 0)) + 1
	print("%d bouts in %.1f s, overall %d, %s, aim noise %.1f, block scale %.2f, read pace %.1f" % [total, (Time.get_ticks_msec() - started) / 1000.0, overall, "neutral CPU" if neutral else "archetype plans", BoutSim.aim_noise, BoutSim.block_scale, OpponentBrain.read_pace])
	var header: String = "%-16s" % ""
	for b: String in ids:
		header += "%9s" % b.left(8)
	print(header + "   TOTAL")
	for a: String in ids:
		var line: String = "%-16s" % a
		var won: int = 0
		for b: String in ids:
			if a == b:
				line += "%9s" % "-"
				continue
			var share: float = float(wins[a + ">" + b]) / (bouts * 2)
			won += wins[a + ">" + b]
			line += "%8d%%" % roundi(share * 100.0)
		print(line + "   %d%%" % roundi(100.0 * won / (bouts * 2 * (ids.size() - 1))))
	var how: PackedStringArray = []
	for kind: String in methods:
		how.append("%s %d%%" % [kind, roundi(100.0 * methods[kind] / total)])
	print("ENDINGS: " + ", ".join(how) + "   avg points/bout %.1f" % (float(total_points) / total))
	var sources: PackedStringArray = []
	for label: String in scored_by:
		sources.append("%s %.1f" % [label, float(scored_by[label]) / total])
	print("POINTS FROM (per bout): " + ", ".join(sources))
	margins.sort()
	if not margins.is_empty():
		print("DECISIONS: median margin %d pts, %d%% by 2 pts or less, %d%% scoreless (advantages / referee)" % [
			margins[margins.size() / 2], roundi(100.0 * close / margins.size()), roundi(100.0 * scoreless / margins.size())
		])
	var rates: PackedStringArray = []
	for tag: String in RouteTags.ALL:
		if tries.has(tag) and tag not in ["release", "reset"]:
			rates.append("%s %d%% (%.1f/bout)" % [tag, roundi(100.0 * made[tag] / tries[tag]), float(tries[tag]) / total])
	print("SUCCESS: " + ", ".join(rates))
	print("HOLDS: %d voluntary releases, %d switches" % [releases, int(tries.get(RouteTags.SUB_CHAIN, 0))])
	print("GROUND: %.2f follow-ups within 1 second of landing per bout" % (float(quick) / total))
	for a: String in ids:
		var style: Dictionary = per_style[a]
		var n: float = maxf(1.0, float(style.get("bouts", 1)))
		var parts: PackedStringArray = []
		for tag: String in RouteTags.ALL:
			if style.has(tag) and tag not in ["release", "reset"]:
				parts.append("%s %.1f" % [tag, style[tag] / n])
		print("%-16s %s" % [a, ", ".join(parts)])
	quit(0)


static func _attrs(archetype_id: String, overall: int) -> GrapplingAttributes:
	return CafArchetype.attributes_from(CafBuild.at_overall(CafBuild.fitted(archetype_id), overall))
