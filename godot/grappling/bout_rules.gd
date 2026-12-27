class_name BoutRules
extends RefCounted
## Match format of one federation/event. Every BJJ federation or event has its
## own rules, so the arena reads a ruleset by id instead of hard-coding one.
## Implemented: UFC BJJ ("UFC BJJ Rules and Scoring", ufc.com.br, 23/06/2025):
## - 3 rounds of 5 min, 1 min rest after every round but the last;
## - each round judged individually by 3 judges, 10-Point Must (10-9 close,
##   10-8 overwhelmingly dominant, 10-7 completely dominant incl. near-finish);
## - criteria in order: bout-ending techniques (effective submission attempts),
##   initiation of action (takedowns, passes, sweeps), duration of control;
## - championship bouts: if the 3 rounds end in a draw, one 3-min round after a
##   2-min rest, judged solely on that round; a submission ends it at once;
## - closed scoring: the cards are only read with the decision.
## IBJJF No-Gi black belt adult (AGENTS.md, operator spec
## "regras_ranking_e_hud_ibjjf_no_gi", 29/11/2026): one 10-min bout, open
## scoring with points / advantages / penalties (IbjjfScoring), heel hooks
## legal, square mat in a convention hall. Opens stream on YouTube, Grand
## Slams on FloGrappling.
## UFC BJJ Opens ("UFC BJJ Opens Rulebook" V4, AGENTS.md,
## operator 03/12/2026): open tournaments on octagons drawn on white mats on
## an arena floor. Adult black belt: one 6-min round with positive and
## negative points (OpensMatch); the gold medal final is 6 min submission-only
## (negative points only), 1 min rest and a 4-min overtime with points.
## Example: var rules := BoutRules.named("ufc_bjj_title"); rules.round_seconds -> 300.0

