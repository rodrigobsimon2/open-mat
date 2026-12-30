class_name MoveTable
extends RefCounted
## Which command of the pad does what in each position: up to nine, three gestures (RS ↑, RS ↓, R3)
## by three layers (none, L1, L2), plus the same gestures with R1 for the specials the athlete buys
## (MoveCatalog). Operator 28/12/2026: "acho que podemos ter até 9 movimentos", "R1 só para os
## especiais", with the standing table he approved the same day.
## Standing, RS takes a grip, L1 a better one, L2 takes down, R3 submits. No guard is pulled without a grip
## (operator 30/12/2026: "no momento estão soltas, não faz o menor sentido"): in the clinch RS ↓ pulls the
## closed guard and L1 + RS ↓ the open one from the collar tie, or the half guard from the underhook. On top, RS
## advances, L1 is the other path and R3 has three submissions. Underneath, RS recovers the guard, L1
## sweeps, L2 goes for the back. The open guard the moves lead to is the De La Riva, with who passes on
## his feet (operator 29/12/2026: "de guarda aberta, vamos deixar a delariva acho que é a padrão"), and
## there RS sweeps too. A command names where it leads and who the player is there; every
## clip of the game that does that, left and right, is one move (MoveCatalog).
## Example: MoveTable.commands("GROUND_MOUNT", "A")["RS ↑"] -> "GROUND_SIDECTRL>A"

