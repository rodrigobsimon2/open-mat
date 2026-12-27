class_name GiGroundTable
extends RefCounted
## What each clip of BeJJ (a card game of jiu-jitsu in the gi) does in a gi bout, by the number of
## its card (operator 27/12/2026: "as animações do BEJJ eu queria deixar pro kimono mesmo", and after
## playing it "Temos que usar todas as animações do BEJJ, tem varias de bloquear pegada, collar tie
## ainda é o collar tie do nogi, não tem algumas guardas").
## Read from the names of the cards and the pictures of each clip; how close they are to our
## positions is measured by tools/measure_gi_ground.gd. In every technique track A is who does it.

const PREFIX: String = "GI_"

# Where BeJJ's techniques start (first frames of the 30 cards of the open guard, RMS of 16 joints:
# up to 6 cm inside each of the three guards, 21 to 30 cm from one to the other).
const GRIPS: PackedStringArray = ["CLINCH_L_SCT"]
const UPRIGHT: PackedStringArray = ["CLINCH_MUE"]
const EVERY_GRIP: PackedStringArray = ["CLINCH_L_SCT", "CLINCH_MUE", "CLINCH_OVERUNDER", "CLINCH_D_UNDER"]
const STANDING: PackedStringArray = ["NEUTRAL"]
const RIVA: PackedStringArray = ["GROUND_OPENGUARD"]
const SPIDER: PackedStringArray = ["GROUND_SPIDERGUARD"]
const RIVA_SPIDER: PackedStringArray = ["GROUND_RIVASPIDERGUARD"]
const CLOSED: PackedStringArray = ["GROUND_OPENGUARDCLINCH"]
const HALF: PackedStringArray = ["GROUND_HALFGUARD", "GROUND_HALFGUARDCLINCH"]
const LOOSE_HALF: PackedStringArray = ["GROUND_HALFGUARD"]
const DEEP_HALF: PackedStringArray = ["GROUND_DEEPHALFGUARD"]
const MOUNT: PackedStringArray = ["GROUND_MOUNT", "GROUND_MOUNTCLINCH"]
const SIDE: PackedStringArray = ["GROUND_SIDECTRL"]
const SIDE_AND_S_MOUNT: PackedStringArray = ["GROUND_SIDECTRL", "GROUND_SALLAVERYCLINCH"]
const S_MOUNT: PackedStringArray = ["GROUND_SALLAVERYCLINCH"]
const TURTLE: PackedStringArray = ["GROUND_BACKSIDECTRL"]
const BACK: PackedStringArray = ["GROUND_BACKMOUNTFACEUP", "GROUND_BACKMOUNTFACEUPBODYTRIANGLE"]
# Where they end.
const TO_GUARD: PackedStringArray = ["GROUND_OPENGUARDCLINCH", "GROUND_OPENGUARD"]
const TO_OPEN: PackedStringArray = ["GROUND_OPENGUARD", "GROUND_BUTTERFLYGUARDCLINCH", "GROUND_OPENGUARDCLINCH"]

