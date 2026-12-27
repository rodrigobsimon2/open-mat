class_name AnimationCycle
extends RefCounted
## Original YATR loop windows plus explicit blended repetition of one-shot steps.
## 0/1 delimit repeated idle regions; walking clips ending in 2/223 are not
## authored loops. Their repetition is a prototype scheduling adaptation.

const EVENTS_PATH: String = "res://assets/fighters/001/yatr_events.json"
const SEAM_BLEND_SECONDS: float = 0.16
## Float sums of frame deltas can stop just short of the end; the player would
## then finish and stop, and the next play restarted at frame 0 without a blend.
const END_TOLERANCE_SECONDS: float = 0.0005
## A one-shot rests this short of its end. Godot 4.7's player clears its caches whenever a clip
## finishes, and the next clip rebuilds them for all 7107: 26 to 31 ms a fighter at the end of every
## transition, seven times in a row in a staged hold (measured 27/12/2026, operator playing the gi
## course: "a finalização trava/buga o game").
const REST_SECONDS: float = 0.0001
static var _events: Dictionary = {}
var enabled: bool = false
var clip_name: String = ""
var start_seconds: float = 0.0
var end_seconds: float = 0.0
var native_window: bool = false
var completed_cycles: int = 0
## The one-shot got to its end and rests there; the player itself never finishes.
var rested: bool = false


func configure(player: AnimationPlayer, clip: String, repeated: bool) -> void:
	## Configure once per selected clip; repeated play requests preserve progress.
	_wake(player, clip)
	if clip == clip_name and enabled == repeated:
		return
	clip_name = clip
	enabled = repeated
	completed_cycles = 0
	var animation: Animation = player.get_animation(clip)
	# Only when it differs: any write to an Animation makes the player rebuild
	# its track cache for all 744 clips, 13-20 ms on every clip change (the
	# stutter at each transition, measured 29/11/2026).
	if animation.loop_mode != Animation.LOOP_NONE:
		animation.loop_mode = Animation.LOOP_NONE
	start_seconds = 0.0
	end_seconds = animation.length
	native_window = false
	if repeated:
		_read_window(clip.get_file(), animation.length)


func advance(rig: FighterRig, delta: float) -> void:
	## Capture the last visible pose before clearing any previous blend override.
	if not is_finite(delta) or delta < 0.0:
		return
	var player: AnimationPlayer = rig.anim_player
	var speed: float = player.get_playing_speed()
	var target: float = player.current_animation_position + delta * speed
	if enabled and speed > 0.0 and target >= end_seconds - END_TOLERANCE_SECONDS:
		_repeat(rig, target)
		return
	if rested or not player.is_playing():
		# A finished one-shot holds its last pose. Advancing a stopped player
		# changes nothing and costs 1.3 to 1.8 ms per rig each frame (measured
		# 29/11/2026 on the cornermen after a finish: 11 ms per frame in all).
		return
	if rig.pose_blend.active():
		rig.skeleton.reset_bone_poses()
	if _ends(player, target, speed):
		var rest: float = player.current_animation_length - REST_SECONDS if speed > 0.0 else REST_SECONDS
		player.advance(maxf((rest - player.current_animation_position) / speed, 0.0))
		rested = true
		rig.finish_clip(player.assigned_animation)
		return
	player.advance(delta)


func running(player: AnimationPlayer) -> bool:
	## Whether the clip still moves. Example: cycle.running(rig.anim_player) -> false at its end
	return player.is_playing() and not rested


static func _ends(player: AnimationPlayer, target: float, speed: float) -> bool:
	if speed > 0.0:
		return target >= player.current_animation_length - REST_SECONDS
	return speed < 0.0 and target <= REST_SECONDS


func _wake(player: AnimationPlayer, clip: String) -> void:
	## The player takes a resting clip for one that still plays: asked again, it starts over.
	if rested and String(player.assigned_animation) == clip:
		player.seek(0.0)
	rested = false


func _repeat(rig: FighterRig, target: float) -> void:
	var width: float = end_seconds - start_seconds
	var old_pose: Array[Transform3D] = rig.snapshot_world_pose()
	completed_cycles += 1 + floori(maxf(0.0, target - end_seconds) / width)
	rig.skeleton.reset_bone_poses()
	rig.anim_player.seek(start_seconds + fposmod(maxf(0.0, target - end_seconds), width), true)
	rig.pose_blend.start(old_pose, minf(SEAM_BLEND_SECONDS, width * 0.4))


static func register_events(extra: Dictionary) -> void:
	## Merge YATR events from extra libraries, e.g. leg lock hold windows.
	_load_base_events()
	for clip: String in extra:
		_events[clip] = extra[clip]


static func events_for(clip: String) -> Array:
	## YATR events of one clip (base GLB or extra libraries), e.g.
	## AnimationCycle.events_for("AA000_00_A") -> [{kind, frame, a, b, c}, ...].
	_load_base_events()
	return _events.get(clip.get_file(), []) as Array


static func window_events(clip: String) -> Array:
	## Events that carry the clip's loop window. Half of the paired holds mark
	## it on one role only (LE000_00_A loops 0-75 of 117 frames, LE000_00_B has
	## no marker and holds the same pose at 0 and 75): both roles use it, or the
	## pair drifts out of step after the first loop (measured 29/11/2026).
	## Example: window_events("LE000_00_B") -> the events of "LE000_00_A"
	_load_base_events()
	var own: Array = _events.get(clip, [])
	if _has_window(own) or not (clip.ends_with("_A") or clip.ends_with("_B")):
		return own
	var partner: Array = _events.get(clip.left(-1) + ("B" if clip.ends_with("A") else "A"), [])
	return partner if _has_window(partner) else own


static func _has_window(events: Array) -> bool:
	for event: Dictionary in events:
		if int(event["kind"]) == 0:
			return true
	return false


static func _load_base_events() -> void:
	if _events.is_empty():
		_events = JSON.parse_string(FileAccess.get_file_as_string(EVENTS_PATH)) as Dictionary


func _read_window(source_clip: String, length: float) -> void:
	_load_base_events()
	var first: float = -1.0
	var last: float = -1.0
	for event: Dictionary in window_events(source_clip):
		if int(event["kind"]) == 0:
			first = float(event["frame"]) / 60.0
		elif int(event["kind"]) == 1:
			last = float(event["frame"]) / 60.0
	if first >= 0.0 and last > first and last <= length + 0.001:
		start_seconds = first
		end_seconds = last
		native_window = true
