class_name GiGroundTable
extends RefCounted
## What each technique of BeJJ (a card game of jiu-jitsu in the gi) does in a gi bout, by the number
## of its card (operator 27/12/2026: "as animações do BEJJ eu queria deixar pro kimono mesmo").
## Read from the names of the cards and the pictures of each clip; how close they are to our
## positions is measured by tools/measure_gi_ground.gd. In every clip track A is who does the technique.

const PREFIX: String = "GI_"
## The single collar tie is the closest the game has to a hand on the collar: what no grip of the
## game does yet starts there.
const CLINCH: PackedStringArray = ["CLINCH_L_SCT", "CLINCH_MUE", "CLINCH_OVERUNDER", "CLINCH_D_UNDER"]
const FLYING: PackedStringArray = ["CLINCH_L_SCT"]
const GUARD: PackedStringArray = ["GROUND_OPENGUARD", "GROUND_OPENGUARDCLINCH"]
const OPEN: PackedStringArray = ["GROUND_OPENGUARD", "GROUND_BUTTERFLYGUARDCLINCH", "GROUND_OPENGUARDCLINCH"]
const CLOSED: PackedStringArray = ["GROUND_OPENGUARDCLINCH"]
## The chest is down on him here; the open half guard already has eight submissions of the game.
const TIGHT_HALF: PackedStringArray = ["GROUND_HALFGUARDCLINCH"]
const HALF: PackedStringArray = ["GROUND_HALFGUARD", "GROUND_HALFGUARDCLINCH"]
const MOUNT: PackedStringArray = ["GROUND_MOUNT", "GROUND_MOUNTCLINCH"]
const SIDE: PackedStringArray = ["GROUND_SIDECTRL"]
const SIDE_AND_S_MOUNT: PackedStringArray = ["GROUND_SIDECTRL", "GROUND_SALLAVERYCLINCH"]
const S_MOUNT: PackedStringArray = ["GROUND_SALLAVERYCLINCH"]
const TURTLE: PackedStringArray = ["GROUND_BACKSIDECTRL"]
const BACK: PackedStringArray = ["GROUND_BACKMOUNTFACEUP", "GROUND_BACKMOUNTFACEUPBODYTRIANGLE"]

