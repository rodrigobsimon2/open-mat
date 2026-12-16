class_name Haircuts
extends RefCounted
## The haircuts of Create A Fighter by type, in the order the editor walks them (operator
## 15/12/2026: "eu quero mais hair styles"). HAIR STYLE is 0 for the face preset's own cut and
## then the place in this list; a save keeps the id, so the list may change without changing
## anybody's hair. Strands: tools/strands/styles.py, assets/humans/strands/hair_<id>.res.
## Example: Haircuts.ids()[Haircuts.number_of("midfade01") - 1] -> "midfade01"

## [type, {id: name}]
const GROUPS: Array = [
	["SHORT CUTS", {
		"": "SHAVED HEAD", "buzz": "BUZZ CUT", "crop02": "FRENCH CROP", "crop03": "BLUNT CROP",
		"short01": "TEXTURED CROP", "short02": "SIDE PART", "sideright01": "COMBED RIGHT",
		"sideleft01": "COMBED LEFT", "short04": "BRUSHED UP", "messy01": "MESSY SHORT", "waves01": "SHORT WAVES",
		"quiff01": "QUIFF", "quiff02": "MESSY QUIFF", "pompadour01": "POMPADOUR", "receding01": "RECEDING",
		"bald01": "BALD CROWN",
	}],
	["FADES", {
		"buzz02": "BUZZ FADE", "lowfade01": "LOW FADE", "midfade01": "MID FADE", "fade01": "HIGH FADE",
		"taper01": "TAPER FADE", "flattop01": "FLAT TOP", "hightop01": "HIGH TOP", "burst01": "BURST FADE",
		"burst02": "CURLY BURST FADE", "sponge01": "SPONGE CURLS", "curlfade01": "TALL CURLS FADE",
		"longtop01": "LONG TOP FADE", "spiky01": "SPIKY FADE", "fauxhawk01": "CURLY FAUXHAWK", "mohawk01": "MOHAWK",
		"undercut01": "UNDERCUT",
	}],
	["MEDIUM CUTS", {
		"curtain01": "CURTAINS", "fringe01": "STRAIGHT FRINGE", "fringe02": "TEXTURED FRINGE",
		"fringe03": "SWEPT FRINGE", "fringe04": "WAVY FRINGE", "waves02": "MEDIUM WAVES", "wavy01": "THICK WAVES",
		"slick01": "SLICK BACK", "mullet01": "MULLET", "shag01": "SHAG",
	}],
	["LONG CUTS", {
		"bob01": "CHIN LENGTH", "long01": "LONG HAIR", "long02": "LONG SWEPT BACK", "long03": "LONG WAVES",
	}],
	["TIED HAIR", {
		"knot01": "TOP KNOT", "bun02": "MESSY BUN", "bob02": "LOW BUN", "halfup01": "HALF UP",
		"ponytail01": "PONYTAIL",
	}],
	["CURLS AND AFROS", {
		"curls01": "CURLY TOP", "curls03": "CURLY FRINGE", "curls02": "LOOSE CURLS", "twists01": "TWISTS",
		"afro06": "SHORT AFRO", "afro01": "AFRO", "afro02": "BIG AFRO", "afro03": "TALL AFRO",
		"afro04": "FREEFORM AFRO", "afro05": "WILD AFRO", "afro07": "BLOWN OUT AFRO", "afro08": "LONG AFRO",
	}],
	["BRAIDS", {
		"braid01": "CORNROWS", "braid05": "THICK CORNROWS", "braid06": "CURVED CORNROWS",
		"braid03": "ZIGZAG CORNROWS", "braid04": "FISHBONE CORNROWS", "braid07": "LONG CORNROWS",
		"braid02": "BOX BRAIDS", "braid08": "BRAIDS TIED BACK", "braid09": "VIKING BRAIDS",
	}],
	["DREADLOCKS", {
		"dreads03": "SHORT DREADS", "dreads02": "PARTED DREADS", "dreads01": "DREADLOCKS",
		"dreads04": "MESSY DREADS", "dreads05": "MEDIUM DREADS", "dreads07": "SHAGGY DREADS",
		"dreads06": "LONG DREADS", "dreads12": "DREAD FRINGE", "dreads16": "UNDERCUT DREADS",
		"dreads11": "PINEAPPLE DREADS", "dreads10": "HALF UP DREADS", "dreads08": "DREADS TIED BACK",
		"dreads09": "DREAD PONYTAIL", "dreads15": "HIGH DREAD TAIL", "dreads14": "DREAD MULLET",
		"dreads13": "WATERFALL DREADS",
	}],
]
## What the numbers of saves up to version 0.4.0 stood for, 1 first.
const NUMBERED: PackedStringArray = [
	"", "buzz", "short01", "short02", "short04", "afro01", "bob01", "bob02", "braid01", "long01", "ponytail01",
	"slick01", "curls01", "knot01", "mohawk01", "fade01", "flattop01", "pompadour01", "undercut01", "mullet01",
	"fringe01", "twists01", "curls02", "afro02", "dreads01", "braid02", "long02", "receding01", "bald01",
]
const SAVED_PRESET: String = "preset"

static var _ids: PackedStringArray = []


static func ids() -> PackedStringArray:
	## Every cut, the shaved head ("") first. Example: Haircuts.ids()[0] -> ""
	if _ids.is_empty():
		for group: Array in GROUPS:
			_ids.append_array(PackedStringArray((group[1] as Dictionary).keys()))
	return _ids


static func number_of(id: String) -> int:
	## 1 for the first cut; 0, the preset's own, for an id the list does not have.
	return ids().find(id) + 1


static func name_of(style: int) -> String:
	## Example: Haircuts.name_of(0) -> "PRESET"; Haircuts.name_of(1) -> "SHAVED HEAD"
	var group: Array = group_of(style)
	return "PRESET" if group.is_empty() else str(group[1][ids()[style - 1]])


static func group_of(style: int) -> Array:
	## The [type, cuts] a number belongs to, [] for the preset's own cut.
	var before: int = 0
	for group: Array in GROUPS:
		before += (group[1] as Dictionary).size()
		if style >= 1 and style <= before:
			return group
	return []


static func group_start(style: int, step: int) -> int:
	## The first cut of the type before (-1) or after (+1), wrapping. Example: group_start(0, 1) -> 1
	var starts: PackedInt32Array = [1]
	for group: Array in GROUPS:
		starts.append(starts[-1] + (group[1] as Dictionary).size())
	starts.remove_at(starts.size() - 1)
	var current: int = maxi(GROUPS.find(group_of(style)), -1 if step > 0 else 0)
	return starts[posmod(current + step, starts.size())]


static func saved(style: int) -> String:
	## What a save keeps for a number. Example: Haircuts.saved(2) -> "buzz"
	return SAVED_PRESET if style < 1 or style > ids().size() else ids()[style - 1]


static func loaded(save: Dictionary) -> int:
	## The number a save's "haircut" has today; older saves had "hair_style", a place in NUMBERED.
	if save.has("haircut"):
		return number_of(str(save["haircut"]))
	var old: int = int(save.get("hair_style", 0))
	return number_of(NUMBERED[old - 1]) if old >= 1 and old <= NUMBERED.size() else 0
