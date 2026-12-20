extends SceneTree
## Traits, route tags, per-area ratings, BoutStats, archetype game plans, the
## CPU's bout reading and BoutSim (operator 01/12/2026, AGENTS.md and
## AGENTS.md).
## Run: godot --headless --path godot -s tests/run_traits_tests.gd

const PROFILE_PATH: String = "user://open_mat/test_traits_fighter.json"
const BALANCE_BOUTS: int = 10

var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_every_route_tagged()
	_test_tag_examples()
	_test_area_scores()
	_test_position_edge()
	_test_catalog()
	_test_trait_effects()
	_test_progression()
	_test_profile_traits()
	_test_bout_stats()
	_test_ibjjf_per_fighter()
	_test_game_plans()
	_test_brain_reading()
	_test_sim_runs()
	_test_sim_realism()
	_test_archetype_balance()
	_test_tournament_rivals()
	_test_career_results()
	print("Godot traits tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: %s" % message)


static func _attrs(archetype_id: String, overall: int = 70) -> GrapplingAttributes:
	return CafArchetype.attributes_from(CafBuild.at_overall(CafBuild.fitted(archetype_id), overall))


func _test_every_route_tagged() -> void:
	var states: Dictionary = {}
	for state: String in GrapplingArena.STATE_TRANSITIONS:
		states[state] = true
	for state: String in GrapplingArena.BOTTOM_TRANSITIONS:
		states[state] = true
	for route: Dictionary in OriginalRoutes.data()["routes"]:
		states[route["state"]] = true
	var unknown: int = 0
	var count: int = 0
	for state: String in states:
		for track: String in ["A", "B"]:
			var table: Dictionary = GrapplingArena._routes_for_track(state, track)
			for slot: String in table:
				count += 1
				if not RouteTags.tag_of(state, table[slot], track) in RouteTags.ALL:
					unknown += 1
	_expect(count > 300 and unknown == 0, "every playable route has a known tag (%d routes)" % count)


func _test_tag_examples() -> void:
	var standing: Dictionary = GrapplingArena.STATE_TRANSITIONS["NEUTRAL"]
	_expect(RouteTags.tag_of("NEUTRAL", standing["takedown"], "A") == RouteTags.TAKEDOWN, "double leg is a takedown")
	_expect(RouteTags.tag_of("NEUTRAL", standing["minor"], "A") == RouteTags.GRIP, "collar tie is a grip exchange")
	_expect(RouteTags.tag_of("NEUTRAL", standing["sub_alt"], "A") == RouteTags.ENTRY, "kani basami is a direct entry")
	var collar: Dictionary = GrapplingArena.STATE_TRANSITIONS["CLINCH_L_SCT"]
	_expect(RouteTags.tag_of("CLINCH_L_SCT", collar["pull"], "A") == RouteTags.GUARD_PULL, "pulling closed guard")
	var bottom: Dictionary = GrapplingArena.BOTTOM_TRANSITIONS["GROUND_OPENGUARDCLINCH"]
	_expect(RouteTags.tag_of("GROUND_OPENGUARDCLINCH", bottom["minor"], "B") == RouteTags.SWEEP, "closed guard sweep")
	_expect(RouteTags.tag_of("GROUND_OPENGUARDCLINCH", bottom["sub"], "B") == RouteTags.SUB_CHOKE, "triangle is a choke")
	_expect(RouteTags.tag_of("GROUND_OPENGUARDCLINCH", bottom["sub_alt"], "B") == RouteTags.SUB_ARM, "kimura is an arm lock")
	var half: Dictionary = GrapplingArena.STATE_TRANSITIONS["GROUND_HALFGUARD"]
	_expect(RouteTags.tag_of("GROUND_HALFGUARD", half["major"], "A") == RouteTags.PASS, "half guard to mount is a pass")
	_expect(RouteTags.pass_style("GROUND_HALFGUARD") == "pressure" and RouteTags.pass_style("GROUND_OPENGUARD") == "speed", "pressure vs speed passing")
	var mount: Dictionary = GrapplingArena.STATE_TRANSITIONS["GROUND_MOUNT"]
	_expect(RouteTags.tag_of("GROUND_MOUNT", mount["major"], "A") == RouteTags.BACK_TAKE, "mount to back is a back take")
	_expect(RouteTags.tag_of("GROUND_MOUNT", {"next": "GROUND_HALFGUARD", "then": "B"}, "B") == RouteTags.GUARD_RECOVERY, "mount bottom to half guard recovers guard")
	_expect(RouteTags.tag_of("GROUND_MOUNT", {"next": "GROUND_BACKMOUNTNORMAL", "then": "B"}, "B") == RouteTags.ESCAPE, "turning out of the mount is an escape")
	var open_guard: Dictionary = GrapplingArena.STATE_TRANSITIONS["GROUND_OPENGUARD"]
	_expect(RouteTags.tag_of("GROUND_OPENGUARD", open_guard["sub_alt"], "A") == RouteTags.SUB_LEG, "heel hook is a leg lock")
	_expect(RouteTags.tag_of("GROUND_OPENGUARD", open_guard["escape"], "A") == RouteTags.RESET, "standing out of the guard is a reset")
	var triangle: Dictionary = GrapplingArena.STATE_TRANSITIONS["SUBMIT_TRIANGLE_GUARD"]
	_expect(RouteTags.tag_of("SUBMIT_TRIANGLE_GUARD", triangle["sub_fourth"], "A") == RouteTags.SUB_CHAIN, "triangle to armbar is a chain")
	_expect(RouteTags.tag_of("SUBMIT_TRIANGLE_GUARD", triangle["escape"], "A") == RouteTags.RELEASE, "letting go is a release")
	_expect(RouteTags.tag_of("GROUND_MOUNT", {"next": "GROUND_MOUNT", "then": "A"}, "A") == RouteTags.RESET, "a regrip in place is a reset")