## Positions only the gi has, by the game's position each is like: its cameras, how one stands up.
const POSITIONS: Dictionary = {
	"GROUND_SPIDERGUARD": "GROUND_OPENGUARD",
	"GROUND_RIVASPIDERGUARD": "GROUND_OPENGUARD",
	"GROUND_DEEPHALFGUARD": "GROUND_HALFGUARD",
}
## How the pair waits: [source clip, second it starts from, who is on top in it, its livelier waits].
## BeJJ's own waits are named by a letter; where it has none, the first moments of a technique that
## starts there: the grip every throw goes through, the feet on the biceps, the spider with De La Riva.
## The half guard's own two waits stand 25 cm from where all of its 20 techniques start, so it is still in
## one of those (0 to 9 cm) and fights for the grips in its own.
const WAITS: Dictionary = {
	"CLINCH_L_SCT": ["7", 0.35, "A", []],
	"CLINCH_MUE": ["13", 0.45, "A", []],
	"GROUND_OPENGUARD": ["D_0_A_IdleOpenGuard", 0.0, "A", ["D_0_A_IdleOpenGuard"]],
	"GROUND_SPIDERGUARD": ["25", 0.0, "B", []],
	"GROUND_RIVASPIDERGUARD": ["42", 0.0, "B", []],
	"GROUND_OPENGUARDCLINCH": ["E_0_A_IdleCloseGuard", 0.0, "A", ["E_0_A_IdleCloseGuard", "E_1_A_IdleCloseGuard", "E_2_A_IdleCloseGuard"]],
	"GROUND_HALFGUARD": ["110", 0.0, "A", ["B_1_A_IdleHalfGuard", "B_2_A_IdleHalfGuard"]],
	"GROUND_DEEPHALFGUARD": ["C_0_A_IdleDeepHalfGuard", 0.0, "A", ["C_0_A_IdleDeepHalfGuard", "C_1_A_IdleDeepHalfGuard", "C_2_A_IdleDeepHalfGuard"]],
	"GROUND_SIDECTRL": ["F_0_A_Idle100kg", 0.0, "A", ["F_0_A_Idle100kg", "F_1_A_Idle100kg", "F_2_A_Idle100kg"]],
	"GROUND_BACKSIDECTRL": ["G_0_A_IdleFourStand", 0.0, "A", ["G_0_A_IdleFourStand", "G_1_A_IdleFourStand", "G_2_A_IdleFourStand"]],
	"GROUND_BACKMOUNTFACEUP": ["H_2_T_IdleBack", 0.0, "A", ["H_0_T_IdleBack", "H_1_T_IdleBack", "H_2_T_IdleBack"]],
	"GROUND_MOUNT": ["I_0_A_IdleMounted", 0.0, "A", ["I_0_A_IdleMounted", "I_1_A_IdleMounted", "I_2_A_IdleMounted"]],
}
## BeJJ's defence cards: how who is on top (A) and who is underneath (B) stops a move and keeps the
## position. Standing, the one who is attacked.
const BLOCKS: Dictionary = {
	"NEUTRAL": {"A": ["24"], "B": ["24"]},
	"GROUND_OPENGUARD": {"A": ["59_C"], "B": ["59_B"]},
	"GROUND_SPIDERGUARD": {"A": ["59_C"], "B": ["59_B"]},
	"GROUND_RIVASPIDERGUARD": {"A": ["59_C"], "B": ["59_B"]},
	"GROUND_OPENGUARDCLINCH": {"A": ["80"]},
	"GROUND_HALFGUARD": {"A": ["112_C"], "B": ["112_B"]},
	"GROUND_HALFGUARDCLINCH": {"A": ["112_C"], "B": ["112_B"]},
	"GROUND_DEEPHALFGUARD": {"A": ["93_C"], "B": ["93_B"]},
	"GROUND_SIDECTRL": {"A": ["127"], "B": ["126"]},
	"GROUND_BACKSIDECTRL": {"B": ["142"]},
	"GROUND_MOUNT": {"A": ["154"], "B": ["152"]},
	"GROUND_MOUNTCLINCH": {"A": ["154"], "B": ["152"]},
	"GROUND_BACKMOUNTFACEUP": {"A": ["166"], "B": ["164"]},
}
## The counters to a throw, played when the one attacked in a grip reverses it, and where he lands on top.
const COUNTERS: Dictionary = {"23": "GROUND_SIDECTRL", "12": "GROUND_SIDECTRL"}

