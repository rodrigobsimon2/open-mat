extends SceneTree
## Crowd: voltage meter rules (sys/voltage, 0x82bdf430), exported config and
## libraries (sys/aud_config, audience_comp.mpc), and the crowd in the arena.
## Evidence: docs/torcida.md.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_voltage_rules()
	_test_transition_kinds()
	_test_config_and_libraries()
	await _test_crowd_in_arena()
	print("Godot crowd tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_voltage_rules() -> void:
	var voltage: CrowdVoltage = CrowdVoltage.new()
	_expect(voltage.idle_state() == 1, "calm crowd plays state 1 (x001, least motion)")
	voltage.react(CrowdVoltage.BIG)
	_expect(
		is_equal_approx(voltage.value, CrowdVoltage.BASELINE + 20.0), "type 7 adds 20 (table 0xec)"
	)
	voltage.react(CrowdVoltage.MAX)
	_expect(voltage.value == CrowdVoltage.TOP, "type 1 sets the meter to its value (clamped)")
	_expect(voltage.idle_state() == 4, "top band plays state 4 (x031)")
	voltage.react(CrowdVoltage.RESET)
	_expect(voltage.value == 0.0, "type 0 resets the meter")
	voltage.react(CrowdVoltage.FINISH)
	_expect(voltage.celebrating(), "type 9 starts the hold")
	voltage.advance(5.0)
	_expect(voltage.value == CrowdVoltage.TOP, "meter stays at the top during the hold")
	voltage.advance(20.0)
	_expect(not voltage.celebrating(), "hold ends after 1000 frames")
	voltage.advance(1000.0)
	_expect(is_equal_approx(voltage.value, CrowdVoltage.BASELINE), "meter decays to the baseline")
	_expect(
		CrowdVoltage.reaction_state(CrowdVoltage.SMALL) == 7, "small reaction -> state 7 (col 6)"
	)


func _test_transition_kinds() -> void:
	_expect(
		CrowdVoltage.kind_for_transition("GROUND_MOUNT", "SUBMIT_ARMBAR_A") == CrowdVoltage.BIG,
		"submission attempt is a big reaction"
	)
	_expect(
		CrowdVoltage.kind_for_transition("NEUTRAL", "GROUND_OPENGUARD") == CrowdVoltage.MEDIUM,
		"takedown (standing -> ground) is a medium reaction"
	)
	_expect(
		CrowdVoltage.kind_for_transition("GROUND_OPENGUARD", "GROUND_SIDE") == CrowdVoltage.SMALL,
		"ground transition is a small reaction"
	)


func _test_config_and_libraries() -> void:
	var config: Dictionary = (
		JSON.parse_string(FileAccess.get_file_as_string(Crowd.CONFIG_PATH)) as Dictionary
	)
	_expect(config != null, "crowd.json readable")
	_expect((config["people"] as Dictionary).size() == 12, "12 original people")
	_expect((config["state_columns"] as Array).size() == 14, "14 seated states")
	for skeleton: String in ["male", "female"]:
		var library: AnimationLibrary = (
			load(Crowd.ASSET_ROOT + "crowd_%s.res" % skeleton) as AnimationLibrary
		)
		_expect(library != null, "%s library loads" % skeleton)
		var missing: int = 0
		for person: String in config["people"]:
			if str((config["people"] as Dictionary)[person]["skeleton"]) != skeleton:
				continue
			for row: Variant in (config["groups"] as Dictionary)[person]:
				for cell: Array in (config["rows"] as Dictionary)[str(int(row))]:
					for clip: String in cell:
						if clip != "" and not library.has_animation(clip):
							missing += 1
		_expect(
			missing == 0,
			"%s library has every clip its rows use (missing %d)" % [skeleton, missing]
		)
	var seated: Animation = (
		(load(Crowd.ASSET_ROOT + "crowd_male.res") as AnimationLibrary).get_animation("A001")
	)
	var bip: int = seated.find_track(NodePath("Skeleton3D:Bip"), Animation.TYPE_POSITION_3D)
	_expect(
		bip >= 0 and seated.position_track_interpolate(bip, 0.5).y < 0.6,
		"A001 is seated (Bip below 0.6 m)"
	)


func _test_crowd_in_arena() -> void:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	root.add_child(arena)
	await process_frame
	await process_frame
	var crowd: Crowd = arena.get_node_or_null("Crowd") as Crowd
	_expect(crowd != null, "MatchPresence installs the crowd")
	if crowd == null:
		arena.queue_free()
		return
	var seats: int = Crowd.seats(arena).size()
	_expect(seats >= 60 and seats <= 120, "few, spaced bowl seats (%d)" % seats)
	_expect(
		crowd.fans.size() >= 8 and crowd.fans.size() < seats * 0.5,
		"small UFC BJJ audience, tennis-like (%d of %d)" % [crowd.fans.size(), seats]
	)
	var fan: Crowd.Fan = crowd.fans[0]
	var to_center: Vector3 = -fan.root.global_position
	to_center.y = 0.0
	var facing: Vector3 = fan.root.global_basis.z
	facing.y = 0.0
	_expect(facing.normalized().dot(to_center.normalized()) > 0.95, "fans face the mat")
	_expect(fan.player.is_playing(), "fans play a clip")
	var before: int = crowd.reactions_played
	crowd.react(CrowdVoltage.BIG)
	_expect(crowd.reactions_played > before, "a reaction plays its sys/voltage sound")
	var quiet: int = crowd.reactions_played
	crowd.react(CrowdVoltage.SMALL)
	_expect(crowd.reactions_played == quiet, "small moments stay silent (quiet UFC BJJ crowd)")
	var reacting: int = crowd.fans.filter(func(f: Crowd.Fan) -> bool: return f.one_shot).size()
	_expect(reacting > 0, "part of the crowd plays the one-shot reaction (%d)" % reacting)
	arena.bout_finished = true
	await physics_frame
	await physics_frame
	_expect(crowd.voltage.celebrating(), "bout end starts the celebration hold")
	var finishing: int = (
		crowd
		. fans
		. filter(func(f: Crowd.Fan) -> bool: return f.state in CrowdVoltage.FINISH_STATES)
		. size()
	)
	_expect(finishing == crowd.fans.size(), "every fan switches to a finish state")
	arena.queue_free()
	await process_frame