func _test_area_scores() -> void:
	var neutral: GrapplingAttributes = GrapplingAttributes.new()
	_expect(is_equal_approx(neutral.attack_score("grip"), 0.5) and is_equal_approx(neutral.defense_score("sweep"), 0.5), "50s score 0.5 where nothing else weighs")
	_expect(is_equal_approx(neutral.attack_score("takedown"), 0.49) and is_equal_approx(neutral.attack_score("pass", "GROUND_OPENGUARD"), 0.43), "a takedown (-1) and a pass (-7) are harder than a grip")
	var wrestler: GrapplingAttributes = _attrs("wrestler")
	_expect(wrestler.attack_score("takedown") > wrestler.attack_score("sweep") + 0.1, "a wrestler's takedown is better than his sweep")
	var guard: GrapplingAttributes = _attrs("guard_player")
	_expect(guard.attack_score("sweep") > wrestler.attack_score("sweep") + 0.08, "the guard player sweeps better")
	_expect(wrestler.defense_score("takedown") > guard.defense_score("takedown"), "the wrestler stuffs shots better")
	_expect(wrestler.ratings.has("explosion") and wrestler.explosion() == float(wrestler.ratings["explosion"]), "explosion reaches the simulation")
	var explosive: GrapplingAttributes = GrapplingAttributes.new()
	explosive.ratings = {"explosion": 90.0}
	_expect(explosive.attack_score("takedown") > neutral.attack_score("takedown") and is_equal_approx(explosive.attack_score("pass"), neutral.attack_score("pass")), "explosion helps scrambles, not pressure passing")
	var tired: GrapplingAttributes = GrapplingAttributes.new()
	tired.cardio = 20.0
	var fit: GrapplingAttributes = GrapplingAttributes.new()
	fit.cardio = 90.0
	var ratio_low: float = GrapplingEffort.transition_cost(tired, 5.0, "takedown") / GrapplingEffort.transition_cost(tired, 5.0, "pass")
	var ratio_high: float = GrapplingEffort.transition_cost(fit, 5.0, "takedown") / GrapplingEffort.transition_cost(fit, 5.0, "pass")
	_expect(ratio_low > 1.05 and ratio_high < 1.0, "scrambles cost more with low cardio, less with high cardio")


