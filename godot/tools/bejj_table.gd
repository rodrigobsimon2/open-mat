class_name BejjTable
extends RefCounted
## What each clip of BeJJ (a card game of jiu-jitsu in the gi) does in the game, by the number of its
## card. Only the ones with no grip on cloth that the operator picked from the film of 28/12/2026
## ("ENTRA NO JOGO: 18, 81, 84, 85, 86, 88, 89, 109, 56, 57, 160, 1 pode substituir do nosso, 2, 19,
## 30 [...] 61, 79, 94, 95, 98, 111, 24") and, with the collar tie and an underhook in
## place of the gi grips, the throws 8 to 11 and 13; the pulls 16, 18 and 19 from the same two grips
## (operator 30/12/2026: "elas tem que vir collar tie ou do underhook"); and, on 29/12/2026, the open guard with its sweeps
## and passes, the other sweeps of the closed guard and passes of the half guard, 77, 78 and 92, this
## one with the arms around the waist (the reader's `hug`). In every technique track A is who does it.
## How near they are to our positions is measured by tools/measure_bejj_motion.gd.

const PREFIX: String = "BJ_"
const DEEP_HALF: String = "GROUND_DEEPHALFGUARD"
const DE_LA_RIVA: String = "GROUND_DELARIVAGUARD"
const STANDING: Array[String] = ["NEUTRAL"]
const COLLAR_TIE: Array[String] = ["CLINCH_L_SCT"]
const UNDERHOOK: Array[String] = ["CLINCH_OVERUNDER"]
const OPEN: Array[String] = ["GROUND_OPENGUARD"]
const CLOSED: Array[String] = ["GROUND_OPENGUARDCLINCH"]
const HALF: Array[String] = ["GROUND_HALFGUARD"]
const DEEP: Array[String] = [DEEP_HALF]
const DLR: Array[String] = [DE_LA_RIVA]
const SIDE: Array[String] = ["GROUND_SIDECTRL"]
const TURTLE: Array[String] = ["GROUND_BACKSIDECTRL"]
const MOUNTED: Array[String] = ["GROUND_MOUNT"]
const BACK: Array[String] = [
	"GROUND_BACKMOUNTFACEUP", "GROUND_BACKMOUNTFACEUPBODYTRIANGLE", "GROUND_BACKMOUNTNORMAL"
]

