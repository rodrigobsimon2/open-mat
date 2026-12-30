class_name ChainWindow
extends RefCounted
## Frame where a transition may hand over to the next technique. The original's
## fighter event dispatcher (0x82c26120) runs the chain handler on YATR 0xf4,
## only while the clip's last event (0xdf, the hand-over to the idle) is still
## ahead; the ground controller measures the move from 0xec (a = 2) to 0xf4
## (0x82dc8fb8). From 0xf4 to the end the clip only settles into the idle, so
## a buffered command takes over there and the idle never shows
## (AGENTS.md, "Controles"; probe chain_window_probe).
## Example: ChainWindow.seconds("mirror/HG203_00_A") -> 1.0 (frame 60 of 75)

const CHAIN_EVENT: int = 0xF4
const FRAMES_PER_SECOND: float = 60.0


static func seconds(clip: String) -> float:
	## Time of the clip's last 0xf4 event; -1.0 when the clip has none.
	var at: float = -1.0
	for event: Dictionary in AnimationCycle.events_for(clip):
		if int(event["kind"]) == CHAIN_EVENT:
			at = float(event["frame"]) / FRAMES_PER_SECOND
	return at


static func reached(arena: GrapplingArena) -> bool:
	## True once Blue's playing transition clip passed its chain frame. Clips
	## played backwards, a move with a second clip still to come and the way out
	## of a staged hold never cut.
	if arena.standing_entry.active() or arena.hold_exit != null or _finish_pending(arena):
		return false
	var player: AnimationPlayer = arena.fighter_a.anim_player
	var at: float = seconds(arena.active_clip + "_" + arena._clip_track)
	return at >= 0.0 and player.get_playing_speed() > 0.0 and player.current_animation_position >= at


static func _finish_pending(arena: GrapplingArena) -> bool:
	return arena._chain_clip != "" and arena.active_clip == arena._chain_after
