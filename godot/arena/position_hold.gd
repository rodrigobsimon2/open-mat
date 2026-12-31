class_name PositionHold
extends RefCounted
## Holding the position on the ground with R2 held, as in the original: the
## guard lock, the half guard lock, hand in hand on top of side control
## (operator 06/12/2026 on the Mac, after a first try on ✕: "bloquear
## posição com R2 ... não está com o clipe de fechar cadeado de guarda, dar
## mão com mão").
## Captured on the running original while the operator held R2 (hold1,
## 06/12/2026, tools/clip_match): the holder plays a clip of his own and the
## other fighter stays in the idle; HB065 under the guard clinch, HE065 under
## the half guard clinch, HG080 under side control, HG070 on top of it. The
## other positions' entries are the same families (X070 / X080, and X060 /
## X065 in the clinch positions), not seen running.
## Prototype rule, not read from the original: while R2 is held, Red's
## transitions are blocked as soon as the R2 window opens (TransitionDefense,
## the original's paired _01 block where one was measured), each block paid
## as an R2 block, and holding itself costs stamina every second; the holder
## starts no move of his own. With the stamina gone the block fails as R2's does.
## Example (each frame, ArenaControls.poll):
##   if PositionHold.blocks(PositionHold.pressed(), arena.pending_from, arena.transition_by_red, arena.defense_window_open()):
##       TransitionDefense.defend(arena)

## Hold clip of the fighter on top and of the one underneath, per position
## (preset position_hold, one track: "<clip>_A" on whoever holds).
# Plain arrays: typed packed-array values in a constant read back garbage (Godot 4.7.2).
const HOLD_CLIPS: Dictionary = {
	"GROUND_OPENGUARD": ["HA070_00", "HA080_00"],
	"GROUND_OPENGUARDCLINCH": ["HB060_00", "HB065_00"],
	"GROUND_HALFGUARD": ["HD070_00", "HD080_00"],
	"GROUND_HALFGUARDCLINCH": ["HE060_00", "HE065_00"],
	"GROUND_SIDECTRL": ["HG070_00", "HG080_00"],
	"GROUND_MOUNT": ["HJ070_00", "HJ080_00"],
	"GROUND_MOUNTCLINCH": ["HK060_00", "HK065_00"],
}
const KNEELING_GUARD: String = "GROUND_OPENGUARD"
const BLEND_SEC: float = 0.25
const BUTTON_ACTION: String = "grapple_block"
## Stamina per second while holding, before GrapplingEffort.defense_cost
## scales it by conditioning and defense (1.6x for a 0 rating, 0.4x for 100).
const COST_PER_SECOND: float = 1.5


static func pressed() -> bool:
	## R2 held (a tap still blocks a running move, ArenaControls._poll_block).
	return Input.is_action_pressed(BUTTON_ACTION)


static func hold_clip(state: String, on_top: bool) -> String:
	## The holder's own loop; "" where the original has none.
	## Example: hold_clip("GROUND_SIDECTRL", true) -> "HG070_00"
	var pair: Array = HOLD_CLIPS.get(state, [])
	if pair.is_empty():
		return ""
	return pair[0] if on_top else pair[1]


static func applies_to(state: String) -> bool:
	## Ground positions only; standing, clinch and submissions have their own buttons.
	## Example: applies_to("GROUND_HALFGUARD") -> true
	return state.begins_with("GROUND_")


static func holding(held: bool, state: String, submission_active: bool) -> bool:
	## The blue fighter holds while R2 is down in a ground position outside a submission.
	return held and applies_to(state) and not submission_active


static func blocks(held: bool, from_state: String, by_red: bool, window_open: bool) -> bool:
	## A running transition of Red's from a ground position the holder still holds.
	## Example: blocks(true, "GROUND_OPENGUARD", true, true) -> true
	return held and by_red and window_open and applies_to(from_state)


static func cost(attributes: GrapplingAttributes, delta: float) -> float:
	## Stamina spent holding for `delta` seconds.
	return GrapplingEffort.defense_cost(attributes, COST_PER_SECOND) * delta


static func track_for(arena: GrapplingArena, red: bool) -> String:
	## The holder's clip track in this position and side ("" where there is none).
	## Example: Blue on top of side control -> "HG070_00_A"
	var state: String = arena.state_machine.current_state
	var blue_on_top: bool = arena.blue_track == "A"
	var clip: String = hold_clip(state, blue_on_top != red)
	if clip == "":
		return ""
	return arena.turtle_side.idle_for(state, clip) + "_A"


static func rig_of(arena: GrapplingArena, red: bool) -> FighterRig:
	return arena.fighter_b if red else arena.fighter_a


static func leaves_guard_open(arena: GrapplingArena) -> bool:
	## The legs are open, whoever is on top is on both knees in them and the one underneath is not
	## holding: time to pass or stand up (IbjjfMatch, stalling).
	if arena.state_machine.current_state != KNEELING_GUARD:
		return false
	return not is_playing(arena, arena.blue_track == "A")


static func is_playing(arena: GrapplingArena, red: bool) -> bool:
	## The fighter is in his hold loop.
	var track: String = track_for(arena, red)
	return track != "" and rig_of(arena, red).current_clip() == track


static func hold(arena: GrapplingArena, red: bool, delta: float) -> void:
	## One frame of holding: the holder's own loop (the other fighter stays in
	## the idle, as captured) and the stamina it costs.
	var track: String = track_for(arena, red)
	var rig: FighterRig = rig_of(arena, red)
	if track != "" and rig.current_clip() != track:
		# Operator 31/12/2026: HB065 over UG_IDLE_GUARD_DOWN split the pair until R2 was released.
		if arena.ground.leave_bank_idle():
			var state: String = arena.state_machine.current_state
			var idle: String = arena.turtle_side.idle_for(state, GrapplingArena.idle_clip(state))
			arena._play_paired_aligned(idle, true, false, arena.blue_track, BLEND_SEC)
		MirrorBaker.ensure([arena.fighter_a, arena.fighter_b], track.trim_suffix("_A"))
		switch(rig, track)
	var attributes: GrapplingAttributes = arena.attributes_b if red else arena.attributes_a
	var pool: StaminaPool = arena.state_machine.stamina_b if red else arena.state_machine.stamina_a
	pool.apply_drain(cost(attributes, delta), GrapplingEffort.max_stamina_drain_ratio(attributes))


static func release(arena: GrapplingArena, red: bool) -> bool:
	## Back from the hold loop to the position's idle; false when not holding.
	if not is_playing(arena, red):
		return false
	var track: String = arena._clip_track
	if red:
		track = GrapplingArena._other_track(track)
	switch(rig_of(arena, red), arena.active_clip + "_" + track)
	return true


static func switch(rig: FighterRig, clip: String) -> void:
	## Change clip blending in world space, as the paired transitions do. The
	## player's own crossfade started from the pose LiveMirror had already
	## mirrored and mirrored it again: on the mirrored side of side control
	## the hold jumped 0.72 m (operator 06/12/2026: "de um lado funciona, do
	## outro fica saltando").
	var visible: Array[Transform3D] = rig.snapshot_world_pose()
	rig.crossfade_to(clip, true, 0.0)
	rig.blend_from_world(visible, BLEND_SEC)
