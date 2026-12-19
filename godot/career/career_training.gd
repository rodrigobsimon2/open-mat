class_name CareerTraining
extends RefCounted
## What the camp does to the ratings once skill points are gone (operator 16/12/2026:
## "unir sp com money"; on training, "eu gostei do 1" = free rating progress, but "aí o
## grind fica muito fácil" with 6 blocks a point). A training block adds progress to the
## ratings it works; a rating that fills its bar rises one point for free, inside the
## archetype cap, and counts as a bought point (the next one costs more Mat Coins).
## The bar is BLOCKS_PER_POINT blocks for each point of the rating's old skill-point
## price: 12 blocks at 60, 28 at 80. That size is calibration.
## Example: CareerTraining.train(state, profile, ["cardio"], 1.0) -> ["cardio"] on the
## block that fills the bar, [] before.

const BLOCKS_PER_POINT: float = 4.0
## What a block works when nothing was chosen for it (a plan from before the choices).
const TARGETS: Dictionary = {
	"drill": ["submission_offense", "submission_defense"],
	"sparring": ["cardio"],
	"weights": ["strength"],
}
## The technical drills (operator 16/12/2026: "treino tecnico deixe escolher entre alguns
## que vao melhorar certas areas"): id -> [name, the ratings it works]. The list is mine.
const DRILLS: Dictionary = {
	"pass": ["PASSING", ["top_offense"]],
	"guard": ["GUARD", ["bottom_offense", "bottom_defense"]],
	"takedown": ["TAKEDOWNS", ["takedown_offense", "takedown_defense"]],
	"clinch": ["CLINCH", ["clinch_offense", "clinch_defense"]],
	"submission": ["SUBMISSIONS", ["submission_offense"]],
	"escape": ["ESCAPES", ["top_defense", "submission_defense"]],
}
## The strength gym (operator 16/12/2026: "deixe escolher 3 exercícios por sessão de
## gym"): id -> [name, the rating it works, its clip (MixamoMotion), where the repetition
## peaks in the clip (0..1: the bottom of the squat, the top of the push-up, the weight at
## its highest; -1 = a hold, GymBalance), what he holds (GymRoom.RESTS lays it), its
## command (GymReps, pressed at the peak; operator 17/12/2026: "ritmo, como na 2K")].
const EXERCISES: Dictionary = {
	"squat": ["BACK SQUAT", "strength", "MX_SQUAT", 0.55, "barbell", GymReps.STICK],
	"push_up": ["PUSH-UP", "strength", "MX_PUSH_UP", 0.5, "", GymReps.TRIGGER],
	"snatch": ["SNATCH", "explosion", "MX_SNATCH", 0.5, "barbell", GymReps.BOTH],
	"high_pull": ["HIGH PULL", "explosion", "MX_HIGH_PULL", 0.42, "kettlebell", GymReps.BOTH],
	"swing": ["KETTLEBELL SWING", "cardio", "MX_SWING", 0.5, "kettlebell", GymReps.CROSS],
	"plank": ["PLANK", "cardio", "MX_PLANK", -1.0, "", ""],
}
const SESSION_EXERCISES: int = 3
## A planned block is "<activity>" or "<activity>:<choice>" ("drill:guard",
## "weights:squat+snatch+plank"); CareerCatalog.action reads the activity.
const CHOICE_MARK: String = ":"
const CHOICE_JOIN: String = "+"


static func block_id(activity: String, choices: PackedStringArray) -> String:
	## block_id("weights", ["squat", "plank", "swing"]) -> "weights:squat+plank+swing"
	return activity if choices.is_empty() else activity + CHOICE_MARK + CHOICE_JOIN.join(choices)


static func chosen(block: String) -> PackedStringArray:
	## chosen("weights:squat+plank+swing") -> ["squat", "plank", "swing"]; "drill" -> []
	return block.get_slice(CHOICE_MARK, 1).split(CHOICE_JOIN, false) if CHOICE_MARK in block else PackedStringArray()


static func options(activity: String) -> Dictionary:
	## What the athlete chooses for an activity ({} = nothing to choose).
	return DRILLS if activity == "drill" else EXERCISES if activity == "weights" else {}


static func picks(activity: String) -> int:
	## How many of options() one block takes.
	return 1 if activity == "drill" else SESSION_EXERCISES if activity == "weights" else 0


static func choice_text(block: String) -> String:
	## choice_text("drill:guard") -> "GUARD"; "" with nothing chosen.
	var names: PackedStringArray = []
	var table: Dictionary = options(block.get_slice(CHOICE_MARK, 0))
	for choice: String in chosen(block):
		if table.has(choice):
			names.append(LocalText.label(str(table[choice][0])))
	return ", ".join(names)