func _test_position_edge() -> void:
	var fighter: GrapplingAttributes = GrapplingAttributes.new()
	_expect(fighter.attack_score("escape", "GROUND_MOUNT") < fighter.attack_score("escape", "GROUND_HALFGUARD"), "escaping mount is harder than half guard")
	_expect(fighter.attack_score("escape", "GROUND_BACKMOUNTNORMAL") < fighter.attack_score("escape", "GROUND_SIDECTRL"), "the back is the worst place to be")
	_expect(fighter.attack_score("pass", "GROUND_OPENGUARDCLINCH") < fighter.attack_score("pass", "GROUND_OPENGUARD"), "closed guard is harder to pass")
	_expect(RouteTags.position_edge("advance", "GROUND_SIDECTRL") < RouteTags.position_edge("sweep", "GROUND_OPENGUARDCLINCH"), "mounting a pro is harder than sweeping")


func _test_catalog() -> void:
	_expect(FighterTraits.CATALOG.size() == 27, "27 traits")
	var groups: Dictionary = {}
	var counters: Dictionary = {}
	for entry: Dictionary in FighterTraits.CATALOG:
		groups[entry["group"]] = int(groups.get(entry["group"], 0)) + 1
		counters[entry["counter"]] = true
		_expect(CareerIcons.has(FighterTraits.icon(entry["id"])), "%s has an icon" % entry["id"])
		_expect((entry["levels"] as Array)[0] < (entry["levels"] as Array)[1], "%s levels grow" % entry["id"])
	_expect(groups.size() == 5 and groups["submission"] == 6, "five groups")
	for archetype_id: String in CafArchetype.ids():
		_expect(FighterTraits.naturals(archetype_id).size() >= 4, "%s has natural traits" % archetype_id)
	_expect(FighterTraits.effect_text("sweeper", 1) == "+4 sweeping", "level I is 40% of gold")
	_expect(FighterTraits.effect_text("scrambler", 3).begins_with("25%"), "the old 25% is gold")
	_expect(FighterTraits.value_text("quick_stabilizer", 2) == "2.3 s", "QUICK STABILIZER II stabilizes in 2.3 s")


func _test_trait_effects() -> void:
	var base: GrapplingAttributes = GrapplingAttributes.new()
	var shot: GrapplingAttributes = GrapplingAttributes.new()
	shot.traits = {"shot_specialist": 3}
	_expect(shot.attack_score("takedown", "NEUTRAL") - base.attack_score("takedown", "NEUTRAL") > 0.09, "SHOT SPECIALIST helps a shot from distance")
	_expect(is_equal_approx(shot.attack_score("takedown", "CLINCH_OVERUNDER"), base.attack_score("takedown", "CLINCH_OVERUNDER")), "but not a throw from the clinch")
	var passer: GrapplingAttributes = GrapplingAttributes.new()
	passer.traits = {"pressure_passer": 2}
	_expect(passer.attack_score("pass", "GROUND_HALFGUARD") > base.attack_score("pass", "GROUND_HALFGUARD") and is_equal_approx(passer.attack_score("pass", "GROUND_OPENGUARD"), base.attack_score("pass", "GROUND_OPENGUARD")), "PRESSURE PASSER works in half guard, not open guard")
	var wall: GrapplingAttributes = GrapplingAttributes.new()
	wall.traits = {"sprawl_wall": 3}
	_expect(wall.defense_score("takedown") > base.defense_score("takedown") and GrapplingEffort.defense_cost(wall, 4.0, "takedown") < GrapplingEffort.defense_cost(base, 4.0, "takedown"), "SPRAWL WALL defends shots and sprawls cheaper")
	var heavy: GrapplingAttributes = GrapplingAttributes.new()
	heavy.traits = {"heavy_top": 3}
	_expect(GrapplingEffort.transition_cost(base, 5.0, "escape", heavy) > GrapplingEffort.transition_cost(base, 5.0, "escape", base) * 1.2, "HEAVY TOP makes escapes under it cost more")
	var choker: GrapplingAttributes = GrapplingAttributes.new()
	choker.traits = {"choke_artist": 3}
	_expect(choker.contest_attack_level("sub_choke") == base.contest_attack_level("sub_choke") + 10.0 and choker.contest_attack_level("sub_leg") == base.contest_attack_level("sub_leg"), "CHOKE ARTIST only in chokes")
	var clutch: GrapplingAttributes = GrapplingAttributes.new()
	clutch.traits = {"clutch": 3}
	_expect(is_equal_approx(clutch.attack_score("sweep"), base.attack_score("sweep")), "CLUTCH is off while not behind late")
	clutch.clutch_active = true
	_expect(clutch.attack_score("sweep") > base.attack_score("sweep") and clutch.defense_score("pass") > base.defense_score("pass"), "CLUTCH helps everything when behind late")
	var stabilizer: GrapplingAttributes = GrapplingAttributes.new()
	stabilizer.traits = {"quick_stabilizer": 3, "point_fighter": 3, "second_wind": 3, "chain_attacker": 3}
	_expect(is_equal_approx(FighterTraits.stabilize_seconds(stabilizer), 2.0) and is_equal_approx(FighterTraits.stall_scale(stabilizer), 1.25), "QUICK STABILIZER and POINT FIGHTER bend the rules")
	_expect(GrapplingEffort.regeneration_rate(stabilizer) > GrapplingEffort.regeneration_rate(base) * 1.2, "SECOND WIND recovers faster")
	_expect(is_equal_approx(FighterTraits.chain_carry(stabilizer), 0.3), "CHAIN ATTACKER keeps 30% of the meter")
	_expect(FighterTraits.bout_fatigue(10, 3) == 7 and FighterTraits.bout_fatigue(10, 0) == 10, "TOURNAMENT GRINDER cuts bout fatigue")