## Card: [who does it in the position it starts from (A on top, B underneath), from, to, who he is then].
## Where the game has no such move, it goes to the first position of `to`: the nearest to the clip's last
## pose, or one a few centimetres further that has a wait of its own.
const MOVES: Dictionary = {
	# apart: the two shots
	"1": ["A", STANDING, SIDE, "A"], "2": ["A", STANDING, TO_GUARD, "A"],
	# from the grips: the throws and the guard pulls
	"3": ["A", GRIPS, SIDE, "A"], "4": ["A", GRIPS, SIDE, "A"], "7": ["A", GRIPS, SIDE, "A"],
	"8": ["A", EVERY_GRIP, SIDE, "A"], "9": ["A", GRIPS, TO_GUARD, "A"], "10": ["A", GRIPS, TO_GUARD, "A"],
	"11": ["A", EVERY_GRIP, SIDE, "A"], "14": ["A", GRIPS, SIDE, "A"],
	"5": ["A", UPRIGHT, SIDE, "A"], "13": ["A", UPRIGHT, SIDE, "A"], "15": ["A", UPRIGHT, SIDE, "A"],
	"16": ["A", GRIPS, ["GROUND_OPENGUARD"], "B"], "17": ["A", GRIPS, CLOSED, "B"],
	"18": ["A", GRIPS, LOOSE_HALF, "B"], "19": ["A", GRIPS, LOOSE_HALF, "B"],
	# De La Riva guard
	"26": ["B", RIVA, HALF, "A"], "28": ["B", RIVA, TO_GUARD, "A"], "29": ["B", RIVA, MOUNT, "A"], "30": ["B", RIVA, TO_GUARD, "A"],
	"31": ["B", RIVA, SIDE, "A"], "33": ["B", RIVA, MOUNT, "A"], "54": ["B", RIVA, HALF, "A"], "55": ["B", RIVA, TO_GUARD, "A"],
	"47": ["A", RIVA, SIDE, "A"], "50": ["A", RIVA, HALF, "A"],
	# spider guard
	"25": ["B", SPIDER, TO_GUARD, "A"], "32": ["B", SPIDER, TO_GUARD, "A"], "52": ["B", SPIDER, MOUNT, "A"],
	"48": ["A", SPIDER, SIDE, "A"], "49": ["A", SPIDER, SIDE, "A"],
	# spider with De La Riva
	"27": ["B", RIVA_SPIDER, SIDE, "A"], "53": ["B", RIVA_SPIDER, BACK, "A"], "51": ["A", RIVA_SPIDER, SIDE, "A"],
	# closed guard
	"60": ["B", CLOSED, MOUNT, "A"], "61": ["B", CLOSED, MOUNT, "A"], "62": ["B", CLOSED, MOUNT, "A"],
	"63": ["B", CLOSED, MOUNT, "A"], "64": ["B", CLOSED, MOUNT, "A"], "65": ["B", CLOSED, SIDE, "A"],
	"66": ["B", CLOSED, ["GROUND_OPENGUARD"], "A"], "67": ["B", CLOSED, ["GROUND_OPENGUARD"], "A"], "79": ["B", CLOSED, BACK, "A"],
	"76": ["A", CLOSED, ["GROUND_OPENGUARD"], "A"], "77": ["A", CLOSED, ["GROUND_OPENGUARD"], "A"], "78": ["A", CLOSED, ["GROUND_OPENGUARD"], "A"],
	# half guard
	"94": ["B", LOOSE_HALF, HALF, "A"], "95": ["B", LOOSE_HALF, TURTLE, "A"], "97": ["B", LOOSE_HALF, TO_GUARD, "A"],
	"98": ["B", LOOSE_HALF, HALF, "A"], "111": ["B", LOOSE_HALF, BACK, "A"],
	"106": ["A", LOOSE_HALF, SIDE, "A"], "107": ["A", LOOSE_HALF, SIDE, "A"], "108": ["A", LOOSE_HALF, MOUNT, "A"],
	# deep half guard
	"81": ["B", DEEP_HALF, TO_GUARD, "A"], "84": ["B", DEEP_HALF, TO_GUARD, "A"], "85": ["B", DEEP_HALF, TO_GUARD, "A"], "92": ["B", DEEP_HALF, BACK, "A"],
	"86": ["A", DEEP_HALF, SIDE, "A"], "87": ["A", DEEP_HALF, SIDE, "A"], "88": ["A", DEEP_HALF, LOOSE_HALF, "A"], "89": ["A", DEEP_HALF, MOUNT, "A"],
	# side control, turtle, mount and back
	"121": ["A", SIDE_AND_S_MOUNT, MOUNT, "A"], "122": ["A", SIDE, BACK, "A"], "128": ["B", SIDE, TO_OPEN, "B"],
	"140": ["A", TURTLE, SIDE, "A"], "141": ["A", TURTLE, BACK, "A"], "143": ["B", TURTLE, TO_OPEN, "B"],
	"153": ["B", MOUNT, TO_GUARD, "A"], "155": ["A", MOUNT, ["GROUND_BACKMOUNTNORMAL"], "A"],
	"165": ["B", BACK, TO_GUARD, "A"], "167": ["A", BACK, SIDE_AND_S_MOUNT, "A"],
}
## Taking the grip from apart: the first moments of a throw, up to the grip it goes through.
const GRIP_ENTRIES: Dictionary = {"CLINCH_L_SCT": "7"}
## Changes of guard underneath, with no clip of their own: the last moments before the new guard's
## wait, blended into. [from, to]
const REGRIPS: Array[Array] = [
	["GROUND_OPENGUARD", "GROUND_SPIDERGUARD"], ["GROUND_OPENGUARD", "GROUND_RIVASPIDERGUARD"],
	["GROUND_SPIDERGUARD", "GROUND_OPENGUARD"], ["GROUND_SPIDERGUARD", "GROUND_RIVASPIDERGUARD"],
	["GROUND_RIVASPIDERGUARD", "GROUND_OPENGUARD"], ["GROUND_RIVASPIDERGUARD", "GROUND_SPIDERGUARD"],
]
## The fighter on top strips the grips: position -> the defence card that does it, back to the open guard.
const GRIP_BREAKS: Dictionary = {"GROUND_SPIDERGUARD": "59_C", "GROUND_RIVASPIDERGUARD": "59_C"}
## Techniques played from their end by the other fighter: the way into the deep half guard is the pass out of it.
const BACKWARDS: Dictionary = {"88": ["B", HALF, DEEP_HALF, "B"]}

