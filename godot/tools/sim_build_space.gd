extends SceneTree
## Hunts for a free build that beats the field (operator 19/12/2026: "lembre-se de testar
## as combinações possíveis para não haver nenhum espécie de glitch que faça uma build
## ficar OP"). Every candidate is a legal CafBuild at its own ceiling, played by the CPU
## with the plan of the ready build it is closest to, against the six ready builds on the
## same body, both corners. Candidates: the ready builds on the extreme bodies, each ready
## build with one area or one physical rating dumped and the budget moved to its best,
## specialists of one, two and three areas, and random legal builds.
## Run: godot --headless --path godot -s tools/sim_build_space.gd -- [bouts] [random builds] [plans] [share] [words...]
## words = only the candidates with one of them in the title ("without", "lb");
## plans = "all" also plays every candidate with each of the six plans (6x the time);
## share = "2/5" runs the third fifth of the candidates, for one process per core
## (tools/sim_build_space.sh runs them all and sorts the result).
## SIM_OVERALL=70 in the environment plays every build at that overall instead of its ceiling.
## Prints every candidate, best first; the regression is in run_traits_tests.gd.

const BODIES: Array[Vector2i] = [
	Vector2i(170, 180), Vector2i(125, 185), Vector2i(125, 165), Vector2i(290, 205), Vector2i(290, 175),
]
const PHYSICAL: PackedStringArray = ["strength", "cardio", "explosion"]


class Candidate:
	extends RefCounted
	var title: String = ""
	var caps: Dictionary = {}
	var body: Vector2i = Vector2i(170, 180)
	var plan: String = ""
	var wins: int = 0
	var bouts: int = 0

	func share() -> float:
		return float(wins) / maxi(bouts, 1)


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	var bouts: int = int(args[0]) if args.size() > 0 else 4
	var random_builds: int = int(args[1]) if args.size() > 1 else 60
	var every_plan: bool = args.size() > 2 and args[2] == "all"
	var shard: PackedStringArray = (args[3] if args.size() > 3 else "0/1").split("/")
	var words: PackedStringArray = args.slice(4)
	var named: Array[Candidate] = candidates(random_builds, every_plan).filter(func(one: Candidate) -> bool:
		return words.is_empty() or Array(words).any(func(word: String) -> bool: return word in one.title))
	var found: Array[Candidate] = []
	for index: int in range(named.size()):
		if index % int(shard[1]) == int(shard[0]):  # one process per core takes its share
			_fight(named[index], bouts)
			found.append(named[index])
	found.sort_custom(func(a: Candidate, b: Candidate) -> bool: return a.share() > b.share())
	for one: Candidate in found:
		print("%3d%%  %-44s plan %-16s cost %5.1f ceiling %d  %s" % [
			roundi(one.share() * 100.0), one.title, one.plan, CafBuild.cost(one.caps), CafBuild.ceiling(one.caps), one.caps.values(),
		])
	quit(0)


static func candidates(random_builds: int, every_plan: bool = false) -> Array[Candidate]:
	var out: Array[Candidate] = []
	for body: Vector2i in BODIES:
		for id: String in CafBuild.ids():
			out.append(_candidate("%s %d lb %d cm" % [id, body.x, body.y], CafBuild.fitted(id, body.x, body.y), body, id))
	var body: Vector2i = BODIES[0]
	for id: String in CafBuild.ids():
		for dumped: String in Array(CafArchetype.SKILL_AREAS) + Array(PHYSICAL):
			out.append(_candidate("%s without %s" % [id, dumped], _dumped(CafBuild.fitted(id), dumped, body), body, id))
	var areas: Array = Array(CafArchetype.SKILL_AREAS)
	for mask: int in range(1, 1 << areas.size()):
		var chosen: Array = areas.filter(func(area: String) -> bool: return mask & (1 << areas.find(area)) != 0)
		if chosen.size() <= 3:
			for with_body: bool in [false, true]:
				var first: Array = _keys_of(chosen) + (Array(PHYSICAL) if with_body else [])
				out.append(_candidate("only %s%s" % ["+".join(chosen), " +body" if with_body else ""], _spent(first, body), body, ""))
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = 20261219
	for index: int in range(random_builds):
		var order: Array = Array(CafBuild.KEYS)
		for swap: int in range(order.size()):
			var other: int = rng.randi_range(0, order.size() - 1)
			var kept: String = order[swap]
			order[swap] = order[other]
			order[other] = kept
		var roll: Vector2i = BODIES[rng.randi_range(0, BODIES.size() - 1)]
		out.append(_candidate("random %d" % index, _spent(order.slice(0, rng.randi_range(2, 8)), roll), roll, ""))
	if every_plan:
		for one: Candidate in out.duplicate():
			for id: String in CafBuild.ids():
				if id != one.plan:
					out.append(_candidate(one.title, one.caps, one.body, id))
	return out


