class_name PostBoutClips
extends RefCounted
## How the fighters wait once the scenes that close a bout are over (operator 09/12/2026: "os idles são
## pra serem usados no pódio e na espera"). The celebrations are PostBoutScenes'.
## Example: PostBoutClips.settle(winner)

const IDLE_CLIP: String = "MX_IDLE"
const HAPPY_IDLE_CLIP: String = "MX_HAPPY_IDLE"


static func settle(rig: FighterRig, calm: bool = false) -> void:
	## Blend into the waiting loop: Happy Idle, or Idle when `calm` (the
	## fighter without the win, the other medallists).
	MixamoMotion.install(rig)
	var visible: Array[Transform3D] = rig.snapshot_world_pose()
	var before: Vector3 = rig.get_bip_world_position()
	rig.crossfade_to(IDLE_CLIP if calm else HAPPY_IDLE_CLIP, true, 0.0)
	rig.anim_player.seek(rig.animation_cycle.start_seconds, true)
	var after: Vector3 = rig.get_bip_world_position()
	rig.global_position += Vector3(before.x - after.x, 0.0, before.z - after.z)
	rig.blend_from_world(visible, 0.3)