func _test_progression() -> void:
	_expect(FighterTraits.level_for("sweeper", 0, 70) == 1, "a bought trait starts at I")
	_expect(FighterTraits.level_for("sweeper", 8, 75) == 2, "8 sweeps and BOTTOM OFF 72+ reach II")
	_expect(FighterTraits.level_for("sweeper", 8, 70) == 1, "II waits for the rating")
	_expect(FighterTraits.level_for("sweeper", 25, 79) == 2 and FighterTraits.level_for("sweeper", 25, 80) == 3, "III needs 80")
	_expect(FighterTraits.level_for("crowd_favorite", 10, 0) == 3, "a trait without rating only needs actions")
	_expect(FighterTraits.next_goal("sweeper", 1) == 8 and FighterTraits.next_goal("sweeper", 3) == 0, "next goals")


func _test_profile_traits() -> void:
	var profile: CafProfile = CafProfile.new()
	profile.archetype_id = "guard_player"
	profile.career_build = true
	_expect(profile.trait_price("sweeper") == 10 * CafProfile.MC_PER_POINT and profile.trait_price("shot_specialist") == 15 * CafProfile.MC_PER_POINT, "natural traits cost 2/3")
	_expect(profile.trait_block_reason("sweeper") == "NEEDS 2,500 MC", "needs Mat Coins")
	_expect(profile.trait_block_reason("shot_specialist").begins_with("NEEDS TAKEDOWN OFF"), "needs the rating")
	profile.purse = CareerState.new()
	profile.coins = 10000
	_expect(profile.buy_trait("sweeper") and profile.coins == 7500 and profile.trait_level("sweeper") == 1, "buying gives level I")
	_expect(profile.trait_price("guard_retention") == roundi(20 * 2.0 / 3.0) * CafProfile.MC_PER_POINT, "every owned trait raises the next price")
	_expect(not profile.buy_trait("sweeper"), "a trait is bought once")
	_expect(profile.buy_trait("guard_retention"), "a second natural trait")
	_expect(profile.equip_trait("sweeper", 2) and profile.equip_trait("guard_retention", 2), "two slots")
	profile.coins = 50000
	profile.buy_trait("choke_artist")
	_expect(not profile.equip_trait("choke_artist", 2) and profile.equip_trait("choke_artist", 3), "the slot limit holds")
	_expect(profile.build_attributes().traits == {"sweeper": 1, "guard_retention": 1, "choke_artist": 1}, "equipped traits reach the fight")
	var rows: Array[Dictionary] = profile.add_trait_progress({"sweep": 9, "guard_retained": 2})
	_expect(profile.trait_level("sweeper") == 2 and rows.size() == 2, "official bout actions raise levels")
	var sweep_row: Dictionary = rows.filter(func(row: Dictionary) -> bool: return row["id"] == "sweeper")[0]
	_expect(bool(sweep_row["leveled"]) and int(sweep_row["gained"]) == 9, "the summary row says it leveled")
	profile.traits["choke_artist"]["progress"] = 30
	profile.upgrades["submission_offense"] = FighterTraits.REQUIREMENT[2] - int(profile.ratings()["submission_offense"])  # the guard build starts under 72
	_expect(profile.refresh_trait_levels().has("choke_artist") or profile.trait_level("choke_artist") >= 2, "a rating can unlock waiting levels")
	profile.unequip_trait("choke_artist")
	profile.save(PROFILE_PATH)
	var loaded: CafProfile = CafProfile.load_saved(PROFILE_PATH)
	_expect(loaded.traits.size() == 3 and loaded.trait_level("sweeper") == 2 and loaded.equipped.size() == 2, "traits survive save and load")
	profile.reset_progression()
	_expect(profile.traits.is_empty() and profile.equipped.is_empty(), "a new career starts without traits")
	DirAccess.remove_absolute(ProjectSettings.globalize_path(PROFILE_PATH))
	var avulso: CafProfile = CafProfile.new()
	avulso.traits = {"sweeper": {"level": 3, "progress": 0}}
	avulso.equipped = PackedStringArray(["sweeper"])
	_expect(avulso.build_attributes().traits.is_empty(), "traits only fight in the career")


