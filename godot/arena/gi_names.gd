class_name GiNames
extends RefCounted
## What a gi bout calls the positions and moves it shares with the no-gi game: the pair holds collars and
## sleeves where the other holds the neck, and one command has techniques of its own (operator 27/12/2026:
## "collar tie ainda é o collar tie do nogi").
## Example: GiNames.title("CLINCH_L_SCT") -> "Collar and Sleeve Grip"

const TITLES: Dictionary = {
	"CLINCH_L_SCT": "Collar and Sleeve Grip",
	"CLINCH_MUE": "Double Collar Grip",
	"GROUND_OPENGUARD": "De La Riva Guard",
}
## Labels of the game's moves -> the gi's.
const LABELS: Dictionary = {
	"Go for Single Collar Tie": "Grip Collar and Sleeve",
	"Release One Grip -> Single Collar Tie": "Release One Grip -> Collar and Sleeve Grip",
	"Change Grip -> Single Collar Tie": "Change Grip -> Collar and Sleeve Grip",
	"Outside Reap (Osoto Gari) -> Side Control": "Throw -> Side Control",
	"Hip Throw (O-Goshi) -> Side Control": "Throw -> Side Control",
	"Toreando Pass -> Side Control": "Pass the Guard, Clear the Hook -> Side Control",
}
## Moves only the gi has that their destination does not tell, by clip.
const MOVES: Dictionary = {
	"GI_1": "Double Leg -> Side Control",
	"GI_5": "Hip Throw -> Side Control",
	"GI_9": "Inside Trip -> Closed Guard",
	"GI_16": "Pull De La Riva Guard (You End Up on Bottom)",
	"GI_18": "Pull Half Guard (You End Up on Bottom)",
	"GI_59_C": "Strip the Grips -> De La Riva Guard",
	"GI_88_BACK": "Slide Under -> Deep Half Guard",
	"GI_TO_OPENGUARD": "Change Grips -> De La Riva Guard",
	"GI_TO_SPIDERGUARD": "Change Grips -> Spider Guard",
	"GI_TO_RIVASPIDERGUARD": "Change Grips -> Spider and De La Riva",
}


static func title(state: String) -> String:
	return str(TITLES.get(state, OriginalRoutes.title(state)))


static func rename(routes: Dictionary) -> void:
	## The labels of a position's moves, in the words of the gi.
	for slot: String in routes:
		var entry: Dictionary = routes[slot]
		var named: String = _label(entry)
		if named != str(entry.get("label", "")):
			entry = entry.duplicate()
			entry["label"] = named
			routes[slot] = entry


static func _label(entry: Dictionary) -> String:
	var own: String = str(entry.get("label", ""))
	return str(MOVES.get(str(entry.get("clip", "")), LABELS.get(own, own)))