static func _candidate(title: String, caps: Dictionary, body: Vector2i, plan: String) -> Candidate:
	var one: Candidate = Candidate.new()
	one.title = title
	one.caps = caps
	one.body = body
	one.plan = plan if plan != "" else CafBuild.closest(caps)
	assert(CafBuild.block_reason(caps, body.x, body.y) == "", "%s: %s" % [title, CafBuild.block_reason(caps, body.x, body.y)])
	return one


static func _keys_of(areas: Array) -> Array:
	var keys: Array = []
	for area: String in areas:
		keys.append_array([area + "_offense", area + "_defense"])
	return keys


static func _spent(first: Array, body: Vector2i) -> Dictionary:
	## The whole budget on `first`, in turns of one point, then on whatever still fits.
	var caps: Dictionary = {}
	for key: String in CafBuild.KEYS:
		caps[key] = CafBuild.FLOOR
	_raise(caps, first, body)
	_raise(caps, Array(CafBuild.KEYS), body)
	return caps


static func _raise(caps: Dictionary, keys: Array, body: Vector2i) -> void:
	var grew: bool = true
	while grew:
		grew = false
		for key: String in keys:
			grew = CafBuild.step(caps, key, 1, body.x, body.y) or grew


static func _dumped(caps: Dictionary, dumped: String, body: Vector2i) -> Dictionary:
	## `dumped` (an area or a physical rating) down to the floor, the points to the best caps.
	var low: Array = [dumped] if dumped in PHYSICAL else _keys_of([dumped])
	var falling: bool = true
	while falling:
		falling = false
		for key: String in low:
			falling = CafBuild.step(caps, key, -1, body.x, body.y) or falling
	var best: Array = Array(CafBuild.KEYS).filter(func(key: String) -> bool: return not key in low)
	best.sort_custom(func(a: String, b: String) -> bool: return int(caps[a]) > int(caps[b]))
	for key: String in best:
		_raise(caps, [key], body)
	return caps


static func _fight(one: Candidate, bouts: int) -> void:
	var mine: GrapplingAttributes = _attrs(one.caps)
	for id: String in CafBuild.ids():
		if one.title.begins_with(id + " "):
			continue  # a ready build is not measured against itself
		var theirs: GrapplingAttributes = _attrs(CafBuild.fitted(id, one.body.x, one.body.y))
		for n: int in range(bouts):
			var seed: int = hash("%s/%s/%s/%d" % [one.title, one.plan, id, n])
			one.wins += int(BoutSim.run(mine, one.plan, theirs, id, seed).winner == 0)
			one.wins += int(BoutSim.run(theirs, id, mine, one.plan, seed + 1).winner == 1)
			one.bouts += 2


static func _attrs(caps: Dictionary) -> GrapplingAttributes:
	## Every build at its ceiling, or at the overall of SIM_OVERALL (a career on its way).
	var overall: int = int(OS.get_environment("SIM_OVERALL"))
	return CafArchetype.attributes_from(caps if overall == 0 else CafBuild.at_overall(caps, overall))