func _test_bout_stats() -> void:
	var stats: BoutStats = BoutStats.new()
	stats.attempted(0, "takedown")
	stats.completed(0, "takedown", "NEUTRAL")
	stats.completed(0, "takedown", "CLINCH_OVERUNDER")
	stats.completed(1, "pass", "GROUND_HALFGUARD")
	stats.completed(1, "pass", "GROUND_OPENGUARD")
	stats.blocked(0, "pass")
	_expect(stats.count(0, "takedown_far") == 1 and stats.count(0, "takedown_clinch") == 1, "takedowns split by distance and clinch")
	_expect(stats.count(1, "pass_pressure") == 1 and stats.count(1, "pass_speed") == 1, "passes split by style")
	_expect(stats.count(0, "guard_retained") == 1 and stats.count(0, "blocks") == 1, "a stopped pass is guard retention")
	stats.chase_started(1, "sub_choke")
	stats.chase_tick(0.3, 2.0)
	stats.chase_ended("escape")
	_expect(stats.count(1, "choke_scored") == 1 and stats.count(0, "sub_escaped") == 1, "a real choke attack and its escape")
	stats.chase_started(0, "sub_arm")
	stats.chase_tick(1.0, 1.0)
	stats.chase_ended("tapout")
	_expect(stats.count(0, "arm_scored") == 3, "a finish counts 3")
	stats.finish(0, "submission", false, PackedInt32Array([1, 0]))
	_expect(stats.count(0, "sub_wins") == 1 and stats.count(0, "comeback_wins") == 1 and stats.count(0, "full_time_bouts") == 0, "result counters")
	_expect(stats.count(1, "hold_seconds") == 2 and stats.lines(0)[0] == "TAKEDOWNS  2 / 1", "hold time and post-fight lines")


func _test_ibjjf_per_fighter() -> void:
	var points: IbjjfMatch = IbjjfMatch.new()
	var quick: GrapplingAttributes = GrapplingAttributes.new()
	quick.traits = {"quick_stabilizer": 3}
	IbjjfMatch.apply_traits(points, quick, GrapplingAttributes.new())
	var sample: IbjjfMatch.Sample = IbjjfMatch.Sample.new()
	sample.state = "GROUND_SIDECTRL"
	sample.blue_top = true
	sample.initiator = 0
	sample.serial = 1
	points.observe(sample, 0.0)
	for frame: int in range(130):
		points.observe(sample, 1.0 / 60.0)
	_expect(points.cards[0].points == 2 and points.banked[0] == 1, "QUICK STABILIZER banks the takedown in 2 s")
	var other: IbjjfMatch = IbjjfMatch.new()
	IbjjfMatch.apply_traits(other, GrapplingAttributes.new(), GrapplingAttributes.new())
	other.observe(sample, 0.0)
	for frame: int in range(130):
		other.observe(sample, 1.0 / 60.0)
	_expect(other.cards[0].points == 0, "without it 3 s are needed")
	var mine: IbjjfScoring.Card = IbjjfScoring.Card.new()
	var theirs: IbjjfScoring.Card = IbjjfScoring.Card.new()
	theirs.advantages = 1
	_expect(IbjjfScoring.behind(mine, theirs) and not IbjjfScoring.behind(theirs, mine), "behind on advantages")


