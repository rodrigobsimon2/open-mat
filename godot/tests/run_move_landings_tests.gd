extends SceneTree
## Where the techniques of BeJJ leave the pair, and the pace of UFC Mobile's clips (operator
## 29/12/2026: "muitas estão caindo em guardas que não tem que cair", "As animações do UFC Mobile
## estão muito rápidas").
## Run with: ./tools/godot_test run_move_landings_tests

const PACING: GDScript = preload("res://tools/build_ufc1_ground.gd")
const SIDE: String = "GROUND_SIDECTRL"
const HALF: String = "GROUND_HALFGUARD"
const TURTLE: String = "GROUND_BACKSIDECTRL"
const MOUNT: String = "GROUND_MOUNT"
const GUARDS: PackedStringArray = ["GROUND_OPENGUARD", "GROUND_DELARIVAGUARD"]
## Position, command, technique and where it lands, with the player on top.
const LANDINGS: Array[Array] = [
	["NEUTRAL|A", "L2 + RS ↓", "BJ_2", SIDE],
	["GROUND_OPENGUARDCLINCH|B", "R1 + RS ↑", "omoplata_sweep", SIDE],
	["GROUND_OPENGUARDCLINCH|B", "L1 + RS ↓", "BJ_66", MOUNT],
	["GROUND_OPENGUARDCLINCH|B", "L1 + RS ↓", "BJ_67", MOUNT],
	["GROUND_DEEPHALFGUARD|B", "L1 + RS ↑", "BJ_81", HALF],
	["GROUND_DEEPHALFGUARD|B", "L1 + RS ↑", "BJ_84", HALF],
	["GROUND_DEEPHALFGUARD|B", "L1 + RS ↑", "BJ_85", HALF],
	["GROUND_DELARIVAGUARD|B", "RS ↑", "BJ_28", SIDE],
	["GROUND_DELARIVAGUARD|B", "RS ↓", "BJ_54", HALF],
	["GROUND_HALFGUARD|B", "L1 + RS ↓", "BJ_94", SIDE],
	["GROUND_HALFGUARD|B", "L1 + RS ↓", "BJ_98", SIDE],
	["GROUND_BACKSIDECTRL|A", "R1 + R3", "banana_split", "SUBMIT_BANANASPLIT_TURTLE"],
]
## Share of a leg between the other's two from which it counts as there, and up to which it is out.
const BETWEEN: float = 0.5
const OUT: float = 0.35
## With the hips this far to the side of the other's, the legs are beside them wherever they point.
const BESIDE_M: float = 0.6
const LEG_POINTS: int = 9
## How far behind the other's hips, towards his feet, the top's are in a guard. Over them, it is a mount.
const BEHIND_M: float = 0.15
## Quickest half second of UFC Mobile's moves, mean of the joints in m/s: 2.0 as they came, 1.47 in
## BeJJ's.
const PACE_LIMIT: float = 1.15
const PACE_FPS: float = 15.0

