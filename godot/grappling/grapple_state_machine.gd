class_name GrappleStateMachine
extends RefCounted
## Pure no-gi grappling state machine (positions, A/B roles, reversal windows).
##
## Mirrors 0x82c5f948 (position state), 0x82b9a478 / 0x82ba8618 (A/B role link),
## YATR 0x92 (role swap), and 0x82dcf808 (reversal window threshold in frames).

enum DefenseOutcome {
	NONE = 0,
	BLOCK = 1,
	WRONG_DIRECTION = 2,
	REVERSAL = 3,
}

var current_state: String = "NEUTRAL"
var role_a_fighter_id: int = 0
var active_transition: Dictionary = {}
var transition_frame: int = 0
var stamina_a: StaminaPool
var stamina_b: StaminaPool


func _init(p_stamina_a: StaminaPool = null, p_stamina_b: StaminaPool = null) -> void:
	stamina_a = p_stamina_a if p_stamina_a != null else StaminaPool.new()
	stamina_b = p_stamina_b if p_stamina_b != null else StaminaPool.new()


func begin_transition(technique: Dictionary, initiator_id: int) -> bool:
	## Start a grappling transition if idle and start_state matches current_state.
	if not active_transition.is_empty():
		return false
	var expected_start: String = str(technique.get("start_state", ""))
	if expected_start != "" and expected_start != current_state:
		return false
	active_transition = technique.duplicate()
	transition_frame = 0
	role_a_fighter_id = initiator_id
	var pool: StaminaPool = stamina_a if initiator_id == 0 else stamina_b
	var max_drain: float = float(technique.get("max_stamina_drain_ground", 0.0))
	pool.apply_drain(12.0, max_drain)
	return true


func evaluate_defense(input_matches_direction: bool, duration_frames: int = 40) -> int:
	## Evaluate transition defense/reversal against wdat+0x60 >> 25 (0x82dcf808).
	if active_transition.is_empty():
		return DefenseOutcome.NONE
	if not input_matches_direction:
		return DefenseOutcome.WRONG_DIRECTION
	var rev_window: Variant = active_transition.get("reversal_window_frames", null)
	if rev_window != null and transition_frame <= int(rev_window):
		active_transition.clear()
		role_a_fighter_id = 1 - role_a_fighter_id
		return DefenseOutcome.REVERSAL
	if transition_frame < duration_frames:
		active_transition.clear()
		return DefenseOutcome.BLOCK
	return DefenseOutcome.NONE


func step_frame(duration_frames: int = 40) -> bool:
	## Advance one 60 fps frame; returns true when a transition completes.
	if active_transition.is_empty():
		return false
	transition_frame += 1
	if transition_frame < duration_frames:
		return false
	var next_state: Variant = active_transition.get("end_state", null)
	if next_state != null and str(next_state) != "":
		current_state = str(next_state)
	if bool(active_transition.get("inverts_role", false)):
		role_a_fighter_id = 1 - role_a_fighter_id
	active_transition.clear()
	transition_frame = 0
	return true