func _test_game_plans() -> void:
	var wrestler: GamePlan = GamePlan.for_archetype("wrestler")
	var guard: GamePlan = GamePlan.for_archetype("guard_player")
	_expect(wrestler.weight("takedown") > 2.0 and wrestler.weight("guard_pull") < 0.2, "wrestlers shoot, never pull")
	_expect(guard.weight("guard_pull") > 2.0 and guard.is_core("sweep"), "guard players pull and sweep")
	_expect(GamePlan.for_archetype("leg_locker").is_core("sub_leg"), "leg lockers live on the legs")
	_expect(GamePlan.for_archetype("").weight("takedown") == 1.0, "no archetype: the neutral CPU")
	var pushed: GamePlan = GamePlan.for_archetype("wrestler", {"leg_locker": 3})
	_expect(is_equal_approx(pushed.weight("sub_leg"), wrestler.weight("sub_leg") * 1.5), "a gold trait pushes its tag by 50%")
	for id: String in CafArchetype.ids():
		_expect(GamePlan.summary(id) != GamePlan.summary(""), "%s has a scouting line" % id)


func _test_brain_reading() -> void:
	var random: RandomNumberGenerator = RandomNumberGenerator.new()
	random.seed = 5
	var brain: OpponentBrain = OpponentBrain.new(3, random, GamePlan.for_archetype("wrestler"))
	var view: OpponentBrain.BoutView = OpponentBrain.BoutView.new()
	view.own_track = "A"
	view.stabilizing = true
	_expect(brain.should_hold("GROUND_SIDECTRL", view), "holds a scoring position until it counts")
	view.stabilizing = false
	view.points_rules = true
	view.score_diff = 20
	view.time_left_share = 0.1
	_expect(brain.should_hold("GROUND_SIDECTRL", view) and brain.reserve(view) > OpponentBrain.RESERVE, "ahead late it rides the lead and keeps more gas")
	view.stall_share = 0.8
	_expect(not brain.should_hold("GROUND_SIDECTRL", view), "but moves before the stalling call")
	view.score_diff = -20
	_expect(brain.reserve(view) == OpponentBrain.REST_RATIO, "behind late it empties the tank")
	_expect(OpponentBrain.act_chance(0.35, OpponentBrain.RESERVE) < 0.01 and OpponentBrain.act_chance(0.9, OpponentBrain.RESERVE) > 0.99, "keeps a reserve to defend with")
	var routes: Dictionary = GrapplingArena._routes_for_track("NEUTRAL", "A")
	var counts: Dictionary = {}
	view = OpponentBrain.BoutView.new()
	for i: int in range(300):
		var slot: String = brain.choose_slot(routes, "NEUTRAL", _attrs("wrestler"), 1.0, 1.0, view)
		counts[slot] = int(counts.get(slot, 0)) + 1
	_expect(int(counts.get("takedown", 0)) > 120, "a wrestler shoots most of the time from standing (%s)" % str(counts))
	var stats: BoutStats = BoutStats.new()
	view.stats = stats
	view.me = 1
	var before: float = brain.slot_weight("takedown", "NEUTRAL", _attrs("wrestler"), 1.0, 1.0, routes["takedown"], view)
	for i: int in range(3):
		stats.blocked(0, "takedown")
	var after: float = brain.slot_weight("takedown", "NEUTRAL", _attrs("wrestler"), 1.0, 1.0, routes["takedown"], view)
	_expect(after < before * 0.5, "after three sprawls it changes plan")
	var underneath: OpponentBrain.BoutView = OpponentBrain.BoutView.new()
	underneath.own_track = "B"
	_expect(
		is_equal_approx(
			brain._situation(RouteTags.GUARD_RECOVERY, "GROUND_MOUNT", underneath),
			brain._situation(RouteTags.GUARD_RECOVERY, "GROUND_HALFGUARD", underneath) * 2.5
		),
		"under the mount, escaping comes first"
	)


