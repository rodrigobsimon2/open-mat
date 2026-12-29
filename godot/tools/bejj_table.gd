class_name BejjTable
extends RefCounted
## What each clip of BeJJ (a card game of jiu-jitsu in the gi) does in the game, by the number of its
## card. Only the ones with no grip on cloth that the operator picked from the film of 28/12/2026
## ("ENTRA NO JOGO: 18, 81, 84, 85, 86, 88, 89, 109, 56, 57, 160, 1 pode substituir do nosso, 2, 19,
## 30 [...] 61, 79, 94, 95, 98, 111, 24"), the pull 16 and, with the collar tie and an underhook in
## place of the gi grips, the throws 8 to 11 and 13. In every technique track A is who does it.
## How near they are to our positions is measured by tools/measure_bejj_motion.gd.

const PREFIX: String = "BJ_"
const DEEP_HALF: String = "GROUND_DEEPHALFGUARD"
const STANDING: Array[String] = ["NEUTRAL"]
const COLLAR_TIE: Array[String] = ["CLINCH_L_SCT"]
const OPEN: Array[String] = ["GROUND_OPENGUARD"]
const CLOSED: Array[String] = ["GROUND_OPENGUARDCLINCH"]
const HALF: Array[String] = ["GROUND_HALFGUARD"]
const DEEP: Array[String] = [DEEP_HALF]
const BACK: Array[String] = [
	"GROUND_BACKMOUNTFACEUP", "GROUND_BACKMOUNTFACEUPBODYTRIANGLE", "GROUND_BACKMOUNTNORMAL"
]

## Card: [clip in the pairs, first frame of 60 a second, who does it in the position it starts from
## (A on top or holding, B the other), from, to, who he is then].
## The first frame: the shots and pulls begin two metres apart and start here at the distance they
## are done from (1.7 m the shots, 1.3 m the pulls); the throws come together first and start at the
## moment nearest to our single collar tie, 18 to 22 cm from it (RMS of 16 joints, 29/12/2026); the
## ones of the half guard settle in it for half a second, 39 cm from our wait, and start 26 to 34 from it.
const MOVES: Dictionary = {
	"1": ["1", 4, "A", STANDING, ["GROUND_SIDECTRL"], "A"],
	"2": ["2", 20, "A", STANDING, OPEN, "A"],
	"16": ["16", 20, "A", STANDING, OPEN, "B"],
	"18": ["18", 20, "A", STANDING, DEEP, "B"],
	"19": ["19", 20, "A", STANDING, HALF, "B"],
	"8": ["8_L", 54, "A", COLLAR_TIE, ["GROUND_SIDECTRL"], "A"],
	"9": ["9_L", 62, "A", COLLAR_TIE, OPEN, "A"],
	"10": ["10_L", 62, "A", COLLAR_TIE, OPEN, "A"],
	"11": ["11_L", 24, "A", COLLAR_TIE, ["GROUND_SIDECTRL"], "A"],
	"13": ["13_L", 66, "A", COLLAR_TIE, ["GROUND_SIDECTRL"], "A"],
	"61": ["61", 0, "B", CLOSED, ["GROUND_MOUNT"], "A"],
	"79": ["79", 0, "B", CLOSED, BACK, "A"],
	"30": ["30", 6, "B", ["GROUND_BUTTERFLYGUARDCLINCH"], OPEN, "A"],
	"94": ["94", 36, "B", HALF, HALF, "A"],
	"98": ["98", 36, "B", HALF, HALF, "A"],
	"95": ["95", 36, "B", HALF, ["GROUND_BACKSIDECTRL"], "A"],
	"111": ["111", 36, "B", HALF, BACK, "A"],
	"81": ["81", 0, "B", DEEP, OPEN, "A"],
	"84": ["84", 0, "B", DEEP, OPEN, "A"],
	"85": ["85", 0, "B", DEEP, OPEN, "A"],
	"86": ["86", 0, "A", DEEP, ["GROUND_SIDECTRL"], "A"],
	"88": ["88", 0, "A", DEEP, ["GROUND_SIDECTRL"], "A"],
	"89": ["89", 0, "A", DEEP, ["GROUND_MOUNT"], "A"],
}
## Card: [who attacks, from, the hold]. The game had the armbar; the other three holds are BeJJ's own.
const HOLDS: Dictionary = {
	"56": ["A", OPEN, "SUBMIT_TRIANGLE_MOUNT"],
	"57": ["A", OPEN, "SUBMIT_ARMBAR_MOUNT"],
	"109": ["B", HALF, "SUBMIT_BANANASPLIT_HALF"],
	"160": ["A", BACK, "SUBMIT_TRIANGLE_BACK"],
}
const NEW_HOLDS: Array[String] = [
	"SUBMIT_TRIANGLE_MOUNT", "SUBMIT_BANANASPLIT_HALF", "SUBMIT_TRIANGLE_BACK"
]
## The sprawl that puts both back on their feet, and the frame where the shot of the other is under way.
const SPRAWL: String = "24"
const SPRAWL_FROM: int = 40
## How the pair waits in the one position the game did not have; whoever is on top is track A.
const DEEP_HALF_WAIT: String = "C_0_A_IdleDeepHalfGuard"
const DEEP_HALF_IDLE: String = PREFIX + "IDLE_DEEPHALF"


static func clip(card: String) -> String:
	## Example: BejjTable.clip("61") -> "BJ_61"
	return PREFIX + card
