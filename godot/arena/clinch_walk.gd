class_name ClinchWalk
extends RefCounted
## Walking while tied up (operator 03/12/2026: "deixe disponível caminhar
## durante o clinch"). LS, camera-relative, picks one of the original's paired
## stepping clips of the grip: the driver walks forward, backs up or circles
## and the partner steps with him. The first version slid the pair over the mat
## with the grip clip still playing (operator 04/12/2026: "os pés ficam
## deslizando no tatame").
## Observed (measured on the rig, all six grip families): x020 the A fighter
## drives forward, x022 backs up, x021 / x023 circles to his left / right;
## x030-x033 are the same driven by B. Each starts and ends in the grip pose,
## so steps chain while LS is held. Inferred: that these are the clips the
## original plays for LS in the clinch (no code path was traced).
## Example: ClinchWalk.clip_for("CB010_00", "A", Vector3(0, 0, 1)) -> "CB020_00"

const DEADZONE: float = 0.35
## Mat the pair needs ahead to take a step without leaving the area (the
## longest step, CA022, travels 2.07 m; most travel about 1.2 m).
const CLEARANCE_M: float = 1.5
## Step number by driver track and heading: forward, back, left, right.
const STEPS: Dictionary = {
	"A": ["020", "022", "021", "023"],
	"B": ["030", "032", "033", "031"],
	# Behind the opponent both face the same way: B's forward is +Z too.
	"CH_B": ["030", "032", "031", "033"],
}

var stepping: bool = false


static func allowed(state: String, busy: bool) -> bool:
	## Only in a settled standing grip: not mid-move, not on the ground.
	return state.begins_with("CLINCH_") and not busy


static func heading(ls: Vector2, camera_basis: Basis) -> Vector3:
	## Unit mat direction of the stick, zero inside the dead zone.
	## heading(Vector2.UP, Basis.IDENTITY) -> (0, 0, -1)
	if ls.length() < DEADZONE:
		return Vector3.ZERO
	var forward: Vector3 = Vector3(camera_basis.z.x, 0.0, camera_basis.z.z).normalized()
	var right: Vector3 = Vector3(camera_basis.x.x, 0.0, camera_basis.x.z).normalized()
	return (right * ls.x + forward * ls.y).normalized()


static func clip_for(idle_clip: String, driver_track: String, local_heading: Vector3) -> String:
	## Stepping clip for a heading in the pair's own frame (track A faces +Z,
	## track B faces -Z). The dominant axis decides.
	var family: String = idle_clip.substr(0, 2)
	var facing: float = 1.0 if driver_track == "A" or family == "CH" else -1.0
	var ahead: float = local_heading.z * facing
	var side: float = local_heading.x * facing
	var index: int = (0 if ahead > 0.0 else 1) if absf(ahead) >= absf(side) else (2 if side < 0.0 else 3)
	var key: String = "CH_B" if family == "CH" and driver_track == "B" else driver_track
	return "%s%s_00" % [family, STEPS[key][index]]