func _test_sim_runs() -> void:
	var first: BoutSim = BoutSim.run(_attrs("wrestler"), "wrestler", _attrs("guard_player"), "guard_player", 99)
	var again: BoutSim = BoutSim.run(_attrs("wrestler"), "wrestler", _attrs("guard_player"), "guard_player", 99)
	_expect(first.over and first.winner in [0, 1] and first.method != "", "a simulated bout ends with a winner")
	_expect(first.winner == again.winner and first.method == again.method and first.serial == again.serial, "the same seed repeats the bout")
	var tried: int = 0
	for side: int in range(2):
		for tag: String in first.stats.attempts[side]:
			tried += int(first.stats.attempts[side][tag])
	_expect(tried > 5, "both fighters act (%d attempts)" % tried)
	_expect(BoutSim.clip_seconds("MD100_00") > 0.5 and BoutSim.clip_seconds("missing") == BoutSim.DEFAULT_CLIP_SECONDS, "clip lengths load")


func _test_sim_realism() -> void:
	## Better fighters win; each archetype plays its own game.
	var strong_wins: int = 0
	var bouts: int = 10
	var tags: Dictionary = {"wrestler": {}, "guard_player": {}, "leg_locker": {}}
	for n: int in range(bouts):
		var strong_first: bool = n % 2 == 0
		var sim: BoutSim = BoutSim.run(
			_attrs("pressure_passer", 82 if strong_first else 60), "pressure_passer",
			_attrs("pressure_passer", 60 if strong_first else 82), "pressure_passer", 1000 + n
		)
		if sim.winner == (0 if strong_first else 1):
			strong_wins += 1
	_expect(strong_wins >= 8, "an 82 beats a 60 of the same style (%d / %d)" % [strong_wins, bouts])
	for id: String in tags:
		for n: int in range(8):
			var sim: BoutSim = BoutSim.run(_attrs(id), id, _attrs("pressure_passer"), "pressure_passer", 2000 + n)
			for tag: String in sim.stats.attempts[0]:
				tags[id][tag] = int(tags[id].get(tag, 0)) + int(sim.stats.attempts[0][tag])
	_expect(int(tags["wrestler"].get("takedown", 0)) > int(tags["guard_player"].get("takedown", 0)), "wrestlers shoot more than guard players")
	_expect(int(tags["guard_player"].get("sweep", 0)) + int(tags["guard_player"].get("guard_pull", 0)) > int(tags["wrestler"].get("guard_pull", 0)), "guard players play from the bottom")
	_expect(int(tags["leg_locker"].get("sub_leg", 0)) + int(tags["leg_locker"].get("entry", 0)) > int(tags["wrestler"].get("sub_leg", 0)) + int(tags["wrestler"].get("entry", 0)) + 1, "leg lockers attack the legs (%s)" % str(tags["leg_locker"]))


func _test_archetype_balance() -> void:
	## Every style beats the field 35-65% of the time at the same overall,
	## about 45% of bouts end by submission and the rest on close points
	## (operator 01/12/2026). Fixed seeds, BALANCE_BOUTS per pairing and corner
	## (100 bouts per style: about ±5% of noise; tools/sim_matchups.gd for more).
	var ids: PackedStringArray = CafArchetype.ids()
	var won: Dictionary = {}
	var subs: int = 0
	var bouts: int = 0
	var points: int = 0
	for i: int in range(ids.size()):
		for j: int in range(ids.size()):
			if i == j:
				continue
			for n: int in range(BALANCE_BOUTS):
				var sim: BoutSim = BoutSim.run(_attrs(ids[i]), ids[i], _attrs(ids[j]), ids[j], hash("%d-%d-%d" % [i, j, n]))
				bouts += 1
				points += sim.points.cards[0].points + sim.points.cards[1].points
				subs += int(sim.method == "submission")
				if sim.winner >= 0:
					var who: String = ids[i] if sim.winner == 0 else ids[j]
					won[who] = int(won.get(who, 0)) + 1
	for id: String in ids:
		var share: float = float(won.get(id, 0)) / (BALANCE_BOUTS * 2 * (ids.size() - 1))
		_expect(share >= 0.35 and share <= 0.65, "%s wins %d%% against the field" % [id, roundi(share * 100.0)])
	var sub_share: float = float(subs) / bouts
	_expect(sub_share > 0.3 and sub_share < 0.6, "about 45%% of bouts end by submission (%d%%)" % roundi(100.0 * sub_share))
	_expect(float(points) / bouts < 9.0, "close scores (%.1f points per bout)" % (float(points) / bouts))