var _rig: FighterRig
var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_rig = FighterRig.new()
	root.add_child(_rig)
	_rig.setup(Color.WHITE)
	for library: String in ExtraMotion.LIBRARY_PATHS:
		ExtraMotion.install(_rig, library)
	_test_landings()
	_test_legs()
	_test_banana_split()
	_test_flying_attacks_stay()
	_test_single_leg_is_no_double()
	_test_nobody_loses_a_move()
	_test_choice_follows_the_move()
	_test_pass_on_the_knees()
	_test_stretch()
	_test_pace()
	print("Godot move landings tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _option(place: String, input: String, id: String) -> MoveOption:
	var table: Dictionary = MoveCatalog.commands(place.get_slice("|", 0), place.get_slice("|", 1))
	for option: MoveOption in table.get(input, []):
		if option.id == id:
			return option
	return null


func _test_landings() -> void:
	for row: Array in LANDINGS:
		var option: MoveOption = _option(row[0], row[1], row[2])
		_expect(option != null, "%s is on %s of %s" % [row[2], row[1], row[0]])
		if option == null:
			continue
		for play: Dictionary in option.plays:
			_expect(play["next"] == row[3], "%s lands in %s" % [row[2], row[3]])
			_expect(play.get("then", "A") == "A", "%s with him on top" % row[2])


## The legs of the last pose say the position: one of the top's between the other's is a half guard,
## none is the side control, both a guard. Hips over hips are a mount whatever the legs do: "tem algumas
## raspagens de guarda fechada que vieram do bejj que deveriam cair na montada" (29/12/2026).
func _test_legs() -> void:
	for card: String in BejjTable.MOVES:
		var row: Array = BejjTable.MOVES[card]
		if row[4][0] == "NEUTRAL" or row[5] != "A":
			continue
		var inside: Array[float] = _legs_inside(BejjTable.clip(card))
		var told: String = "%s in %s: %.2f and %.2f" % [card, row[4][0], inside[0], inside[1]]
		var over: float = _hips_over(BejjTable.clip(card))
		if row[4][0] == MOUNT:
			_expect(over > -BEHIND_M, "%s ends with the hips over his, %.2f m" % [card, over])
		elif row[4][0] == SIDE:
			_expect(maxf(inside[0], inside[1]) < OUT, "no leg between, " + told)
		elif row[4][0] == HALF:
			_expect(maxf(inside[0], inside[1]) >= BETWEEN, "a leg between, " + told)
			_expect(minf(inside[0], inside[1]) <= OUT, "and only one, " + told)
		elif row[4][0] in GUARDS:
			_expect(maxf(inside[0], inside[1]) >= BETWEEN, "between the legs, " + told)
			_expect(over < -BEHIND_M, "%s ends behind his hips, %.2f m" % [card, over])


func _hips_over(clip: String) -> float:
	## Metres from the other's hips to the top's, along his body towards the head.
	var end: float = _rig.anim_player.get_animation(clip + "_A").length
	_rig.pose_clip_at(clip + "_A", false, end)
	var hips: Vector2 = _at("Pelvis")
	_rig.pose_clip_at(clip + "_B", false, end)
	return (hips - _at("Pelvis")).dot((_at("Head") - _at("Pelvis")).normalized())


## How much of each of the top's legs is inside the fan the other's two open, seen from above.
func _legs_inside(clip: String) -> Array[float]:
	var end: float = _rig.anim_player.get_animation(clip + "_A").length
	_rig.pose_clip_at(clip + "_A", false, end)
	var hips: Vector2 = _at("Pelvis")
	var legs: Array[PackedVector2Array] = [_leg("L"), _leg("R")]
	_rig.pose_clip_at(clip + "_B", false, end)
	var middle: Vector2 = _at("Pelvis")
	var down: Vector2 = (middle - _at("Head")).normalized()
	if absf((hips - middle).dot(down.orthogonal())) > BESIDE_M:
		return [0.0, 0.0]
	var angles: Array[float] = []
	for side: String in ["L", "R"]:
		var shin: Vector2 = (_at(side + " Calf") + _at(side + " Foot")) / 2.0
		angles.append(down.angle_to(shin - middle))
	var shares: Array[float] = []
	for leg: PackedVector2Array in legs:
		var between: Callable = func(point: Vector2) -> bool:
			var angle: float = down.angle_to(point - middle)
			return angle > angles.min() and angle < angles.max()
		shares.append(float(Array(leg).filter(between).size()) / leg.size())
	return shares


func _leg(side: String) -> PackedVector2Array:
	## From the middle of the thigh to the foot.
	var points: PackedVector2Array = []
	for step: int in LEG_POINTS:
		var along: float = 0.4 + 1.6 * step / (LEG_POINTS - 1)
		points.append(
			(
				_at(side + " Thigh").lerp(_at(side + " Calf"), along)
				if along < 1.0
				else _at(side + " Calf").lerp(_at(side + " Foot"), along - 1.0)
			)
		)
	return points


func _at(bone: String) -> Vector2:
	var place: Vector3 = _rig.get_bone_world_position("Bip " + bone)
	return Vector2(place.x, place.z)


func _test_banana_split() -> void:
	## "O banana split não sai da meia guarda e sim do 4 apoios": in, and out of it, the turtle.
	var state: String = "SUBMIT_BANANASPLIT_TURTLE"
	_expect(_option("GROUND_HALFGUARD|B", "R1 + R3", "banana_split") == null, "not from the half")
	var ways: Array = BejjMoves.shared_routes().filter(
		func(route: Dictionary) -> bool: return route["state"] == state
	)
	_expect(ways.size() == 2, "one lets go, the other gets out")
	for route: Dictionary in ways:
		_expect(route["next"] == TURTLE, "back to the turtle")
		_expect(route["then"] == route["role"], "each on the side he was")
	var start: PackedVector3Array = PoseFit.pose(_rig, "BJ_109_ATTEMPT_00", "A", 0.0, false)
	var turtle: String = GrapplingArena.idle_clip(TURTLE)
	var off: float = INF
	for mirrored: bool in [false, true]:
		off = minf(off, PoseFit.distance(start, PoseFit.pose(_rig, turtle, "A", 0.0, mirrored)))
	_expect(off < 0.35, "it starts in the turtle, %.2f m from ours" % off)


func _test_flying_attacks_stay() -> void:
	## "Hoje é possível atacar flying triangle e flying armbar de joelho no chão o que é bom não troque".
	for guard: String in GUARDS:
		for id: String in ["jumping_triangle", "jumping_armbar"]:
			_expect(_option(guard + "|A", "R1 + R3", id) != null, "%s in %s" % [id, guard])


func _test_single_leg_is_no_double() -> void:
	var table: Dictionary = MoveCatalog.commands("NEUTRAL", "A")
	var single: Array = (table["L2 + RS ↓"] as Array).map(
		func(option: MoveOption) -> String: return option.id
	)
	_expect(single == ["BJ_2"], "the single leg alone on its command: %s" % [single])
	var double: MoveOption = _option("NEUTRAL|A", "L2 + RS ↑", MoveCatalog.POWER_DOUBLE)
	_expect(double.plays[0]["clean"]["next"] == SIDE, "the double leg still finishes clean")


func _test_nobody_loses_a_move() -> void:
	## Free until 1.0.17, the De La Riva sweep goes on free beside the trash can.
	var rookie: MoveLoadout = MoveLoadout.of_career([], {})
	var free: Array = rookie.options("GROUND_DELARIVAGUARD", "B", "RS ↑").map(
		func(option: MoveOption) -> String: return option.id
	)
	_expect(free == ["BJ_31", "BJ_28"], "both are his from the first day: %s" % [free])
	var sweeps: Array = rookie.options("GROUND_OPENGUARDCLINCH", "B", "L1 + RS ↓").map(
		func(option: MoveOption) -> String: return option.id
	)
	_expect(sweeps == ["BJ_61", "BJ_66"], "and the leg hug sweep too: %s" % [sweeps])
	for id: String in MoveCatalog.FREE:
		_expect(MoveCatalog.item(id).is_empty(), "%s is not for sale" % id)


func _test_choice_follows_the_move() -> void:
	## A career that had them on their old commands finds them on the new ones.
	var chosen: Dictionary = {
		"GROUND_HALFGUARD|B|L1 + RS ↑": "BJ_94",
		"GROUND_HALFGUARD|B|R1 + R3": "banana_split",
		"GROUND_DELARIVAGUARD|B|L1 + RS ↓": "BJ_54",
		"GROUND_OPENGUARDCLINCH|B|L2 + RS ↓": "BJ_67",
	}
	var owned: PackedStringArray = ["BJ_94", "banana_split", "BJ_54", "BJ_67"]
	var loadout: MoveLoadout = MoveLoadout.of_career(owned, chosen)
	for row: Array in [
		["GROUND_HALFGUARD", "B", "L1 + RS ↓", "BJ_94"],
		["GROUND_BACKSIDECTRL", "A", "R1 + R3", "banana_split"],
		["GROUND_DELARIVAGUARD", "B", "RS ↓", "BJ_54"],
		["GROUND_OPENGUARDCLINCH", "B", "L1 + RS ↓", "BJ_67"],
	]:
		var playing: Array[MoveOption] = loadout.active(row[0], row[1], row[2])
		_expect(playing.size() == 1 and playing[0].id == row[3], "%s goes with it" % row[3])
	_expect(chosen.size() == 4, "nothing is left on the old commands")
	var kept: Dictionary = {
		"GROUND_HALFGUARD|B|L1 + RS ↑": "BJ_94", "GROUND_HALFGUARD|B|L1 + RS ↓": "BJ_98"
	}
	MoveLoadout.of_career(["BJ_94", "BJ_98"], kept)
	_expect(kept == {"GROUND_HALFGUARD|B|L1 + RS ↓": "BJ_98"}, "a choice made there stays")


func _test_pass_on_the_knees() -> void:
	## "A toreando que temos hoje com dois joelhos no chão não é toreando é emborcada (double unders)".
	var pass_move: MoveOption = _option("GROUND_OPENGUARD|A", "RS ↓", "own")
	_expect(pass_move.title == "Double Unders Pass -> Side Control", "on the knees, double unders")
	_expect(MoveCatalog.TITLES["BJ_48"] == "Toreando Pass", "on the feet, the toreando")
	var before: String = TranslationServer.get_locale()
	TranslationServer.set_locale("pt_BR")
	_expect(LocalText.message(pass_move.title).begins_with("Emborcada"), "emborcada in Portuguese")
	TranslationServer.set_locale(before)


func _test_stretch() -> void:
	var slow: PackedFloat32Array = PACING.paced(_steady(PACING.TOP_SPEED / 2.0), 1.0)
	_expect(is_equal_approx(slow[-1], 1.0), "a slow second stays a second")
	var least: PackedFloat32Array = PACING.paced(_steady(0.0), PACING.LEAST_STRETCH)
	_expect(is_equal_approx(least[-1], PACING.LEAST_STRETCH), "or takes the least stretch")
	var quick: PackedFloat32Array = PACING.paced(_steady(PACING.TOP_SPEED * 3.0), 1.0)
	_expect(is_equal_approx(quick[-1], 3.0), "at three times the top speed it takes three")
	var clip: Animation = Animation.new()
	var track: int = clip.add_track(Animation.TYPE_POSITION_3D)
	for key: int in 5:
		clip.position_track_insert_key(track, key * 0.25, Vector3(key, 0.0, 0.0))
	clip.length = 1.0
	PACING.retime(clip, quick)
	_expect(is_equal_approx(clip.length, 3.0), "the clip goes to the new times")
	_expect(clip.track_get_key_count(track) == 5, "with every key")
	var middle: Vector3 = clip.position_track_interpolate(track, 1.5)
	_expect(middle.is_equal_approx(Vector3(2.0, 0.0, 0.0)), "and the middle in the middle")


func _steady(speed: float) -> PackedFloat32Array:
	## A second of a clip at one speed.
	var speeds: PackedFloat32Array = []
	speeds.resize(roundi(1.0 / PACING.PACED_EVERY))
	speeds.fill(speed)
	return speeds


func _test_pace() -> void:
	for clip: String in Ufc1GroundTable.MOVES:
		var quickest: float = _quickest_half_second(clip)
		_expect(quickest < PACE_LIMIT, "%s at %.2f m/s at its quickest" % [clip, quickest])


func _quickest_half_second(clip: String) -> float:
	var steps: int = int(_rig.anim_player.get_animation(clip + "_A").length * PACE_FPS)
	var speeds: Array[float] = []
	var before: PackedVector3Array = PoseFit.pose(_rig, clip, "A", 0.0, false)
	for step: int in range(1, steps + 1):
		var now: PackedVector3Array = PoseFit.pose(_rig, clip, "A", step / PACE_FPS, false)
		var travelled: float = 0.0
		for joint: int in now.size():
			travelled += now[joint].distance_to(before[joint]) / now.size()
		speeds.append(travelled * PACE_FPS)
		before = now
	var half: int = roundi(PACE_FPS / 2.0)
	var quickest: float = 0.0
	for from: int in speeds.size() - half + 1:
		var sum: float = 0.0
		for speed: float in speeds.slice(from, from + half):
			sum += speed
		quickest = maxf(quickest, sum / half)
	return quickest