## Holds the game has in another pose (its last stage 38 to 68 cm off): they are left by their own clip.
const OWN_WAYS_OUT: PackedStringArray = ["36", "40", "41", "42", "44", "45", "69", "73", "110", "116", "118", "125", "131", "136", "137", "138", "162"]
## Card: [who attacks, from, the hold]. A hold named SUBMIT_GI_* is one the game did not have.
const HOLDS: Dictionary = {
	"20": ["A", GRIPS, "SUBMIT_TRIANGLE_GUARD"], "21": ["A", GRIPS, "SUBMIT_ARMBAR_GUARD"],
	# De La Riva
	"57": ["A", RIVA, "SUBMIT_ARMBAR_MOUNT"], "38": ["B", RIVA, "SUBMIT_OMOPLATA"], "41": ["B", RIVA, "SUBMIT_TOEHOLD"], "43": ["B", RIVA, "SUBMIT_LINEAR_GOGOPLATA_FROM_B"],
	# spider
	"36": ["B", SPIDER, "SUBMIT_TRIANGLE_GUARD"], "37": ["B", SPIDER, "SUBMIT_ARMBAR_MOUNT"], "46": ["A", SPIDER, "SUBMIT_KNEEBAR"],
	# spider with De La Riva
	"39": ["B", RIVA_SPIDER, "SUBMIT_GI_INVERTED_ARMLOCK_GUARD"], "40": ["B", RIVA_SPIDER, "SUBMIT_KNEEBAR"], "42": ["B", RIVA_SPIDER, "SUBMIT_ACHILLES"],
	"44": ["A", RIVA_SPIDER, "SUBMIT_ACHILLES"], "45": ["A", RIVA_SPIDER, "SUBMIT_TOEHOLD"], "56": ["A", RIVA_SPIDER, "SUBMIT_GI_TRIANGLE_MOUNT"],
	# closed guard
	"68": ["B", CLOSED, "SUBMIT_GI_COLLARCHOKE_GUARD"], "69": ["B", CLOSED, "SUBMIT_ARMBAR_GUARD"], "70": ["B", CLOSED, "SUBMIT_TRIANGLE_GUARD"],
	"71": ["B", CLOSED, "SUBMIT_OMOPLATA"], "72": ["B", CLOSED, "SUBMIT_GI_INVERTED_ARMLOCK_GUARD"], "73": ["B", CLOSED, "SUBMIT_KIMURA_GUARD"],
	"74": ["B", CLOSED, "SUBMIT_GI_WRISTLOCK_GUARD"], "75": ["B", CLOSED, "SUBMIT_GI_EZEKIELCHOKE_GUARD"],
	# half guard and deep half guard
	"99": ["A", HALF, "SUBMIT_GI_COLLARCHOKE_HALF"], "100": ["A", HALF, "SUBMIT_GI_EZEKIELCHOKE_HALF"], "101": ["A", HALF, "SUBMIT_GI_WRISTLOCK_HALF"],
	"102": ["A", HALF, "SUBMIT_LINEAR_DARCECHORKE"], "110": ["A", HALF, "SUBMIT_KNEEBAR"], "124": ["A", HALF, "SUBMIT_GI_BASEBALLCHOKE_HALF"],
	"109": ["B", HALF, "SUBMIT_GI_BANANASPLIT_HALF"], "168": ["B", HALF, "SUBMIT_GI_BASEBALLCHOKE_BOTTOM"],
	"90": ["B", DEEP_HALF, "SUBMIT_GI_ELECTRICCHAIR_DEEPHALF"],
	# side control
	"113": ["A", SIDE, "SUBMIT_GI_COLLARCHOKE_SIDE"], "119": ["A", SIDE, "SUBMIT_GI_COLLARCHOKE_SIDE"], "123": ["A", SIDE, "SUBMIT_GI_COLLARCHOKE_SIDE"],
	"120": ["A", SIDE, "SUBMIT_GI_EZEKIELCHOKE_SIDE"],
	"115": ["A", SIDE, "SUBMIT_LINEAR_AMERICANA_FROM_SIDECONTROL_A"], "116": ["A", SIDE, "SUBMIT_KIMURA_SIDE"],
	"117": ["A", SIDE, "SUBMIT_KATAGATAME_MOUNT"], "118": ["A", SIDE, "SUBMIT_ARMBAR_MOUNT"], "125": ["A", SIDE, "SUBMIT_ARMBAR_MOUNT"],
	# turtle
	"129": ["A", TURTLE, "SUBMIT_GI_CLOCKCHOKE_TURTLE"], "134": ["A", TURTLE, "SUBMIT_GI_CLOCKCHOKE_TURTLE"], "135": ["A", TURTLE, "SUBMIT_GI_CLOCKCHOKE_TURTLE"],
	"130": ["A", TURTLE, "SUBMIT_GI_CRUCIFIXCHOKE_TURTLE"], "132": ["A", TURTLE, "SUBMIT_GI_CRUCIFIXCHOKE_TURTLE"], "133": ["A", TURTLE, "SUBMIT_GI_CRUCIFIXCHOKE_TURTLE"],
	"136": ["A", TURTLE, "SUBMIT_GUILLOTINE_SPRAWL"], "137": ["A", TURTLE, "SUBMIT_ARMBAR_MOUNT"], "138": ["A", TURTLE, "SUBMIT_ARMBAR_MOUNT"],
	"131": ["B", TURTLE, "SUBMIT_KNEEBAR"],
	# mount
	"144": ["A", MOUNT, "SUBMIT_GI_COLLARCHOKE_MOUNT"], "147": ["A", MOUNT, "SUBMIT_GI_EZEKIELCHOKE_MOUNT"], "148": ["A", MOUNT, "SUBMIT_GI_WRISTLOCK_MOUNT"],
	"145": ["A", MOUNT, "SUBMIT_ARMBAR_MOUNT"], "150": ["A", MOUNT, "SUBMIT_ARMBAR_MOUNT"], "149": ["A", MOUNT, "SUBMIT_KATAGATAME_MOUNT"],
	"146": ["A", MOUNT, "SUBMIT_LINEAR_AMERICANA_FROM_SIDECONTROL_A"], "151": ["A", MOUNT, "SUBMIT_GI_TRIANGLE_MOUNT"],
	# back
	"156": ["A", BACK, "SUBMIT_LINEAR_REA_NAKEDCHOKE_FACING_UPWARD"], "157": ["A", BACK, "SUBMIT_GI_COLLARCHOKE_BACK"],
	"158": ["A", BACK, "SUBMIT_GI_BOWANDARROWCHOKE_BACK"], "160": ["A", BACK, "SUBMIT_GI_TRIANGLE_BACK"], "163": ["A", BACK, "SUBMIT_GI_TRIANGLE_BACK"],
	"161": ["A", BACK, "SUBMIT_ARMBAR_MOUNT"], "162": ["A", BACK, "SUBMIT_ARMBAR_MOUNT"],
}