## Card: [who does it in the position it starts from (A on top, B underneath), from, to, who he is then].
const MOVES: Dictionary = {
	# from the grips: the judo throws and the guard pulls
	"3": ["A", CLINCH, SIDE, "A"],
	"8": ["A", CLINCH, SIDE, "A"], "9": ["A", CLINCH, GUARD, "A"],
	"10": ["A", CLINCH, GUARD, "A"], "11": ["A", CLINCH, SIDE, "A"], "13": ["A", CLINCH, SIDE, "A"],
	"16": ["A", CLINCH, OPEN, "B"], "17": ["A", CLINCH, GUARD, "B"],
	# open guard, underneath
	"25": ["B", OPEN, GUARD, "A"], "26": ["B", OPEN, HALF, "A"], "27": ["B", OPEN, SIDE, "A"],
	"29": ["B", OPEN, MOUNT, "A"], "30": ["B", OPEN, GUARD, "A"], "31": ["B", OPEN, SIDE, "A"],
	"32": ["B", OPEN, GUARD, "A"], "33": ["B", OPEN, MOUNT, "A"], "52": ["B", OPEN, MOUNT, "A"],
	"53": ["B", OPEN, BACK, "A"], "54": ["B", OPEN, HALF, "A"], "55": ["B", OPEN, GUARD, "A"],
	# open guard, on top
	"47": ["A", OPEN, SIDE, "A"], "48": ["A", OPEN, SIDE, "A"], "51": ["A", OPEN, SIDE, "A"],
	# closed guard
	"60": ["B", GUARD, MOUNT, "A"], "61": ["B", GUARD, MOUNT, "A"], "62": ["B", GUARD, MOUNT, "A"],
	"63": ["B", GUARD, MOUNT, "A"], "64": ["B", GUARD, MOUNT, "A"], "79": ["B", GUARD, BACK, "A"],
	"76": ["A", ["GROUND_OPENGUARDCLINCH"], ["GROUND_OPENGUARD"], "A"], "77": ["A", ["GROUND_OPENGUARDCLINCH"], ["GROUND_OPENGUARD"], "A"],
	# half guard
	"84": ["B", HALF, GUARD, "A"], "95": ["B", HALF, TURTLE, "A"], "97": ["B", HALF, GUARD, "A"], "111": ["B", HALF, BACK, "A"],
	"87": ["A", HALF, SIDE, "A"], "89": ["A", HALF, MOUNT, "A"],
	"106": ["A", HALF, SIDE, "A"],
	# side control, turtle, mount and back
	"121": ["A", SIDE_AND_S_MOUNT, MOUNT, "A"], "122": ["A", SIDE, BACK, "A"], "128": ["B", SIDE, OPEN, "B"],
	"140": ["A", TURTLE, SIDE, "A"], "141": ["A", TURTLE, BACK, "A"], "143": ["B", TURTLE, OPEN, "B"],
	"153": ["B", MOUNT, GUARD, "A"], "165": ["B", BACK, GUARD, "A"], "167": ["A", BACK, S_MOUNT, "A"],
}
## Card: [who attacks, from, the hold]. A hold named SUBMIT_GI_* is one the game did not have.
const HOLDS: Dictionary = {
	"20": ["A", FLYING, "SUBMIT_TRIANGLE_GUARD"], "21": ["A", FLYING, "SUBMIT_ARMBAR_GUARD"],
	"36": ["B", GUARD, "SUBMIT_TRIANGLE_GUARD"], "37": ["B", GUARD, "SUBMIT_ARMBAR_MOUNT"], "38": ["B", GUARD, "SUBMIT_OMOPLATA"],
	"43": ["B", GUARD, "SUBMIT_LINEAR_GOGOPLATA_FROM_B"], "46": ["A", GUARD, "SUBMIT_KNEEBAR"], "57": ["A", GUARD, "SUBMIT_ARMBAR_MOUNT"],
	"68": ["B", GUARD, "SUBMIT_GI_COLLARCHOKE_GUARD"], "69": ["B", GUARD, "SUBMIT_ARMBAR_GUARD"], "70": ["B", GUARD, "SUBMIT_TRIANGLE_GUARD"],
	"71": ["B", GUARD, "SUBMIT_OMOPLATA"], "72": ["B", CLOSED, "SUBMIT_GI_INVERTED_ARMLOCK_GUARD"], "73": ["B", GUARD, "SUBMIT_KIMURA_GUARD"],
	"74": ["B", CLOSED, "SUBMIT_GI_WRISTLOCK_GUARD"], "75": ["B", CLOSED, "SUBMIT_GI_EZEKIELCHOKE_GUARD"],
	"99": ["A", HALF, "SUBMIT_GI_COLLARCHOKE_HALF"], "100": ["A", HALF, "SUBMIT_GI_EZEKIELCHOKE_HALF"], "101": ["A", TIGHT_HALF, "SUBMIT_GI_WRISTLOCK_HALF"],
	"102": ["A", TIGHT_HALF, "SUBMIT_LINEAR_DARCECHORKE"],
	"113": ["A", SIDE, "SUBMIT_GI_COLLARCHOKE_SIDE"], "119": ["A", SIDE, "SUBMIT_GI_COLLARCHOKE_SIDE"], "120": ["A", SIDE, "SUBMIT_GI_EZEKIELCHOKE_SIDE"],
	"123": ["A", SIDE, "SUBMIT_GI_COLLARCHOKE_SIDE"], "124": ["A", TIGHT_HALF, "SUBMIT_GI_BASEBALLCHOKE_HALF"],
	"115": ["A", SIDE, "SUBMIT_LINEAR_AMERICANA_FROM_SIDECONTROL_A"], "116": ["A", SIDE, "SUBMIT_KIMURA_SIDE"],
	"117": ["A", SIDE, "SUBMIT_KATAGATAME_MOUNT"], "118": ["A", SIDE, "SUBMIT_ARMBAR_MOUNT"], "125": ["A", SIDE, "SUBMIT_ARMBAR_MOUNT"],
	"129": ["A", TURTLE, "SUBMIT_GI_CLOCKCHOKE_TURTLE"], "134": ["A", TURTLE, "SUBMIT_GI_CLOCKCHOKE_TURTLE"], "135": ["A", TURTLE, "SUBMIT_GI_CLOCKCHOKE_TURTLE"],
	"137": ["A", TURTLE, "SUBMIT_ARMBAR_MOUNT"], "138": ["A", TURTLE, "SUBMIT_ARMBAR_MOUNT"],
	"144": ["A", MOUNT, "SUBMIT_GI_COLLARCHOKE_MOUNT"], "147": ["A", MOUNT, "SUBMIT_GI_EZEKIELCHOKE_MOUNT"], "148": ["A", MOUNT, "SUBMIT_GI_WRISTLOCK_MOUNT"],
	"145": ["A", MOUNT, "SUBMIT_ARMBAR_MOUNT"], "150": ["A", MOUNT, "SUBMIT_ARMBAR_MOUNT"], "149": ["A", MOUNT, "SUBMIT_KATAGATAME_MOUNT"],
	"156": ["A", BACK, "SUBMIT_LINEAR_REA_NAKEDCHOKE_FACING_UPWARD"], "157": ["A", BACK, "SUBMIT_GI_COLLARCHOKE_BACK"],
	"158": ["A", BACK, "SUBMIT_GI_BOWANDARROWCHOKE_BACK"], "160": ["A", BACK, "SUBMIT_GI_TRIANGLE_BACK"], "161": ["A", BACK, "SUBMIT_ARMBAR_MOUNT"],
}


static func own(hold: String) -> bool:
	## Example: GiGroundTable.own("SUBMIT_GI_BOWANDARROWCHOKE_BACK") -> true
	return hold.begins_with("SUBMIT_GI_")


static func clip(card: String) -> String:
	## Example: GiGroundTable.clip("63") -> "GI_63"
	return PREFIX + card
