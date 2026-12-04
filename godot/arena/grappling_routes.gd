extends RefCounted
## Curated prototype routes; destination labels still require human visual validation.

const STATE_IDLE_CLIPS: Dictionary = {
	"NEUTRAL": "AA000_00",
	"CLINCH_MUE": "CA010_02",
	"CLINCH_L_SCT": "CB010_00",
	"CLINCH_D_UNDER": "CD010_00",
	"CLINCH_OVERUNDER": "CE010_02",
	"GROUND_OPENGUARD": "HA000_00",
	"GROUND_OPENGUARDCLINCH": "HB000_02",
	"GROUND_HALFGUARD": "HD000_00",
	"GROUND_SIDECTRL": "HG000_00",
	"GROUND_MOUNT": "HJ000_00",
	"GROUND_BACKMOUNTNORMAL": "HM000_00",
	"GROUND_BACKSIDECTRL": "HT000_00",
	"GROUND_NORTHSOUTHNORMAL": "HQ000_00",
	"GROUND_SPRAWLNORMAL": "HR000_00",
	"SUBMIT_KIMURA_HALF": "LB000_00",
	"SUBMIT_KATAGATAME_MOUNT": "LC000_00",
	"SUBMIT_ARMBAR_MOUNT": "LD000_00",
	"SUBMIT_RNC": "LE000_00",
	"SUBMIT_KIMURA_SIDE": "LL000_00",
	"SUBMIT_CHOKENORTHSOUTH": "LN000_00",
	"SUBMIT_GUILLOTINE_SPRAWL": "LT000_00",
	"SUBMIT_KNEEBAR": "LA000_00",
	"SUBMIT_HEELHOOK": "LP000_00",
	"SUBMIT_ACHILLES": "LQ000_00",
	"SUBMIT_TOEHOLD": "LR000_00",
	"SUBMIT_INSIDE_HEELHOOK": "KJ000_00",
	"SUBMIT_TRIANGLE_GUARD": "LF000_00",
	"SUBMIT_KIMURA_GUARD": "LK000_00",
	"SUBMIT_OMOPLATA": "LS000_00",
	"SUBMIT_ARMBAR_GUARD": "LH000_00",
	"CLINCH_BODYLOCK": "CG010_00",
}

const STATE_ROLE_TITLES: Dictionary = {
	"NEUTRAL": "Standing (Hand Fighting / Footwork)",
	"CLINCH_L_SCT": "Clinch: Single Collar Tie",
	"CLINCH_OVERUNDER": "Clinch: Over-Under (50/50)",
	"CLINCH_D_UNDER": "Clinch: Double Underhooks",
	"CLINCH_MUE": "Clinch: Double Collar Tie",
	"GROUND_SPRAWLNORMAL": "Top: Front Headlock / Sprawl",
	"GROUND_OPENGUARD": "Top: Passing Open Guard",
	"GROUND_OPENGUARDCLINCH": "Top: Inside Closed Guard",
	"GROUND_HALFGUARD": "Top: Passing Half Guard",
	"GROUND_SIDECTRL": "Top: Side Control",
	"GROUND_NORTHSOUTHNORMAL": "Top: North-South",
	"GROUND_MOUNT": "Top: Full Mount",
	"GROUND_BACKMOUNTNORMAL": "Back: Back Mount with Hooks",
	"GROUND_BACKSIDECTRL": "Turtle: Top Control without Hooks",
	"SUBMIT_KIMURA_HALF": "Submission Locked In: Kimura from Half Guard",
	"SUBMIT_KATAGATAME_MOUNT": "Submission Locked In: Arm Triangle from Mount",
	"SUBMIT_ARMBAR_MOUNT": "Submission Locked In: Armbar from Mount",
	"SUBMIT_RNC": "Submission Locked In: Rear Naked Choke",
	"SUBMIT_KIMURA_SIDE": "Submission Locked In: Kimura from Side Control",
	"SUBMIT_CHOKENORTHSOUTH": "Submission Locked In: North-South Choke",
	"SUBMIT_GUILLOTINE_SPRAWL": "Submission Locked In: Guillotine / Anaconda from Front Headlock",
	"SUBMIT_KNEEBAR": "Leg Lock Locked In: Kneebar",
	"SUBMIT_HEELHOOK": "Foot Lock Locked In: Heel Hook",
	"SUBMIT_ACHILLES": "Foot Lock Locked In: Achilles Lock",
	"SUBMIT_TOEHOLD": "Foot Lock Locked In: Toe Hold",
	"SUBMIT_INSIDE_HEELHOOK": "Foot Lock Locked In: Inside Heel Hook",
	"SUBMIT_TRIANGLE_GUARD": "Submission Locked In: Triangle from Guard",
	"SUBMIT_KIMURA_GUARD": "Submission Locked In: Kimura from Guard",
	"SUBMIT_OMOPLATA": "Submission Locked In: Omoplata",
	"SUBMIT_ARMBAR_GUARD": "Submission Locked In: Armbar from Guard",
	"CLINCH_BODYLOCK": "Clinch: Body Lock",
}

