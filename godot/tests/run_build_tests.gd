extends SceneTree
## Tendencies and the free build against the field (operator 19/12/2026: "lembre-se de
## testar as combinações possíveis para não haver nenhum espécie de glitch que faça uma
## build ficar OP"). The measurement with thousands of bouts is tools/sim_build_space.sh;
## here a fixed sample of the builds that came out on top of it plays 40 bouts each, which
## only catches a build that runs away (40 bouts are ±8%).
## Run: godot --headless --path godot -s tests/run_build_tests.gd

const Sweep: Script = preload("res://tools/sim_build_space.gd")
## The candidates of the sweep to play here, by title.
const SAMPLE: PackedStringArray = [
	"leg_locker 125 lb 185 cm", "leg_locker without clinch", "wrestler without cardio",
	"pressure_passer without clinch", "only takedown", "only top", "only submission", "random 3",
]
const BOUTS: int = 4
const RUNAWAY: float = 0.7

var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_tendencies()
	_test_candidates_are_legal()
	_test_no_build_runs_away()
	print("Godot build tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: %s" % message)


func _test_tendencies() -> void:
	_expect(is_equal_approx(Tendencies.weight(50), 1.0) and is_equal_approx(Tendencies.weight(100), Tendencies.WEIGHT_SPAN), "50 changes nothing, 100 is the whole span")
	_expect(is_equal_approx(Tendencies.lean(0), 0.5) and Tendencies.pace(88) < 1.0 and Tendencies.pace(25) > 1.0, "manners go from half to double; a high pace thinks faster")
	var nobody: Dictionary = Tendencies.of("", {})
	_expect(nobody.size() == 19 and nobody.values().all(func(value: int) -> bool: return value == 50), "no build: every tendency at 50")
	for id: String in CafBuild.ids():
		_expect(Tendencies.TEMPLATES.has(id) and (Tendencies.TEMPLATES[id] as Dictionary).size() == 19, "%s has its 19 tendencies" % id)
	var plain: Dictionary = Tendencies.of("wrestler", {})
	var read: Dictionary = {"tendencies": {"sub_leg": 100, "takedown": 0}, "trust": 100}
	var hunter: Dictionary = Tendencies.of("wrestler", read)
	_expect(hunter["sub_leg"] == plain["sub_leg"] + 25 and hunter["takedown"] == plain["takedown"] - 25 and hunter["pass"] == plain["pass"], "what was read of him moves the build's tendency by half")
	read["trust"] = 50
	_expect(Tendencies.of("wrestler", read)["sub_leg"] == plain["sub_leg"] + 13, "half trusted, half of that")
	var most: float = Tendencies.weight(hunter["sub_leg"]) / Tendencies.weight(plain["sub_leg"])
	_expect(most > 2.0 and most < 5.0, "the strongest reading takes a move to %.1fx its weight" % most)
	_expect(Tendencies.top(Tendencies.of("leg_locker", {}))[0] == "sub_leg" and Tendencies.top(plain).size() == 3, "the scouting line names his three strongest moves")
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = 7
	var rookie: Dictionary = Tendencies.drawn(rng)
	_expect(rookie["trust"] == 100 and rookie != Tendencies.drawn(rng) and (rookie["tendencies"] as Dictionary).values().all(func(value: int) -> bool: return value >= 40 and value <= 60), "a rookie leans a little his own way")
	var plan: GamePlan = GamePlan.for_archetype("guard_player", {}, {"tendencies": {"lead": 100, "hold": 0}, "trust": 100})
	_expect(plan.lean("lead") > 1.3 and plan.lean("hold") < 0.8 and plan.is_core("sweep"), "the plan carries the manners to the CPU")
	_test_roster_tendencies()


func _test_roster_tendencies() -> void:
	var trusted: int = 0
	for athlete: Dictionary in CareerRoster.all():
		var style: Dictionary = athlete["style"]
		var read: Dictionary = style.get("tendencies", {})
		_expect(read.size() == 19 and int(style.get("trust", -1)) in range(0, 101), "%s has tendencies read or drawn" % athlete["id"])
		trusted += int(bool(style["profiled"]))
		var weights: Dictionary = GamePlan.for_archetype(str(athlete["archetype"]), {}, style).weights
		var base: Dictionary = GamePlan.for_archetype(str(athlete["archetype"])).weights
		for tag: String in weights:
			var share: float = float(weights[tag]) / float(base[tag])
			_expect(share > 0.2 and share < 5.0, "%s plays %s at %.2fx of his build" % [athlete["id"], tag, share])
	_expect(trusted >= 60, "%d athletes have a history read" % trusted)
	_expect("LIKES: " in FightStyle.scouting({}, "wrestler") and "FINISHES" in FightStyle.scouting(CareerRoster.all()[0]["style"], "wrestler"), "the fight day line says what he likes")


func _test_candidates_are_legal() -> void:
	var found: Array = Sweep.candidates(12)
	_expect(found.size() > 100, "the sweep tries %d builds" % found.size())
	for one: Variant in found:
		_expect(CafBuild.block_reason(one.caps, one.body.x, one.body.y) == "", "%s is legal: %s" % [one.title, CafBuild.block_reason(one.caps, one.body.x, one.body.y)])


func _test_no_build_runs_away() -> void:
	var played: int = 0
	for one: Variant in Sweep.candidates(12):
		if one.title in SAMPLE:
			Sweep._fight(one, BOUTS)
			played += 1
			_expect(one.share() <= RUNAWAY, "%s wins %d%% of %d bouts against the ready builds" % [one.title, roundi(one.share() * 100.0), one.bouts])
	_expect(played == SAMPLE.size(), "every sampled build was played (%d)" % played)
