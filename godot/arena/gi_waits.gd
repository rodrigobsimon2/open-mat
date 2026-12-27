class_name GiWaits
extends RefCounted
## How the pair waits between two moves of a gi bout: in the grips of BeJJ's own waits, still for a few
## seconds and then fighting for the grips, and how each stops the other's move with a defence card
## (operator 27/12/2026: "Temos que usar todas as animações do BEJJ, tem varias de bloquear pegada,
## collar tie ainda é o collar tie do nogi"). A position BeJJ has no wait for keeps the game's idle.
## Which clip belongs to which position: tools/gi_ground_table.gd, measured by tools/measure_gi_ground.gd.
## Example: GiWaits.clip("GROUND_SPIDERGUARD", 1) -> "GI_WAIT_SPIDERGUARD"

## Seconds of calm before the next fight for the grips.
const CALM_SEC: Vector2 = Vector2(2.0, 5.0)

## A fight for the grips, or a defence, is playing over the wait.
var busy: bool = false
var _rng: RandomNumberGenerator
var _calm_left: float = CALM_SEC.y


func _init(rng: RandomNumberGenerator) -> void:
	_rng = rng


static func row(state: String) -> Dictionary:
	return UfcGround.gi_data().get("waits", {}).get(state, {})


static func clip(state: String, side: int) -> String:
	## The calm wait, on the side the pair is on; "" where the game's idle stays.
	var wait: Dictionary = row(state)
	return "" if wait.is_empty() else UfcGround.oriented(str(wait["clip"]), side * int(wait["side"]) < 0)


static func like(state: String) -> String:
	## The game's position that one of the gi's is filmed as.
	## Example: GiWaits.like("GROUND_SPIDERGUARD") -> "GROUND_OPENGUARD"
	return str(UfcGround.gi_data().get("like", {}).get(state, state))


static func defences(state: String, track: String) -> Array:
	## [{clip, side}] of the fighter on `track` in `state`.
	return (UfcGround.gi_data().get("blocks", {}).get(state, {}) as Dictionary).get(track, [])


func settle() -> void:
	busy = false
	_calm_left = _rng.randf_range(CALM_SEC.x, CALM_SEC.y)


func advance(arena: GrapplingArena, delta: float) -> void:
	## One frame with no move running.
	if busy or arena.clinch_walk.stepping or arena.bout_finished or arena.interval:
		return
	_calm_left -= delta
	if _calm_left <= 0.0:
		_calm_left = CALM_SEC.y
		fight(arena)


func fight(arena: GrapplingArena) -> void:
	## Both fight for the grips once, and come back to the calm wait.
	var wait: Dictionary = row(arena.state_machine.current_state)
	var clips: Array = wait.get("busy", [])
	if not clips.is_empty():
		_play(arena, str(clips[_rng.randi_range(0, clips.size() - 1)]), int(wait["side"]))


func hold(arena: GrapplingArena, red: bool) -> bool:
	## R2 held: he keeps breaking the grips. False where the gi has no defence of this position.
	var answers: Array = defences(arena.state_machine.current_state, arena.actor_track(red))
	if answers.is_empty():
		return false
	if not busy:
		var answer: Dictionary = answers[_rng.randi_range(0, answers.size() - 1)]
		_play(arena, str(answer["clip"]), int(answer["side"]))
	return true


func _play(arena: GrapplingArena, name: String, side: int) -> void:
	var filmed: Transform3D = arena.camera_space.transform
	arena.ground.forget_landing()
	arena._play_paired_aligned(UfcGround.oriented(name, arena.turtle_side.side * side < 0), false, false, arena.blue_track)
	arena.camera_space.transform = filmed
	busy = true