## Card: [clip in the pairs, first frame of 60 a second, who does it in the position it starts from
## (A on top or holding, B the other), from, to, who he is then, his track when it is not A].
## The first frame: the shots begin two metres apart and start here at the 1.7 m they are done from;
## the throws come together first and start at the moment nearest to our single collar tie, 18 to 22 cm
## from it (RMS of 16 joints, 29/12/2026); the pulls, with the grips of our clinches and who pulls
## brought to their distance (the reader's `pull`), 23 cm from the collar tie and 16 from the over-under; the
## ones of the half guard settle in it for half a second, 39 cm from our wait, and start 26 to 34 from it.
## Where each lands is told by the legs of its last pose, not by the nearest pose alone (operator
## 29/12/2026, "muitas estão caindo em guardas que não tem que cair"): both of the one on top between
## the other's is a guard, one is the half guard, none is the side control or the mount.
## Two of the closed guard end hips on hips with his legs still loose, one to each side: the mount
## (operator 29/12/2026: "deveriam cair na montada").
const MOVES: Dictionary = {
	"1": ["1", 4, "A", STANDING, ["GROUND_SIDECTRL"], "A"],
	"2": ["2", 20, "A", STANDING, SIDE, "A"],
	"16": ["16_R", 24, "A", COLLAR_TIE, DLR, "B"],
	"18": ["18_R", 24, "A", UNDERHOOK, DEEP, "B"],
	"19": ["19_R", 24, "A", UNDERHOOK, HALF, "B"],
	"8": ["8_L", 54, "A", COLLAR_TIE, ["GROUND_SIDECTRL"], "A"],
	"9": ["9_L", 62, "A", COLLAR_TIE, OPEN, "A"],
	"10": ["10_L", 62, "A", COLLAR_TIE, OPEN, "A"],
	"11": ["11_L", 24, "A", COLLAR_TIE, ["GROUND_SIDECTRL"], "A"],
	"13": ["13_L", 66, "A", COLLAR_TIE, ["GROUND_SIDECTRL"], "A"],
	"61": ["61", 0, "B", CLOSED, MOUNTED, "A"],
	"79": ["79", 0, "B", CLOSED, BACK, "A"],
	"30": ["30", 6, "B", ["GROUND_BUTTERFLYGUARDCLINCH"], OPEN, "A"],
	"94": ["94", 36, "B", HALF, SIDE, "A"],
	"98": ["98", 36, "B", HALF, SIDE, "A"],
	"95": ["95", 36, "B", HALF, ["GROUND_BACKSIDECTRL"], "A"],
	"111": ["111", 36, "B", HALF, BACK, "A"],
	"81": ["81", 0, "B", DEEP, HALF, "A"],
	"84": ["84", 0, "B", DEEP, HALF, "A"],
	"85": ["85", 0, "B", DEEP, HALF, "A"],
	"86": ["86", 0, "A", DEEP, ["GROUND_SIDECTRL"], "A"],
	"88": ["88", 0, "A", DEEP, ["GROUND_SIDECTRL"], "A"],
	"89": ["89", 0, "A", DEEP, MOUNTED, "A"],
	"92": ["92", 0, "B", DEEP, ["GROUND_BACKMOUNTFACEUP"], "A"],
	"55": ["55", 0, "B", DLR, DLR, "A"],
	"32": ["32", 0, "B", DLR, OPEN, "A"],
	"31": ["31", 0, "B", DLR, SIDE, "A"],
	"28": ["28", 0, "B", DLR, SIDE, "A"],
	"29": ["29", 0, "B", DLR, HALF, "A"],
	"54": ["54", 0, "B", DLR, HALF, "A"],
	"53": ["53", 0, "B", DLR, BACK, "A"],
	"48": ["48", 0, "A", DLR, SIDE, "A"],
	"49": ["49", 0, "A", DLR, SIDE, "A"],
	"50": ["50", 0, "A", DLR, SIDE, "A"],
	"51": ["51", 0, "A", DLR, SIDE, "A"],
	"60": ["60", 0, "B", CLOSED, MOUNTED, "A"],
	"62": ["62", 0, "B", CLOSED, MOUNTED, "A"],
	"63": ["63", 0, "B", CLOSED, MOUNTED, "A"],
	"64": ["64", 0, "B", CLOSED, MOUNTED, "A"],
	"65": ["65", 0, "B", CLOSED, SIDE, "A"],
	"66": ["66", 0, "B", CLOSED, MOUNTED, "A"],
	"67": ["67", 0, "B", CLOSED, MOUNTED, "A"],
	"106": ["106", 36, "A", HALF, SIDE, "A"],
	"107": ["107", 36, "A", HALF, SIDE, "A"],
	"108": ["108", 36, "A", HALF, SIDE, "A"],
	"77": ["77", 0, "A", CLOSED, OPEN, "A"],
	"78": ["78", 0, "A", CLOSED, DLR, "A"],
	"77_UP": ["77", 60, "A", OPEN, DLR, "A"],
	"AWAY": [GETTING_UP, 50, "A", DLR, STANDING, "A"],
	"UP": [GETTING_UP, 50, "B", DLR, STANDING, "A", "B"],
}
## The game's own way out of the open guard: from here on who is underneath is off his back, and who
## is on top a knee from standing. Out of the De La Riva it begins there.
const GETTING_UP: String = "HA224_00"
## Last frame of a card that settles further from our position than it had been: the De La Riva sweep
## comes up to a knee on the belly from there on, 41 cm from the side control before it and 46 after.
const UNTIL: Dictionary = {"108": 182, "28": 84}
## The double leg to side control is the clean finish of the game's own (DoubleLegFinish.opening): no
## other technique that lands there is a version of it.
const ALONE: Array[String] = ["1"]
## Card: [who attacks, from, the hold]. The game had the armbar; the other three holds are BeJJ's own.
const HOLDS: Dictionary = {
	"56": ["A", OPEN + DLR, "SUBMIT_TRIANGLE_MOUNT"],
	"57": ["A", OPEN + DLR, "SUBMIT_ARMBAR_MOUNT"],
	"109": ["A", TURTLE, "SUBMIT_BANANASPLIT_TURTLE"],
	"160": ["A", BACK, "SUBMIT_TRIANGLE_BACK"],
}
## First frame of a hold: the banana split starts in the half guard and rolls the other onto his knees;
## from there on it is the turtle, 30 cm from ours (operator 29/12/2026: "sai [...] do 4 apoios").
const HOLD_FROM: Dictionary = {"109": 48}
const NEW_HOLDS: Array[String] = [
	"SUBMIT_TRIANGLE_MOUNT", "SUBMIT_BANANASPLIT_TURTLE", "SUBMIT_TRIANGLE_BACK"
]
## The sprawl that puts both back on their feet, and the frame where the shot of the other is under way.
const SPRAWL: String = "24"
const SPRAWL_FROM: int = 40
## The positions the game did not have: BeJJ's wait, its name here, the position of the game whose
## cameras and names fit it and, where the wait wanders off, the seconds of it that are swayed over.
## Whoever is on top is track A. Every technique of BeJJ's open guard starts within 0 to 25 cm of the
## first moment of its wait, which is the De La Riva with the other on his feet (29/12/2026).
const PLACES: Dictionary = {
	DEEP_HALF:
	{"card": "C_0_A_IdleDeepHalfGuard", "idle": "BJ_IDLE_DEEPHALF", "like": "GROUND_HALFGUARD"},
	DE_LA_RIVA:
	{
		"card": "D_0_A_IdleOpenGuard",
		"idle": "BJ_IDLE_DELARIVA",
		"like": "GROUND_OPENGUARD",
		"sway_sec": 0.2
	},
}


static func clip(card: String) -> String:
	## Example: BejjTable.clip("61") -> "BJ_61"
	return PREFIX + card
