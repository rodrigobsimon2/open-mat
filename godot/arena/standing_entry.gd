class_name StandingEntry
extends RefCounted
## Solo first half of a standing attack. The original splits these moves in
## two leaves: the attacker's own entry (40000_00 standing shot, 59000_10 dive
## of the kani basami) and the paired clip that takes over once he arrives.
## Playing only the paired half started the move in mid-air (operator
## 03/12/2026: "a animação está cortando"). While the entry plays, the attacker
## also slides so he reaches the paired clip's first frame from any distance in
## range. Example: entry.begin(rig, {"clip": "40000_00", "frames": 22, "gap_m": 1.3}, 1.6)

## Stance the defender keeps while the attacker comes in (track B: 1.0 m ahead).
const DEFENDER_IDLE: String = "AA000_00_B"
const DEFENDER_IDLE_GAP_M: float = 1.0

var clip: String = ""
var frames: int = 0
var elapsed: int = 0
var slide_m: float = 0.0
var attacker: FighterRig = null


static func has_entry(route: Dictionary) -> bool:
	return route.get("entry") is Dictionary and not (route["entry"] as Dictionary).is_empty()


static func slide_for(distance_m: float, gap_m: float) -> float:
	## Extra ground the attacker covers (negative: he starts closer than the
	## clip expects and gives some back). slide_for(1.6, 1.3) -> 0.3
	return distance_m - gap_m


func active() -> bool:
	return attacker != null


func begin(rig: FighterRig, entry: Dictionary, distance_m: float) -> void:
	attacker = rig
	clip = str(entry.get("clip", ""))
	frames = maxi(1, int(entry.get("frames", 1)))
	elapsed = 0
	slide_m = slide_for(distance_m, float(entry.get("gap_m", distance_m)))


func cancel() -> void:
	attacker = null
	elapsed = 0


func progress() -> float:
	return clampf(float(elapsed) / float(frames), 0.0, 1.0)


func advance() -> bool:
	## One physics frame: eased slide along the pair's axis (anchor +Z).
	## Returns true on the frame the paired clip must take over.
	if attacker == null:
		return false
	elapsed += 1
	attacker.position.z = slide_m * smoothstep(0.0, 1.0, progress())
	return elapsed >= frames
