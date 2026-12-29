class_name TransitionDefense
extends RefCounted
## R2 block of the opponent's running transition: the window it is open and
## what blocking does (sprawl to the front headlock, or stay in the position).
## The block plays the original's paired `_01` (0x82dc9680 +0x4c = 1) and
## R2 + RS reverses with `_02` (0x82e62378 -> 0x82e61fa8), 05/12/2026.

const DEFENSE_WINDOW_FRAMES: int = 18
## Measured by tools/measure_transition_defense.gd.
const DATA_PATH: String = "res://assets/transition_defense.json"
const BLOCK_SLOT: String = "block"
const REVERSAL_SLOT: String = "reversal"
## Frames to tell a tap of R2 from holding it. Calibration.
const SPRAWL_WAIT_FRAMES: int = 8
static var _cache: Dictionary = {}
## Holds and releases are not transitions: R2 cannot block them.
const HOLD_SLOTS: PackedStringArray = ["sub", "sub_alt", "sub_third", "sub_fourth", "sub_page2", "sub_page2_alt", "sub_page2_third", "sub_page2_fourth", "escape", "counter", "block", "reversal"]  # ControlScheme.SUB_SLOTS, escape, OriginalRoutes.COUNTER_SLOT


static func key(state: String, track: String, clip: String) -> String:
	## Lookup key of tools/measure_transition_defense.gd. key("GROUND_MOUNT", "B", "HJ228_00")
	return "%s|%s|%s" % [state, track, clip]


static func window_open(arena: GrapplingArena) -> bool:
	## Blocks fit between frame 4 and the rating/stamina window; holds cannot be blocked.
	return (
		arena.is_transitioning
		and arena.pending_slot not in HOLD_SLOTS
		and arena.transition_frames >= 4
		and arena.transition_frames <= window_frames(arena)
	)


static func window_frames(arena: GrapplingArena) -> int:
	var by_red: bool = arena.transition_by_red
	var machine: GrappleStateMachine = arena.state_machine
	return arena.pending_range_frames + window_for(
		arena.attributes_b if by_red else arena.attributes_a,
		arena.attributes_a if by_red else arena.attributes_b,
		(machine.stamina_b if by_red else machine.stamina_a).ratio(),
		(machine.stamina_a if by_red else machine.stamina_b).ratio(),
		arena.pending_tag,
		arena.pending_from
	)


static func window_for(
	attacker: GrapplingAttributes,
	defender: GrapplingAttributes,
	attacker_ratio: float,
	defender_ratio: float,
	tag: String,
	from_state: String
) -> int:
	## Frames the defender has to block: the tag's area ratings and stamina
	## (shared with BoutSim). Equal 50s at full stamina give 18 frames.
	var attack: float = attacker.attack_score(tag, from_state) * attacker_ratio
	var defense: float = defender.defense_score(tag, from_state) * defender_ratio
	return clampi(roundi(DEFENSE_WINDOW_FRAMES + (defense - attack) * 40.0), 7, 32)


static func press(arena: GrapplingArena, reverse: bool, in_time: bool = false) -> void:
	## The player pressed R2. Against a shot from a distance the answer waits a moment to see whether
	## he keeps it held: held, he sprawls and takes the head; let go, he sprawls and both stand up again
	## (operator 28/12/2026: "o 24 muito bom, pode colocar caso não seguremos o R2").
	if stuffs_takedown(arena) and arena.state_machine.current_state == "NEUTRAL":
		arena.sprawl_wait = SPRAWL_WAIT_FRAMES
	else:
		defend(arena, reverse, false, in_time)


static func wait_sprawl(arena: GrapplingArena) -> void:
	## Each frame until the pressed sprawl is decided.
	arena.sprawl_wait -= 1
	if arena.sprawl_wait == 0:
		defend(arena, false, not PositionHold.pressed())