## Titles while Blue plays track B of the state's idle (underneath).
const BOTTOM_ROLE_TITLES: Dictionary = {
	"GROUND_OPENGUARDCLINCH": "Bottom: Closed Guard (You Pulled Guard)",
	"GROUND_OPENGUARD": "Bottom: Open Guard",
}

const STATE_TRANSITIONS: Dictionary = {
	"NEUTRAL": {
		"minor": {"clip": "FB055_00", "next": "CLINCH_L_SCT", "label": "Go for Single Collar Tie"},
		"major": {"clip": "FB052_00", "next": "CLINCH_OVERUNDER", "label": "Go for Over-Under"},
		# Original standing shot 40000_00 (solo: level change and penetration
		# step), then FC000 (legs caught, defender upright and driven back, hands
		# 0.14-0.17 m from his knees) and FC010 (the finish, into the closed guard,
		# HB000_02, error 0.06 m). FC000's last frame is FC010's first.
		# Observed: FC is in move.mpc / acno 11000-11021 but not in wdat, so the
		# catalog missed it; 0x82e47318 queues FC010 after the shot's hit test and
		# 0x82c8ad30 tabulates FC010-013, FC030/031, FC300/301 as outcomes.
		# Inferred: that the original plays FC000 before FC010 on the open mat.
		# History: 61200 (until 03/12/2026) is the cage lift, arms round the waist;
		# FC300 alone (03/12) drops the defender in 16 frames while the pair flies
		# 1.7 m (operator 04/12: "parece que estamos nos jogando").
		# Junction at solo frame 28: his pelvis is at 0.58 m, FC000 starts at 0.55.
		# gap_m = solo pelvis z at 28 (0.80) + FC000's own gap (0.87).
		"takedown": {"clip": "FC000_00", "finish": "FC010_00", "entry": {"clip": "40000_00", "frames": 28, "gap_m": 1.67}, "min_range_m": 0.95, "next": "GROUND_OPENGUARDCLINCH", "label": "Double Leg -> Top Closed Guard"},
		# Original 59000: both start standing, end in inside heel hook (S27).
		# Called Imanari roll until 04/12/2026; the operator: "claramente não é um
		# imanari roll, pode até mudar o nome para kanibasami" (flying scissor).
		# Needs space: the roll is a dive from outside clinch range (operator, 24/11/2026).
		# Single leg removed (operator 30/11/2026): it only exists at the cage in the
		# original (CLINCH_SINGLELEG_CAGE) and the open-mat adaptation kept breaking.
		# 59000_10 is the solo dive: its frame 20 equals frame 0 of the paired
		# 59000_00, which alone began in mid-air (operator 03/12/2026).
		"sub_alt": {"clip": "59000_00", "entry": {"clip": "59000_10", "frames": 20, "gap_m": 1.52}, "next": "SUBMIT_INSIDE_HEELHOOK", "min_range_m": 1.2, "max_range_m": 1.9, "label": "Kani Basami -> Inside Heel Hook"},
	},
	"CLINCH_L_SCT": {
		"pull": {"clip": "10600_00", "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Pull Closed Guard (You End Up on Bottom)"},
		"minor": {"clip": "CB501_00", "next": "CLINCH_D_UNDER", "label": "Pummel Inside -> Double Underhooks"},
		# Original CB800 (S: ARMBAR_FROM_B): end pose equals LH000's start, attacker on A.
		"sub": {"clip": "CB800_00", "next": "SUBMIT_ARMBAR_GUARD", "label": "Flying Armbar"},
		# No snapdown here any more: MC101 is the sprawl on a shot (defender
		# kneeling on frame 0 and travelling 1.16 m), and the original has no clip
		# that drops an upright head to the mat (search of 03/12/2026).
		"takedown": {"clip": "11601_00", "next": "GROUND_SIDECTRL", "label": "Collar Tie Takedown -> Side Control"},
		# 10601: attacker's leg swings to 0.95 m, defender is not lifted.
		"reap": {"clip": "10601_00", "side": -1, "next": "GROUND_SIDECTRL", "label": "Outside Reap (Osoto Gari) -> Side Control"},
		"escape": {"clip": "CB900_00", "next": "NEUTRAL", "label": "Break the Clinch (Push Away)"},
	},
	"CLINCH_MUE": {
		"pull": {"clip": "10302_00", "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Pull Closed Guard (You End Up on Bottom)"},
		"minor": {"clip": "CB501_00", "next": "CLINCH_D_UNDER", "label": "Pummel Inside -> Double Underhooks"},
		"takedown": {"clip": "11601_00", "next": "GROUND_SIDECTRL", "label": "Takedown -> Land on Top in Side Control"},
		"escape": {"clip": "CB900_00", "next": "NEUTRAL", "label": "Break the Clinch"},
	},
	"CLINCH_OVERUNDER": {
		"pull": {"clip": "12105_00", "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Pull Closed Guard (You End Up on Bottom)"},
		"minor": {"clip": "CE501_00", "next": "CLINCH_L_SCT", "label": "Change Grip -> Single Collar Tie"},
		"major": {"clip": "CE502_00", "next": "CLINCH_D_UNDER", "label": "Win Double Underhooks"},
		# Throws named from measured kinematics (03/12/2026), not from the game's
		# data. 12112: defender's pelvis rises to 1.06 m and both feet leave the mat
		# for 13 frames while the attacker's head drops to 0.62 m.
		"takedown": {"clip": "12112_00", "side": -1, "next": "GROUND_SIDECTRL", "label": "Hip Throw (O-Goshi) -> Side Control"},
		# 12110: defender sinks in place (0.16 m of travel), ends in half guard.
		"trip": {"clip": "12110_00", "side": -1, "next": "GROUND_HALFGUARD", "label": "Inside Trip (Ouchi Gari) -> Top Half Guard"},
		# Original CE800: jumping inside heel hook from over-under (S27).
		"sub": {"clip": "CE800_00", "next": "SUBMIT_INSIDE_HEELHOOK", "label": "Jump to Inside Heel Hook"},
		"escape": {"clip": "CB900_00", "next": "NEUTRAL", "label": "Break the Clinch (Push)"},
	},
	"CLINCH_D_UNDER": {
		"pull": {"clip": "11604_00", "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Pull Closed Guard (You End Up on Bottom)"},
		"minor": {"clip": "CE501_00", "next": "CLINCH_OVERUNDER", "label": "Back to Over-Under"},
		"r1": {"clip": "CD501_00", "next": "CLINCH_BODYLOCK", "label": "Lock the Hands -> Body Lock"},
		"major": {"clip": "12101_00", "next": "GROUND_SIDECTRL", "label": "Body Lock Takedown -> Land on Top in Side Control"},
		"takedown": {"clip": "12101_00", "next": "GROUND_SIDECTRL", "label": "Body Lock Takedown -> Side Control"},
		"escape": {"clip": "CB900_00", "next": "NEUTRAL", "label": "Break the Clinch"},
	},
	"CLINCH_BACK": {
		# 13102: the attacker sits by frame 23 and the defender falls over him by 50.
		"takedown": {"clip": "13102_00", "next": "GROUND_SIDECTRL", "label": "Valley Drop (Tani Otoshi) -> Side Control"},
	},
	"CLINCH_BODYLOCK": {
		"minor": {"clip": "14101_00", "next": "GROUND_SIDECTRL", "label": "Body Lock Takedown -> Side Control"},
		"major": {"clip": "14230_00", "next": "GROUND_BACKSIDECTRL", "label": "Body Lock Takedown -> On Top of the Turtle"},
		"takedown": {"clip": "CG501_00", "next": "GROUND_OPENGUARD", "label": "Body Lock Trip -> Top of Open Guard"},
	},
	"GROUND_SPRAWLNORMAL": {
		"escape": {"clip": "HT200_00", "reverse": true, "next": "GROUND_BACKSIDECTRL", "label": "Roll Back -> Return to Turtle"},
		"minor": {"clip": "HR201_00", "next": "GROUND_BACKSIDECTRL", "label": "Roll to the Side -> Return to Turtle"},
		"major": {"clip": "HR203_00", "next": "GROUND_BACKMOUNTNORMAL", "label": "Spin Around the Back -> Take the Back with Hooks"},
		"sub": {"clip": "HR251_00", "next": "SUBMIT_GUILLOTINE_SPRAWL", "label": "Lock In Guillotine / Anaconda from Front Headlock"},
	},
	"GROUND_OPENGUARDCLINCH": {
		"minor": {"clip": "HB202_00", "next": "GROUND_OPENGUARD", "label": "Posture Up and Open the Closed Guard"},
		"major": {"clip": "HA200_00", "next": "GROUND_HALFGUARD", "label": "Open the Guard -> Enter Half Guard"},
	},
	"GROUND_OPENGUARD": {
		"minor": {"clip": "HA200_00", "next": "GROUND_HALFGUARD", "label": "Knee Slice -> Enter Half Guard"},
		"major": {"clip": "HA202_00", "next": "GROUND_SIDECTRL", "label": "Toreando Pass -> Side Control"},
		"escape": {"clip": "HA224_00", "next": "NEUTRAL", "label": "Back Away from the Legs -> Return to Standing"},
		# Original HA250/253/254/255: passer attacks the legs from open guard.
		"sub": {"clip": "HA250_00", "next": "SUBMIT_KNEEBAR", "label": "Attack Kneebar from Open Guard"},
		"sub_alt": {"clip": "HA253_00", "next": "SUBMIT_HEELHOOK", "label": "Attack Heel Hook from Open Guard"},
		"sub_third": {"clip": "HA254_00", "next": "SUBMIT_ACHILLES", "label": "Attack Achilles Lock from Open Guard"},
		"sub_fourth": {"clip": "HA255_00", "next": "SUBMIT_TOEHOLD", "label": "Attack Toe Hold from Open Guard"},
	},
	"GROUND_HALFGUARD": {
		"minor": {"clip": "HD201_00", "next": "GROUND_SIDECTRL", "label": "Free the Knee -> Pass to Side Control"},
		"major": {"clip": "HD203_00", "next": "GROUND_MOUNT", "label": "Pass Straight to Full Mount"},
		"sub": {"clip": "HD250_00", "next": "SUBMIT_KIMURA_HALF", "label": "Attack Kimura from Top Half Guard"},
	},
	"GROUND_SIDECTRL": {
		"minor": {"clip": "HG200_00", "next": "GROUND_NORTHSOUTHNORMAL", "label": "Transition to North-South"},
		"major": {"clip": "HG203_00", "next": "GROUND_MOUNT", "label": "Slide the Knee -> Full Mount"},
		"sub": {"clip": "HG250_00", "next": "SUBMIT_KIMURA_SIDE", "label": "Isolate the Arm -> Attack Kimura from Side Control"},
	},
	"GROUND_NORTHSOUTHNORMAL": {
		"minor": {"clip": "HQ201_00", "next": "GROUND_SIDECTRL", "label": "Return from North-South -> Side Control"},
		"major": {"clip": "HQ202_00", "next": "GROUND_MOUNT", "label": "Advance from North-South -> Full Mount"},
		"sub": {"clip": "HQ250_00", "next": "SUBMIT_CHOKENORTHSOUTH", "label": "Lock In North-South Choke"},
	},
	"GROUND_MOUNT": {
		"minor": {"clip": "HJ201_00", "next": "GROUND_SIDECTRL", "label": "Ease Pressure -> Drop to Side Control"},
		"major": {"clip": "HJ221_00", "next": "GROUND_BACKMOUNTNORMAL", "label": "Take the Back from Mount"},
		"sub": {"clip": "HJ250_00", "next": "SUBMIT_KATAGATAME_MOUNT", "label": "Isolate Arm and Head -> Lock In Arm Triangle from Mount"},
		"sub_alt": {"clip": "HJ251_00", "next": "SUBMIT_ARMBAR_MOUNT", "label": "Attack Armbar from Mount"},
	},
	"GROUND_BACKMOUNTNORMAL": {
		"minor": {"clip": "HM200_00", "next": "GROUND_BACKSIDECTRL", "label": "Remove Hooks -> Control the Turtle"},
		"major": {"clip": "HM201_00", "next": "GROUND_BACKSIDECTRL", "label": "Slide Off to the Side -> Control the Turtle"},
		"sub": {"clip": "HM250_00", "next": "SUBMIT_RNC", "label": "Lock In Rear Naked Choke"},
	},
	"GROUND_BACKSIDECTRL": {
		"minor": {"clip": "HT201_00", "next": "GROUND_SIDECTRL", "label": "Circle the Turtle -> Side Control"},
		"major": {"clip": "HT203_00", "next": "GROUND_BACKMOUNTNORMAL", "label": "Insert Hooks -> Take the Back"},
		"escape": {"clip": "HT200_00", "next": "GROUND_SPRAWLNORMAL", "label": "Spin to the Front -> Front Headlock"},
	},
	"SUBMIT_KIMURA_HALF": {
		"escape": {"clip": "LB070_00", "next": "GROUND_SIDECTRL", "label": "Release Kimura -> Pass and Settle in Side Control"},
	},
	"SUBMIT_KIMURA_SIDE": {
		"escape": {"clip": "LL040_00", "next": "GROUND_SIDECTRL", "label": "Release Kimura -> Back to Side Control"},
	},
	"SUBMIT_KATAGATAME_MOUNT": {
		"escape": {"clip": "LC070_00", "next": "GROUND_MOUNT", "label": "Release Arm Triangle -> Back to Full Mount"},
	},
	"SUBMIT_ARMBAR_MOUNT": {
		"escape": {"clip": "HJ251_00", "reverse": true, "next": "GROUND_MOUNT", "label": "Release Armbar -> Back to Mount"},
	},
	"SUBMIT_RNC": {
		"escape": {"clip": "LE040_00", "next": "GROUND_BACKMOUNTNORMAL", "label": "Release Rear Naked Choke -> Keep Back Control"},
	},
	"SUBMIT_CHOKENORTHSOUTH": {
		"escape": {"clip": "LN040_00", "next": "GROUND_NORTHSOUTHNORMAL", "label": "Release Choke -> Keep North-South"},
	},
	"SUBMIT_GUILLOTINE_SPRAWL": {
		"escape": {"clip": "LT040_00", "next": "GROUND_SPRAWLNORMAL", "label": "Release Guillotine -> Keep Front Headlock"},
	},
	# Leg locks: L?040 releases (original end Z99; prototype returns to open guard),
	# L?060 chains to the sibling lock. Each face button always names one lock.
	"SUBMIT_KNEEBAR": {
		"sub_fourth": {"clip": "LA060_00", "next": "SUBMIT_TOEHOLD", "label": "Switch to Toe Hold"},
		"escape": {"clip": "LA040_00", "next": "GROUND_OPENGUARD", "label": "Release Kneebar -> Open Guard"},
	},
	"SUBMIT_HEELHOOK": {
		"sub_third": {"clip": "LP060_00", "next": "SUBMIT_ACHILLES", "label": "Switch to Achilles Lock"},
		"escape": {"clip": "LP040_00", "next": "GROUND_OPENGUARD", "label": "Release Heel Hook -> Open Guard"},
	},
	"SUBMIT_ACHILLES": {
		"sub_alt": {"clip": "LQ060_00", "next": "SUBMIT_HEELHOOK", "label": "Switch to Heel Hook"},
		"escape": {"clip": "LQ040_00", "next": "GROUND_OPENGUARD", "label": "Release Achilles -> Open Guard"},
	},
	"SUBMIT_TOEHOLD": {
		"sub": {"clip": "LR060_00", "next": "SUBMIT_KNEEBAR", "label": "Switch to Kneebar"},
		"escape": {"clip": "LR040_00", "next": "GROUND_OPENGUARD", "label": "Release Toe Hold -> Open Guard"},
	},
	"SUBMIT_INSIDE_HEELHOOK": {
		"sub": {"clip": "KJ060_00", "next": "SUBMIT_KNEEBAR", "label": "Switch to Kneebar"},
		# KJ030 ends with the defender standing and A seated; no such prototype
		# state exists, so NEUTRAL's idle blend stands A up (adaptation).
		"escape": {"clip": "KJ030_00", "next": "NEUTRAL", "label": "Release Inside Heel Hook -> Back to Standing"},
	},
	# Guard submissions: HB26x end poses equal L?000 starts with the bottom
	# attacker on track A. LF040/LK040/LH040 are the original releases to open
	# guard (inverts role); the omoplata has none, so it replays HB262 backwards.
	"SUBMIT_TRIANGLE_GUARD": {
		"sub_fourth": {"clip": "LF060_00", "next": "SUBMIT_ARMBAR_GUARD", "label": "Switch to Armbar"},
		"escape": {"clip": "LF040_00", "then": "B", "next": "GROUND_OPENGUARD", "label": "Release Triangle -> Bottom Open Guard"},
	},
	"SUBMIT_KIMURA_GUARD": {
		"escape": {"clip": "LK040_00", "then": "B", "next": "GROUND_OPENGUARD", "label": "Release Kimura -> Bottom Open Guard"},
	},
	"SUBMIT_OMOPLATA": {
		"sub_fourth": {"clip": "LS060_00", "next": "SUBMIT_ARMBAR_GUARD", "label": "Switch to Armbar"},
		"escape": {"clip": "HB262_00", "reverse": true, "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Release Omoplata -> Back to Closed Guard"},
	},
	# LH040 inverts roles in the original: the attacker ends underneath in open guard.
	"SUBMIT_ARMBAR_GUARD": {
		"sub": {"clip": "LH060_00", "next": "SUBMIT_TRIANGLE_GUARD", "label": "Switch to Triangle"},
		"escape": {"clip": "LH040_00", "then": "B", "next": "GROUND_OPENGUARD", "label": "Release Armbar -> Bottom Open Guard"},
	},
}