static func own(hold: String) -> bool:
	## Example: GiGroundTable.own("SUBMIT_GI_BOWANDARROWCHOKE_BACK") -> true
	return hold.begins_with("SUBMIT_GI_")


static func leaves_alone(card: String) -> bool:
	## The hold is left by its own clip, played backwards. Example: leaves_alone("136") -> true
	return own(HOLDS[card][2]) or card in OWN_WAYS_OUT


static func clip(card: String) -> String:
	## Example: GiGroundTable.clip("63") -> "GI_63"
	return PREFIX + card


static func wait(state: String) -> String:
	## The calm wait of a position. Example: wait("GROUND_SPIDERGUARD") -> "GI_WAIT_SPIDERGUARD"
	return PREFIX + "WAIT_" + state.trim_prefix("GROUND_").trim_prefix("CLINCH_")


static func busy(state: String) -> PackedStringArray:
	## Its livelier ones. Example: busy("GROUND_OPENGUARD") -> ["GI_WAIT_OPENGUARD_1"]
	var clips: PackedStringArray = []
	for index: int in (WAITS[state][3] as Array).size():
		clips.append("%s_%d" % [wait(state), index + 1])
	return clips


static func regrip(to: String) -> String:
	## Example: regrip("GROUND_SPIDERGUARD") -> "GI_TO_SPIDERGUARD"
	return PREFIX + "TO_" + to.trim_prefix("GROUND_")


static func entry(state: String) -> String:
	## Example: entry("CLINCH_L_SCT") -> "GI_GRIP_L_SCT"
	return PREFIX + "GRIP_" + state.trim_prefix("CLINCH_")


static func backwards(card: String) -> String:
	## Example: backwards("88") -> "GI_88_BACK"
	return clip(card) + "_BACK"


static func block(card: String) -> String:
	## Example: block("59_B") -> "GI_BLOCK_59_B"
	return PREFIX + "BLOCK_" + card