static func defend(
	arena: GrapplingArena, reverse: bool = false, stand_up: bool = false, in_time: bool = false
) -> void:
	## The fighter who did not start the transition pays and blocks it: the
	## original's paired block (_01) back to the start, or, when `reverse` and
	## still early in the window (or `in_time`: R2 was, and RS has just joined it), the active
	## reversal (_02) at double cost.
	var by_red: bool = arena.transition_by_red
	var defender: GrapplingAttributes = arena.attributes_a if by_red else arena.attributes_b
	var pool: StaminaPool = arena.state_machine.stamina_a if by_red else arena.state_machine.stamina_b
	var who: String = "You" if by_red else "Red"
	var cost: float = GrapplingEffort.defense_cost(defender, 4.0, arena.pending_tag)
	if pool.current < cost:
		arena.last_defense_msg = "%s is too tired to defend the transition." % who
		return
	var answer: Dictionary = measured(arena)
	var reversing: bool = (
		reverse and answer.has("reverse") and (in_time or reversal_open(arena)) and pool.current >= cost * 2.0
	)
	arena.standing_entry.cancel()
	pool.apply_drain(cost * (2.0 if reversing else 1.0), GrapplingEffort.max_stamina_drain_ratio(defender))
	arena.bout_stats.blocked(
		0 if by_red else 1, arena.pending_tag, arena.pending_from, arena.actor_track(by_red), arena.pending_slot
	)
	arena.pending_tag = ""
	var sprawl: bool = stuffs_takedown(arena)
	if by_red:
		GamePreferences.defense_feedback(reversing and not sprawl)
	if sprawl:
		_sprawl(arena, who, stand_up)
	elif reversing:
		_reverse(arena, answer, who)
	elif answer.has("block") or arena.ground.block_clip() != "":
		_block(arena, answer, who)
	else:
		_cut_back(arena, who)


static func measured(arena: GrapplingArena) -> Dictionary:
	## The running route's _01 / _02 (assets/transition_defense.json), {} if none.
	var route: Dictionary = arena.pending_route
	return answer_for(arena.pending_from, str(route.get("actor_track", "A")), str(route.get("clip", "")))


static func answer_for(state: String, track: String, clip: String) -> Dictionary:
	var routes: Dictionary = _data().get("routes", {})
	return routes.get(key(state, track, clip), {})


static func reversal_open(arena: GrapplingArena) -> bool:
	## The reversal needs the first half of the block window (timing, 0x82e62378).
	return arena.transition_frames <= 4 + (window_frames(arena) - 4) / 2


static func can_reverse(arena: GrapplingArena) -> bool:
	## Whether R2 with RS would turn Red's move around now.
	var cost: float = GrapplingEffort.defense_cost(arena.attributes_a, 4.0, arena.pending_tag)
	return (
		reversal_open(arena)
		and not stuffs_takedown(arena)
		and measured(arena).has("reverse")
		and arena.state_machine.stamina_a.current >= cost * 2.0
	)


static func _cut_back(arena: GrapplingArena, who: String) -> void:
	## No paired block measured for this clip: straight back to the start.
	arena.last_defense_msg = (
		"%s DEFENDED THE TRANSITION! (Stays in %s)"
		% [who.to_upper(), arena.state_machine.current_state]
	)
	arena.turtle_side.side = int(arena.pending_route.get("start_side", 1))
	arena.pending_state = ""
	arena.pending_slot = ""
	arena.ground.cut_back()
	arena._enter_idle_state(arena.state_machine.current_state)


static func _block(arena: GrapplingArena, answer: Dictionary, who: String) -> void:
	arena.last_defense_msg = (
		"%s DEFENDED THE TRANSITION! (Stays in %s)"
		% [who.to_upper(), arena.state_machine.current_state]
	)
	arena.pending_state = arena.pending_from
	arena.pending_slot = BLOCK_SLOT
	arena._pending_track = arena.blue_track
	var own: String = arena.ground.block_clip()
	arena.ground.blocked(own != "")
	if own == "":
		_play_answer(arena, _from_start_side(arena, str(answer["block"]), int(answer["block_side"])), _route_track(arena))
		return
	arena.turtle_side.side = int(arena.pending_route.get("start_side", 1))
	_play_answer(arena, own, arena._clip_track)