const HOLD_INPUTS: PackedStringArray = ["R3", "L1 + R3", "L2 + R3"]
const SPECIAL_LAYER: String = "R1 + "
## Order of the commands in a list.
const ORDER: PackedStringArray = [
	"RS ↑",
	"RS ↓",
	"L1 + RS ↑",
	"L1 + RS ↓",
	"L2 + RS ↑",
	"L2 + RS ↓",
	"R1 + RS ↑",
	"R1 + RS ↓",
	"R3",
	"L1 + R3",
	"L2 + R3",
	"R1 + R3",
]
const COMMANDS: Dictionary = {
	"NEUTRAL|A":
	{
		"RS ↑": "CLINCH_OVERUNDER>A",
		"L1 + RS ↑": "CLINCH_L_SCT>A",
		"L2 + RS ↑": "GROUND_OPENGUARDCLINCH>A",
		"L2 + RS ↓": "GROUND_SIDECTRL>A",
	},
	"CLINCH_L_SCT|A":
	{
		"RS ↑": "CLINCH_OVERUNDER>A",
		"RS ↓": "GROUND_OPENGUARDCLINCH>B",
		"L1 + RS ↑": "CLINCH_MUE>A",
		"L1 + RS ↓": "GROUND_DELARIVAGUARD>B",
		"L2 + RS ↑": "GROUND_SIDECTRL>A",
		"L2 + RS ↓": "GROUND_OPENGUARD>A",
	},
	"CLINCH_L_SCT|B": {"RS ↑": "CLINCH_MUE>B", "RS ↓": "CLINCH_OVERUNDER>A"},
	"CLINCH_OVERUNDER|A":
	{
		"RS ↑": "CLINCH_L_SCT>A",
		"RS ↓": "GROUND_OPENGUARDCLINCH>B",
		"L1 + RS ↑": "CLINCH_D_UNDER>A",
		"L1 + RS ↓": "GROUND_HALFGUARD>B",
		"L2 + RS ↑": "GROUND_SIDECTRL>A",
		"L2 + RS ↓": "GROUND_HALFGUARD>A",
	},
	"CLINCH_OVERUNDER|B":
	{"RS ↑": "CLINCH_L_SCT>B", "RS ↓": "CLINCH_D_UNDER>B", "L2 + RS ↑": "GROUND_SIDECTRL>A"},
	"CLINCH_D_UNDER|A":
	{
		"RS ↑": "CLINCH_OVERUNDER>A",
		"RS ↓": "GROUND_OPENGUARDCLINCH>B",
		"L1 + RS ↑": "CLINCH_BODYLOCK>A",
		"L1 + RS ↓": "CLINCH_BACK>A",
		"L2 + RS ↑": "GROUND_SIDECTRL>A",
		"L2 + RS ↓": "GROUND_BACKSIDECTRL>A",
	},
	"CLINCH_D_UNDER|B":
	{
		"RS ↑": "CLINCH_L_SCT>A",
		"L1 + RS ↑": "CLINCH_OVERUNDER>B",
		"L1 + RS ↓": "CLINCH_D_UNDER>A",
		"L2 + RS ↑": "GROUND_SIDECTRL>A",
		"L2 + RS ↓": "GROUND_BACKSIDECTRL>A",
	},
	"CLINCH_BODYLOCK|A":
	{
		"L1 + RS ↑": "GROUND_OPENGUARD>A",
		"L1 + RS ↓": "GROUND_HALFGUARDCLINCH>A",
		"L2 + RS ↑": "GROUND_SIDECTRL>A",
		"L2 + RS ↓": "GROUND_BACKSIDECTRL>A",
	},
	"CLINCH_BODYLOCK|B": {"RS ↑": "CLINCH_L_SCT>B", "L1 + RS ↑": "CLINCH_OVERUNDER>A"},
	"CLINCH_BACK|A":
	{
		"RS ↑": "CLINCH_D_UNDER>A",
		"L2 + RS ↑": "GROUND_SIDECTRL>A",
		"L2 + RS ↓": "GROUND_BACKSIDECTRL>A"
	},
	"CLINCH_BACK|B": {"RS ↑": "CLINCH_D_UNDER>B"},
	"CLINCH_MUE|A": {"RS ↑": "CLINCH_L_SCT>A", "RS ↓": "GROUND_OPENGUARDCLINCH>B"},
	"CLINCH_MUE|B":
	{
		"RS ↑": "CLINCH_L_SCT>A",
		"L1 + RS ↑": "CLINCH_OVERUNDER>B",
		"L1 + RS ↓": "CLINCH_OVERUNDER>A",
		"L2 + RS ↑": "CLINCH_MUE>A",
	},
	"GROUND_SPRAWLNORMAL|A": {"RS ↑": "GROUND_BACKSIDECTRL>A", "RS ↓": "GROUND_BACKMOUNTNORMAL>A"},
	"GROUND_SPRAWLNORMAL|B":
	{
		"RS ↑": "GROUND_OPENGUARDCLINCH>B",
		"L1 + RS ↑": "GROUND_OPENGUARD>A",
		"L1 + RS ↓": "GROUND_SIDECTRL>A"
	},
	"GROUND_OPENGUARDCLINCH|A":
	{
		"RS ↑": "GROUND_DELARIVAGUARD>A",
		"RS ↓": "GROUND_HALFGUARDCLINCH>A",
		"L1 + RS ↑": "GROUND_SIDECTRL>A",
		"L1 + RS ↓": "GROUND_OPENGUARD>A",
	},
	"GROUND_OPENGUARDCLINCH|B":
	{
		"RS ↑": "GROUND_OPENGUARD>B",
		"RS ↓": "GROUND_RUBBERGUARDCLINCH>B",
		"L1 + RS ↑": "GROUND_SIDECTRL>A",
		"L1 + RS ↓": "GROUND_MOUNT>A",
		"L2 + RS ↑": "GROUND_BACKMOUNTFACEUP>A",
	},
	"GROUND_RUBBERGUARDCLINCH|A":
	{"RS ↑": "GROUND_OPENGUARD>A", "RS ↓": "GROUND_HALFGUARDCLINCH>A"},
	"GROUND_RUBBERGUARDCLINCH|B":
	{
		"RS ↑": "GROUND_OPENGUARDCLINCH>B",
		"L1 + RS ↑": "GROUND_MOUNT>A",
		"L2 + RS ↑": "GROUND_BACKSIDECTRL>A"
	},
	"GROUND_OPENGUARD|A":
	{
		"RS ↑": "GROUND_HALFGUARD>A",
		"RS ↓": "GROUND_SIDECTRL>A",
		"L1 + RS ↑": "GROUND_HALFGUARDCLINCH>A",
		"L1 + RS ↓": "GROUND_MOUNT>A",
		"L2 + RS ↑": "GROUND_DELARIVAGUARD>A",
	},
	"GROUND_OPENGUARD|B": {"RS ↑": "GROUND_OPENGUARDCLINCH>B", "L1 + RS ↑": "GROUND_MOUNT>A"},
	"GROUND_DELARIVAGUARD|A": {"RS ↓": "GROUND_SIDECTRL>A"},
	"GROUND_DELARIVAGUARD|B":
	{
		"RS ↑": "GROUND_SIDECTRL>A",
		"RS ↓": "GROUND_HALFGUARD>A",
		"L1 + RS ↑": "GROUND_DELARIVAGUARD>A",
		"L1 + RS ↓": "GROUND_OPENGUARD>A",
	},
	"GROUND_BUTTERFLYGUARDCLINCH|A":
	{
		"RS ↑": "GROUND_OPENGUARD>A",
		"RS ↓": "GROUND_HALFGUARDCLINCH>A",
		"L1 + RS ↑": "GROUND_SIDECTRL>A"
	},
	"GROUND_BUTTERFLYGUARDCLINCH|B":
	{"RS ↑": "GROUND_OPENGUARDCLINCH>B", "L1 + RS ↑": "GROUND_OPENGUARD>A"},
	"GROUND_HALFGUARD|A":
	{"RS ↑": "GROUND_SIDECTRL>A", "RS ↓": "GROUND_MOUNT>A", "L1 + RS ↑": "GROUND_MOUNTCLINCH>A"},
	"GROUND_HALFGUARD|B":
	{
		"RS ↑": "GROUND_HALFGUARDCLINCH>B",
		"RS ↓": "GROUND_OPENGUARD>B",
		"L1 + RS ↑": "GROUND_HALFGUARD>A",
		"L1 + RS ↓": "GROUND_SIDECTRL>A",
		"L2 + RS ↑": "GROUND_BACKMOUNTFACEUP>A",
		"L2 + RS ↓": "GROUND_BACKSIDECTRL>A",
	},
	"GROUND_HALFGUARDCLINCH|A":
	{
		"RS ↑": "GROUND_HALFGUARD>A",
		"RS ↓": "GROUND_MOUNTCLINCH>A",
		"L1 + RS ↑": "GROUND_SIDECTRL>A"
	},
	"GROUND_HALFGUARDCLINCH|B":
	{
		"RS ↑": "GROUND_OPENGUARDCLINCH>B",
		"RS ↓": "GROUND_HALFGUARD>B",
		"L1 + RS ↑": "GROUND_HALFGUARDCLINCH>A",
		"L1 + RS ↓": "GROUND_BUTTERFLYGUARDCLINCH>B",
	},
	"GROUND_DEEPHALFGUARD|A": {"RS ↑": "GROUND_SIDECTRL>A", "RS ↓": "GROUND_MOUNT>A"},
	"GROUND_DEEPHALFGUARD|B":
	{"L1 + RS ↑": "GROUND_HALFGUARD>A", "L2 + RS ↑": "GROUND_BACKMOUNTFACEUP>A"},
	"GROUND_SIDECTRL|A":
	{
		"RS ↑": "GROUND_NORTHSOUTHNORMAL>A",
		"RS ↓": "GROUND_MOUNT>A",
		"L1 + RS ↑": "GROUND_MOUNTCLINCH>A",
		"L1 + RS ↓": "GROUND_SALLAVERYCLINCH>A",
	},
	"GROUND_SIDECTRL|B":
	{
		"RS ↑": "GROUND_HALFGUARDCLINCH>B",
		"RS ↓": "GROUND_OPENGUARDCLINCH>B",
		"L1 + RS ↑": "GROUND_SIDECTRL>A",
		"L1 + RS ↓": "GROUND_BUTTERFLYGUARDCLINCH>B",
		"L2 + RS ↑": "GROUND_NORTHSOUTHNORMAL>B",
	},
	"GROUND_NORTHSOUTHNORMAL|A": {"RS ↑": "GROUND_SIDECTRL>A", "RS ↓": "GROUND_MOUNTCLINCH>A"},
	"GROUND_NORTHSOUTHNORMAL|B":
	{
		"RS ↑": "GROUND_SIDECTRL>B",
		"RS ↓": "GROUND_SPRAWLNORMAL>B",
		"L1 + RS ↑": "GROUND_SIDECTRL>A"
	},
	"GROUND_MOUNT|A":
	{
		"RS ↑": "GROUND_SIDECTRL>A",
		"RS ↓": "GROUND_BACKMOUNTNORMAL>A",
		"L1 + RS ↑": "GROUND_SALLAVERYCLINCH>A"
	},
	"GROUND_MOUNT|B":
	{
		"RS ↑": "GROUND_HALFGUARD>B",
		"RS ↓": "GROUND_BUTTERFLYGUARDCLINCH>B",
		"L1 + RS ↑": "GROUND_OPENGUARDCLINCH>A",
		"L1 + RS ↓": "GROUND_OPENGUARD>A",
		"L2 + RS ↑": "GROUND_BACKMOUNTNORMAL>B",
		"L2 + RS ↓": "GROUND_MOUNTCLINCH>B",
	},
	"GROUND_MOUNTCLINCH|A": {"RS ↑": "GROUND_MOUNT>A", "RS ↓": "GROUND_SIDECTRL>A"},
	"GROUND_MOUNTCLINCH|B":
	{
		"RS ↑": "GROUND_HALFGUARDCLINCH>B",
		"L1 + RS ↑": "GROUND_OPENGUARDCLINCH>A",
		"L2 + RS ↑": "GROUND_BACKMOUNTNORMAL>B"
	},
	"GROUND_SALLAVERYCLINCH|A": {"RS ↑": "GROUND_MOUNT>A"},
	"GROUND_SALLAVERYCLINCH|B": {"RS ↑": "GROUND_SIDECTRL>B", "L1 + RS ↑": "GROUND_BACKSIDECTRL>A"},
	"GROUND_BACKMOUNTNORMAL|A": {"RS ↑": "GROUND_BACKSIDECTRL>A"},
	"GROUND_BACKMOUNTNORMAL|B": {"RS ↑": "GROUND_MOUNTCLINCH>B", "L1 + RS ↑": "GROUND_OPENGUARD>A"},
	"GROUND_BACKMOUNTFACEUP|A":
	{
		"RS ↑": "GROUND_BACKMOUNTNORMAL>A",
		"RS ↓": "GROUND_MOUNT>A",
		"L1 + RS ↑": "GROUND_BACKMOUNTFACEUPBODYTRIANGLE>A",
	},
	"GROUND_BACKMOUNTFACEUP|B":
	{"RS ↑": "GROUND_SPRAWLNORMAL>B", "L1 + RS ↑": "GROUND_OPENGUARD>A"},
	"GROUND_BACKMOUNTFACEUPBODYTRIANGLE|A":
	{"RS ↑": "GROUND_BACKMOUNTNORMAL>A", "RS ↓": "GROUND_MOUNT>A"},
	"GROUND_BACKMOUNTFACEUPBODYTRIANGLE|B":
	{"RS ↑": "GROUND_SPRAWLNORMAL>B", "L1 + RS ↑": "GROUND_OPENGUARD>A"},
	"GROUND_BACKSIDECTRL|A":
	{
		"RS ↑": "GROUND_SIDECTRL>A",
		"RS ↓": "GROUND_BACKMOUNTNORMAL>A",
		"L1 + RS ↓": "GROUND_BACKMOUNTFACEUP>A"
	},
	"GROUND_BACKSIDECTRL|B":
	{
		"RS ↑": "GROUND_OPENGUARD>B",
		"RS ↓": "GROUND_SPRAWLNORMAL>B",
		"L1 + RS ↑": "GROUND_SIDECTRL>A"
	},
	"GROUND_CRUCIFIX|B": {"RS ↑": "GROUND_SPRAWLNORMAL>B", "L1 + RS ↑": "GROUND_SIDECTRL>A"},
}


static func place(state: String, role: String) -> String:
	return "%s|%s" % [state, role]


static func commands(state: String, role: String) -> Dictionary:
	return COMMANDS.get(place(state, role), {})


static func leads_to(entry: Dictionary, goal: String) -> bool:
	## Whether a route goes where a command says. leads_to(route, "GROUND_MOUNT>A")
	return "%s>%s" % [entry.get("next", ""), entry.get("then", "A")] == goal