func _test_tournament_rivals() -> void:
	var event: CareerCalendar.CareerEvent = CareerCalendar.CareerEvent.new()
	event.id = "test-open"
	event.org = "IBJJF"
	event.stars = 1
	event.bracket_size = 8
	event.ruleset = "ibjjf_open"
	var cup: CareerTournament = CareerTournament.create(event, 70, "Test Gym")
	var rival: CareerTournament.Entrant = cup.entrants[1]
	_expect(rival.archetype in CafArchetype.ids(), "rivals are CAF archetypes")
	_expect(CafArchetype.overall(rival.ratings()) == rival.overall, "rival ratings match the overall")
	_expect(rival.attributes().traits.size() <= 1, "Open rivals carry at most one trait")
	for id: String in rival.traits:
		_expect(int(rival.traits[id]) == 1 and FighterTraits.natural_to(id, rival.archetype), "Open traits are natural bronze")
	var same: CareerTournament = CareerTournament.create(event, 70, "Test Gym")
	_expect(same.entrants[3].name == cup.entrants[3].name and same.entrants[3].traits == cup.entrants[3].traits, "the bracket is seeded by the event")
	cup.record_player(true, "submission")
	same.record_player(true, "submission")
	_expect(cup.current_round() == same.current_round() and cup.npc_methods.size() == 3, "the other bouts are simulated and repeatable")
	event.invite_only = true
	event.bracket_size = 2
	var card: CareerTournament = CareerTournament.create(event, 80, "Test Gym")
	_expect(card.entrants[1].traits.size() >= 1, "main-card rivals bring traits")


func _test_career_results() -> void:
	var state: CareerState = CareerState.new_career()
	var profile: CafProfile = CafProfile.new()
	profile.career_build = true
	profile.archetype_id = "guard_player"
	profile.traits = {"sweeper": {"level": 1, "progress": 6}, "tournament_grinder": {"level": 3, "progress": 0}, "crowd_favorite": {"level": 3, "progress": 0}}
	profile.equipped = PackedStringArray(["tournament_grinder", "crowd_favorite"])
	_expect(state.trait_slots() == 2, "two slots at the start")
	var event: CareerCalendar.CareerEvent = CareerCalendar.CareerEvent.new()
	event.id = "test-final"
	event.org = "IBJJF"
	event.stars = 4
	event.bracket_size = 2
	event.ruleset = "ibjjf_open"
	event.name = "Test Grand Slam"
	var cup: CareerTournament = CareerTournament.create(event, 70, "Test Gym")
	var stats: BoutStats = BoutStats.new()
	stats.add(0, "sweep", 3)
	var fatigue: int = state.monthly_fatigue
	var summary: CareerResults.Summary = CareerResults.apply_bout(state, event, cup, true, "submission", 4, "Rival", profile, stats)
	_expect(state.monthly_fatigue - fatigue == 7, "TOURNAMENT GRINDER III: 7 fatigue instead of 10")
	_expect(profile.trait_level("sweeper") == 2 and profile.trait_progress("sweeper") == 9, "sweeps count toward SWEEPER: 9 / 8 and BOTTOM OFF 72+ reach II")
	_expect(summary.trait_lines.size() == 1 and summary.placement == 1, "the summary lists the trait progress")
	_expect(state.trait_slots() >= 4 and "first_podium" in summary.new_slots and "grand_slam_podium" in summary.new_slots, "a Grand Slam gold opens the podium slots (%d)" % state.trait_slots())
	var plain: CareerState = CareerState.new_career()
	var flat: CafProfile = CafProfile.new()
	var flat_cup: CareerTournament = CareerTournament.create(event, 70, "Test Gym")
	var base: CareerResults.Summary = CareerResults.apply_bout(plain, event, flat_cup, true, "submission", 4, "Rival", flat, BoutStats.new())
	_expect(summary.followers > base.followers, "CROWD FAVORITE adds followers")
	var restored: CareerState = CareerState.from_dict(state.to_dict())
	_expect(restored.trait_slots() == state.trait_slots() and restored.milestones == state.milestones, "milestones are saved")