static func _reverse(arena: GrapplingArena, answer: Dictionary, who: String) -> void:
	## The defender takes the move over: the attacker's end track is reverse_then.
	arena.last_defense_msg = "REVERSAL! %s turned the transition around." % who
	var clip: String = _from_start_side(arena, str(answer["reverse"]), int(answer["reverse_side"]))
	var attacker_then: String = str(answer["reverse_then"])
	var by_red: bool = arena.transition_by_red
	var defender_then: String = GrapplingArena._other_track(attacker_then)
	var defender_track: String = GrapplingArena._other_track(str(arena.pending_route.get("actor_track", "A")))
	var next: String = str(answer["reverse_next"])
	arena.pending_state = next
	arena.pending_slot = REVERSAL_SLOT
	arena._pending_track = defender_then if by_red else attacker_then  # Blue's end track
	arena.transition_by_red = not by_red
	arena.transition_serial += 1
	arena.pending_tag = RouteTags.tag_of(arena.pending_from, {"next": next, "then": defender_then}, defender_track)
	arena.bout_stats.attempted(1 if arena.transition_by_red else 0, arena.pending_tag)
	arena.ground.blocked(false)
	_play_answer(arena, clip, _route_track(arena))


static func _from_start_side(arena: GrapplingArena, canonical: String, end_side: int) -> String:
	## Paired variants are measured in the attack clip's native frame.
	arena.turtle_side.side = int(arena.pending_route.get("clip_side", 1))
	var clip: String = arena.turtle_side.oriented_finish(canonical)
	arena.turtle_side.side *= end_side
	return clip



static func _route_track(arena: GrapplingArena) -> String:
	## Blue's track in the route's own clips; a take of UfcGround may be playing the other.
	return str(arena.pending_route.get("blue_plays", arena._clip_track))


static func _play_answer(arena: GrapplingArena, clip: String, blue: String) -> void:
	arena.transition_frames = window_frames(arena) + 1  # closes the window
	arena._chain_clip = ""
	arena._play_paired_aligned(clip, false, false, blue)


static func _data() -> Dictionary:
	if _cache.is_empty():
		_cache = JSON.parse_string(FileAccess.get_file_as_string(DATA_PATH)) as Dictionary
	return _cache


static func stuffs_takedown(arena: GrapplingArena) -> bool:
	var state: String = arena.state_machine.current_state
	var shot: bool = arena.pending_slot == "takedown" or str(arena.pending_route.get("shown", "")) in BejjMoves.TAKEDOWNS
	return shot and ControlScheme.upright(state)


static func _sprawl(arena: GrapplingArena, who: String, stand_up: bool = false) -> void:
	arena.last_defense_msg = "SPRAWL! %s stuffed the takedown -> Front Headlock!" % who
	if stand_up:
		arena.last_defense_msg = "SPRAWL! %s stuffed the takedown. Both back on their feet." % who
	arena.ground.blocked(false)
	arena.pending_state = "NEUTRAL" if stand_up else "GROUND_SPRAWLNORMAL"
	arena.pending_slot = "sprawl"
	arena.transition_frames = window_frames(arena) + 1
	# MC101 track A ends on top: the sprawling defender (fixed 27/11/2026).
	arena._pending_track = "A" if arena.transition_by_red else "B"
	arena.turtle_side.side = int(arena.pending_route.get("start_side", 1))
	var clip: String = arena.turtle_side.oriented_finish(BejjMoves.SPRAWL if stand_up else "MC101_00")
	arena._play_paired_aligned(clip, false, false, arena._pending_track)