static func targets(block: String, profile: CafProfile = null) -> PackedStringArray:
	## The ratings a planned block works, one entry a share of the block: targets(
	## "weights:squat+push_up+plank") -> ["strength", "strength", "cardio"]. Sparring is
	## free training: cardio and the two areas the archetype's game uses most. A recovery
	## block works nothing.
	var activity: String = block.get_slice(CHOICE_MARK, 0)
	var keys: PackedStringArray = []
	for choice: String in chosen(block):
		if activity == "drill" and DRILLS.has(choice):
			keys.append_array(PackedStringArray(DRILLS[choice][1]))
		elif activity == "weights" and EXERCISES.has(choice):
			keys.append(str(EXERCISES[choice][1]))
	if activity == "sparring" and profile != null:
		return PackedStringArray(["cardio"]) + game_areas(profile.archetype_id)
	return keys if not keys.is_empty() else PackedStringArray(TARGETS.get(activity, []))


static func game_areas(archetype_id: String, count: int = 2) -> PackedStringArray:
	## The offensive ratings of the heaviest tags of an archetype's GamePlan.
	## Example: game_areas("wrestler") -> ["takedown_offense", "top_offense"]
	var weights: Dictionary = GamePlan.WEIGHTS.get(archetype_id, {})
	var tags: Array = weights.keys().filter(func(tag: String) -> bool: return GrapplingAttributes.TAG_AREAS.has(tag))
	tags.sort_custom(func(a: String, b: String) -> bool: return float(weights[a]) > float(weights[b]))
	var areas: PackedStringArray = []
	for tag: String in tags:
		var area: String = str(GrapplingAttributes.TAG_AREAS[tag][0])
		if not area in areas and areas.size() < count:
			areas.append(area)
	return areas


static func needed(profile: CafProfile, key: String) -> float:
	## Blocks of work the rating's next free point takes. Example: a 60 -> 12.0.
	return BLOCKS_PER_POINT * CafProfile.upgrade_points(int(profile.ratings().get(key, 0)))


static func progress(state: CareerState, profile: CafProfile, key: String) -> float:
	## Share of the bar filled, 0..1.
	return clampf(float(state.training.get(key, 0.0)) / needed(profile, key), 0.0, 1.0)


static func open_keys(profile: CafProfile, keys: PackedStringArray) -> PackedStringArray:
	## The ratings of `keys` still under the archetype cap.
	var open: PackedStringArray = []
	for key: String in keys:
		if int(profile.ratings().get(key, CafArchetype.RATING_MAX)) < profile.rating_cap(key):
			open.append(key)
	return open


static func train(state: CareerState, profile: CafProfile, keys: PackedStringArray, blocks: float) -> PackedStringArray:
	## Splits `blocks` of work between the open ratings; returns the ones that rose.
	var raised: PackedStringArray = []
	var open: PackedStringArray = open_keys(profile, keys)
	for key: String in open:
		state.training[key] = float(state.training.get(key, 0.0)) + blocks / open.size()
		if _rise(state, profile, key):
			raised.append(key)
	return raised


static func _rise(state: CareerState, profile: CafProfile, key: String) -> bool:
	var bar: float = needed(profile, key)
	if float(state.training[key]) + 0.0001 < bar:
		return false
	state.training[key] = maxf(float(state.training[key]) - bar, 0.0)
	profile.upgrades[key] = int(profile.upgrades.get(key, 0)) + 1
	return true


static func rating_name(key: String) -> String:
	## rating_name("takedown_defense") -> "TAKEDOWN · DEFENSE", in the player's language.
	if CafArchetype.PHYSICAL_LABELS.has(key):
		return LocalText.label(str(CafArchetype.PHYSICAL_LABELS[key]))
	var area: String = key.get_slice("_", 0)
	return "%s · %s" % [LocalText.label(str(CafArchetype.SKILL_LABELS.get(area, area))), LocalText.label(key.get_slice("_", 1).to_upper())]


## A session played is worth up to this much more than a simulated one (operator
## 16/12/2026: playing "não deve ser uma trava e sim um treat"). Calibration.
const PLAYED_BONUS: float = 0.5


static func grade_block(state: CareerState, slot: int, grade: float) -> float:
	## Keeps what the session played for a block is worth until the week runs; `grade`
	## 0..1. Example: grade_block(state, 1, 0.7) -> 1.35
	var worth: float = 1.0 + PLAYED_BONUS * clampf(grade, 0.0, 1.0)
	state.session_grades[str(slot)] = worth
	return worth


static func block_worth(state: CareerState, slot: int) -> float:
	## 1.0 for a block nobody played.
	return float(state.session_grades.get(str(slot), 1.0)) + CareerRelations.camp_bonus(state)


static func played(state: CareerState, slot: int) -> bool:
	return state.session_grades.has(str(slot))


static func playable(block: String) -> bool:
	## The sessions the athlete can play: strength, the technical drill and sparring. What
	## a session trains is chosen there (operator 17/12/2026: "deixe eu escolher no gym").
	return block.get_slice(CHOICE_MARK, 0) in ["weights", "drill", "sparring"]