## Game clock speed of every ruleset: 2.5x since 27/11/2026, 4x since
## 01/12/2026 (operator: "acelere mais o relógio"): a 10:00 IBJJF match takes
## 2:30 real, a 5:00 UFC BJJ round 1:15.
const GAME_CLOCK_SCALE: float = 4.0
const RULESETS: Dictionary = {
	"ufc_bjj":
	{
		"title": "UFC BJJ",
		"rounds": 3,
		"round_seconds": 300.0,
		"rest_seconds": 60.0,
		"judges": 3,
		"scoring": "ten_point_must",
		"open_scoring": false,
		"championship": false,
		"clock_scale": GAME_CLOCK_SCALE,
	},
	"ufc_bjj_title":
	{
		"title": "UFC BJJ — Title Bout",
		"rounds": 3,
		"round_seconds": 300.0,
		"rest_seconds": 60.0,
		"judges": 3,
		"scoring": "ten_point_must",
		"open_scoring": false,
		"championship": true,
		"championship_seconds": 180.0,
		"championship_rest_seconds": 120.0,
		"clock_scale": GAME_CLOCK_SCALE,
	},
	"ibjjf_open":
	{
		"title": "IBJJF No-Gi Open",
		"rounds": 1,
		"round_seconds": 600.0,
		"rest_seconds": 0.0,
		"judges": 0,
		"scoring": "points",
		"open_scoring": true,
		"clock_scale": GAME_CLOCK_SCALE,
		"venue": "ibjjf_mat",
		"broadcast": "youtube",
		"event_title": "IBJJF RIO NO-GI OPEN",
		"event_art": "res://assets/career/events/ibjjf_open.png",
		"mat_label": "MAT 08",
	},
	# Sparring in the academy (operator 16/12/2026: "sparring é tipo um treino livre"):
	# the IBJJF board on a five-minute roll. The length is my calibration.
	"academy_roll":
	{
		"title": "Academy roll",
		"rounds": 1,
		"round_seconds": 300.0,
		"rest_seconds": 0.0,
		"judges": 0,
		"scoring": "points",
		"open_scoring": true,
		"clock_scale": GAME_CLOCK_SCALE,
		"venue": "academy",
		"broadcast": "training",
		"event_title": "ACADEMY",
		"mat_label": "",
	},
	"ibjjf_grand_slam":
	{
		"title": "IBJJF No-Gi Grand Slam",
		"rounds": 1,
		"round_seconds": 600.0,
		"rest_seconds": 0.0,
		"judges": 0,
		"scoring": "points",
		"open_scoring": true,
		"clock_scale": GAME_CLOCK_SCALE,
		"venue": "ibjjf_mat",
		"broadcast": "flograppling",
		"event_title": "IBJJF PAN NO-GI CHAMPIONSHIP",
		"event_art": "res://assets/career/events/ibjjf_pans.png",
		"mat_label": "MAT 08",
	},
	# The same bouts in the gi (operator 27/12/2026): IbjjfScoring.prohibited takes the heel
	# hooks out, GiWear dresses both.
	"ibjjf_gi_open":
	{
		"title": "IBJJF Gi Open",
		"rounds": 1,
		"round_seconds": 600.0,
		"rest_seconds": 0.0,
		"judges": 0,
		"scoring": "points",
		"open_scoring": true,
		"clock_scale": GAME_CLOCK_SCALE,
		"venue": "ibjjf_mat",
		"broadcast": "youtube",
		"event_title": "IBJJF RIO GI OPEN",
		"event_art": "res://assets/career/events/ibjjf_open_gi.png",
		"mat_label": "MAT 08",
	},
	"ibjjf_gi_grand_slam":
	{
		"title": "IBJJF Gi Grand Slam",
		"rounds": 1,
		"round_seconds": 600.0,
		"rest_seconds": 0.0,
		"judges": 0,
		"scoring": "points",
		"open_scoring": true,
		"clock_scale": GAME_CLOCK_SCALE,
		"venue": "ibjjf_mat",
		"broadcast": "flograppling",
		"event_title": "IBJJF PAN GI CHAMPIONSHIP",
		"event_art": "res://assets/career/events/ibjjf_pans_gi.png",
		"mat_label": "MAT 08",
	},
	"ufc_bjj_opens":
	{
		"title": "UFC BJJ Opens",
		"rounds": 1,
		"round_seconds": 360.0,
		"rest_seconds": 0.0,
		"judges": 0,
		"scoring": "points",
		"points_board": POINTS_BOARD_OPENS,
		"open_scoring": true,
		"clock_scale": GAME_CLOCK_SCALE,
		"venue": "ufc_opens_floor",
		"broadcast": "ufc_fight_pass",
		"event_title": "UFC BJJ OPENS · BLACK BELT ADULT",
		"mat_label": "OCTAGON 2",
	},
	"ufc_bjj_opens_final":
	{
		"title": "UFC BJJ Opens — Gold Medal Final",
		"rounds": 1,
		"round_seconds": 360.0,
		"rest_seconds": 0.0,
		"judges": 0,
		"scoring": "points",
		"points_board": POINTS_BOARD_OPENS,
		"submission_only_regulation": true,
		"championship_seconds": 240.0,
		"championship_rest_seconds": 60.0,
		"open_scoring": true,
		"clock_scale": GAME_CLOCK_SCALE,
		"venue": "ufc_opens_floor",
		"broadcast": "ufc_fight_pass",
		"event_title": "UFC BJJ OPENS · GOLD MEDAL FINAL",
		"mat_label": "OCTAGON 2",
	},
}
const POINTS_BOARD_OPENS: String = "ufc_opens"
const IBJJF_GI_OPEN: String = "ibjjf_gi_open"
const IBJJF_GI_GRAND_SLAM: String = "ibjjf_gi_grand_slam"
const GI_RULESETS: PackedStringArray = [IBJJF_GI_OPEN, IBJJF_GI_GRAND_SLAM]
const IBJJF_RULESETS: PackedStringArray = ["ibjjf_open", "ibjjf_grand_slam", IBJJF_GI_OPEN, IBJJF_GI_GRAND_SLAM]
const UFC_OPENS: String = "ufc_bjj_opens"
const UFC_OPENS_FINAL: String = "ufc_bjj_opens_final"
const VENUE_UFC_OPENS: String = "ufc_opens_floor"
const VENUE_BOWL: String = "bowl"
const VENUE_IBJJF_MAT: String = "ibjjf_mat"
const VENUE_ADCC_MAT: String = "adcc_mat"
const VENUE_ADCC_WORLDS: String = "adcc_worlds_stadium"
## The athlete's own academy (DojoRoom): training rolls of the career, no event.
const VENUE_ACADEMY: String = "academy"
## Career draws one mat per bracket from [label format, count].
const VENUE_MATS: Dictionary = {
	VENUE_IBJJF_MAT: ["MAT %02d", 10],
	VENUE_ADCC_MAT: ["MAT %02d", 12],
	VENUE_ADCC_WORLDS: ["MAT %02d", 3],
	VENUE_UFC_OPENS: ["OCTAGON %d", 6],
}
const ACADEMY_ROLL: String = "academy_roll"
const ADCC_WORLDS: String = "adcc_worlds"
const WORLDS_SUPERFIGHT: String = "adcc_worlds_superfight"
const WORLDS_BRONZE: String = "adcc_worlds_bronze"
const WORLDS_ABSOLUTE_FINAL: String = "adcc_worlds_absolute_final"
const WORLDS_MAT3: String = "adcc_worlds_mat3"
const ADCC_OPEN: String = "adcc_open"
const ADCC_TRIALS: String = "adcc_trials"
const ADCC_FINAL_SUFFIX: String = "_final"
const DEFAULT_RULESET: String = "ufc_bjj"