## Routes while Blue is underneath (track B of the idle). "blue" names the track
## Blue plays during the clip and "then" the track in the destination idle (both
## default to "A"). Pelvis heights measured 24/11/2026: in HB226/227 the bottom
## fighter is track B and ends on top; in HB260/261/262 the bottom attacker is A.
const BOTTOM_TRANSITIONS: Dictionary = {
	# Original 13131 (CLINCH_BACK -> SUBMIT_LINEAR_HOLD_KNEEBAR, inverts_role):
	# the fighter whose back is taken drops on a leg. Track B of the clip ends
	# exactly on the kneebar's attacker track A (0.00 m, measured 30/11/2026).
	"CLINCH_BACK": {
		"sub_alt": {"clip": "13131_00", "blue": "B", "then": "A", "next": "SUBMIT_KNEEBAR", "label": "Drop on the Leg -> Kneebar (Back Taken Standing)"},
	},
	"GROUND_OPENGUARDCLINCH": {
		"minor": {"clip": "HB226_00", "blue": "B", "side": 1, "next": "GROUND_SIDECTRL", "label": "Sweep -> Land on Top in Side Control"},
		# HB227 is HB226 mirrored: Blue lands on the left; side control stays mirrored.
		"major": {"clip": "HB227_00", "blue": "B", "side": -1, "next": "GROUND_SIDECTRL", "label": "Sweep to the Other Side -> Side Control"},
		"sub": {"clip": "HB261_00", "next": "SUBMIT_TRIANGLE_GUARD", "label": "Lock In Triangle from Guard"},
		"sub_alt": {"clip": "HB260_00", "next": "SUBMIT_KIMURA_GUARD", "label": "Attack Kimura from Guard"},
		"sub_third": {"clip": "HB262_00", "next": "SUBMIT_OMOPLATA", "label": "Attack Omoplata"},
	},
	# HA26x: the bottom fighter initiates on track A (pelvis 0.11 m at start) and
	# each end pose equals the matching L?000 start. HA264 closes the guard.
	"GROUND_OPENGUARD": {
		"minor": {"clip": "HA264_00", "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Close the Guard"},
		"sub": {"clip": "HA263_00", "next": "SUBMIT_TRIANGLE_GUARD", "label": "Lock In Triangle"},
		"sub_alt": {"clip": "HA260_00", "next": "SUBMIT_KIMURA_GUARD", "label": "Attack Kimura"},
		"sub_third": {"clip": "HA261_00", "next": "SUBMIT_OMOPLATA", "label": "Attack Omoplata"},
		"sub_fourth": {"clip": "HA262_00", "next": "SUBMIT_ARMBAR_GUARD", "label": "Attack Armbar"},
	},
}