var id: String = DEFAULT_RULESET
var title: String = ""
var rounds: int = 3
var round_seconds: float = 300.0
var rest_seconds: float = 60.0
var max_overtimes: int = 1
var mat_half_m: float = 4.0
var opening_negatives: bool = false
var judges: int = 3
var scoring: String = "ten_point_must"
## Closed scoring (UFC BJJ, like MMA): judges' cards stay hidden until the decision.
var open_scoring: bool = false
var championship: bool = false
## Which points board a "points" ruleset keeps ("" = IBJJF, POINTS_BOARD_OPENS).
var points_board: String = ""
## Opens gold medal final: no positive points in regulation; if nobody taps,
## championship_rest_seconds of rest and championship_seconds of overtime.
var submission_only_regulation: bool = false
var championship_seconds: float = 0.0
var championship_rest_seconds: float = 0.0
## Game clock speed: the official 5:00 shows, but runs GAME_CLOCK_SCALE faster,
## like a sports game's quarter length (operator 27/11/2026, 01/12/2026).
var clock_scale: float = 1.0
## Where the bout happens (VENUE_BOWL or VENUE_IBJJF_MAT) and who streams it.
var venue: String = VENUE_BOWL
var broadcast: String = "ufc_fight_pass"
## Broadcast banner text ("IBJJF PAN NO-GI CHAMPIONSHIP", "MAT 08").
var event_title: String = ""
var mat_label: String = ""
## Poster of the event hung in its venue ("" = none).
var event_art: String = ""


func uses_points() -> bool:
	## IBJJF-style open scoreboard (points, advantages, penalties) instead of judges.
	return scoring == "points"


static func is_gi(ruleset: String) -> bool:
	## Whether the bout is fought in the gi. Example: is_gi("ibjjf_gi_open") -> true
	return ruleset in GI_RULESETS


func is_adcc() -> bool:
	return scoring == "adcc"


func is_opens() -> bool:
	## UFC BJJ Opens board: positive and negative points, no advantages.
	return points_board == POINTS_BOARD_OPENS


static func _adcc(ruleset: String) -> BoutRules:
	var rules: BoutRules = BoutRules.new()
	var final_bout: bool = ruleset.ends_with(ADCC_FINAL_SUFFIX)
	rules.opening_negatives = final_bout
	rules.id = ruleset
	rules.venue = VENUE_ADCC_MAT
	rules.scoring = "adcc"
	rules.open_scoring = true
	rules.rounds = 1
	rules.judges = 0
	rules.rest_seconds = 0.0
	rules.round_seconds = 480.0 if final_bout else 360.0
	rules.championship_seconds = rules.round_seconds * 0.5
	rules.clock_scale = GAME_CLOCK_SCALE
	rules.broadcast = "flograppling"
	rules.title = "ADCC Trials" if ruleset.begins_with(ADCC_TRIALS) else "ADCC Open"
	rules.event_title = rules.title.to_upper() + (" · FINAL" if final_bout else "")
	rules.mat_label = "MAT 03"
	return rules


static func named(ruleset: String) -> BoutRules:
	if ruleset in [ADCC_WORLDS, ADCC_WORLDS + ADCC_FINAL_SUFFIX, WORLDS_MAT3, WORLDS_BRONZE, WORLDS_SUPERFIGHT, WORLDS_ABSOLUTE_FINAL]:
		var world: BoutRules = _adcc(ruleset)
		world.venue = VENUE_ADCC_WORLDS
		world.mat_half_m = 5.0
		world.opening_negatives = ruleset.ends_with(ADCC_FINAL_SUFFIX) or ruleset == WORLDS_SUPERFIGHT
		world.round_seconds = 1200.0 if world.opening_negatives else 600.0
		world.championship_seconds = world.round_seconds * 0.5
		world.max_overtimes = 2 if world.opening_negatives else 1
		world.mat_label = "MAT 02" if world.opening_negatives or ruleset == WORLDS_BRONZE else ("MAT 03" if ruleset == WORLDS_MAT3 else "MAT 01")
		world.title = "ADCC World Championship"
		var stage: String = {WORLDS_BRONZE: "THIRD PLACE", WORLDS_SUPERFIGHT: "SUPERFIGHT", WORLDS_ABSOLUTE_FINAL: "ABSOLUTE FINAL", ADCC_WORLDS + ADCC_FINAL_SUFFIX: "FINAL"}.get(ruleset, "QUALIFIER")
		world.event_title = world.title.to_upper() + " · " + stage
		return world
	if ruleset.trim_suffix(ADCC_FINAL_SUFFIX) in [ADCC_OPEN, ADCC_TRIALS]:
		return _adcc(ruleset)
	var rules: BoutRules = BoutRules.new()
	var data: Dictionary = RULESETS.get(ruleset, RULESETS[DEFAULT_RULESET]) as Dictionary
	rules.id = ruleset if RULESETS.has(ruleset) else DEFAULT_RULESET
	rules.title = str(data["title"])
	rules.rounds = int(data["rounds"])
	rules.round_seconds = float(data["round_seconds"])
	rules.rest_seconds = float(data["rest_seconds"])
	rules.judges = int(data["judges"])
	rules.scoring = str(data["scoring"])
	rules.open_scoring = bool(data.get("open_scoring", false))
	rules.championship = bool(data.get("championship", false))
	rules.points_board = str(data.get("points_board", ""))
	rules.submission_only_regulation = bool(data.get("submission_only_regulation", false))
	rules.championship_seconds = float(data.get("championship_seconds", 0.0))
	rules.championship_rest_seconds = float(data.get("championship_rest_seconds", 0.0))
	rules.clock_scale = float(data.get("clock_scale", 1.0))
	rules.venue = str(data.get("venue", VENUE_BOWL))
	rules.broadcast = str(data.get("broadcast", "ufc_fight_pass"))
	rules.event_title = str(data.get("event_title", rules.title.to_upper()))
	rules.mat_label = str(data.get("mat_label", ""))
	rules.event_art = str(data.get("event_art", ""))
	return rules


static func mat_labels(hall: String) -> PackedStringArray:
	## Every mat of a hall as its signs write it; none where the mat does not change.
	## Example: mat_labels(VENUE_UFC_OPENS)[1] -> "OCTAGON 2"
	var out: PackedStringArray = []
	if not VENUE_MATS.has(hall):
		return out
	for number: int in range(1, int(VENUE_MATS[hall][1]) + 1):
		out.append(str(VENUE_MATS[hall][0]) % number)
	return out
