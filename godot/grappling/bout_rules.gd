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
## Other federations (points/advantages, sudden-death overtime, ...) plug in as
## new entries in RULESETS with their own `scoring` value.
## Example: var rules := BoutRules.named("ufc_bjj_title"); rules.round_seconds -> 300.0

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
		"clock_scale": 2.5,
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
		"clock_scale": 2.5,
	},
}
const DEFAULT_RULESET: String = "ufc_bjj"

var id: String = DEFAULT_RULESET
var title: String = ""
var rounds: int = 3
var round_seconds: float = 300.0
var rest_seconds: float = 60.0
var judges: int = 3
var scoring: String = "ten_point_must"
## Closed scoring (UFC BJJ, like MMA): judges' cards stay hidden until the decision.
var open_scoring: bool = false
var championship: bool = false
var championship_seconds: float = 0.0
var championship_rest_seconds: float = 0.0
## Game clock speed: the official 5:00 shows, but runs 2.5x faster (2:00 real),
## like a sports game's quarter length (operator 27/11/2026).
var clock_scale: float = 1.0


static func named(ruleset: String) -> BoutRules:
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
	rules.championship_seconds = float(data.get("championship_seconds", 0.0))
	rules.championship_rest_seconds = float(data.get("championship_rest_seconds", 0.0))
	rules.clock_scale = float(data.get("clock_scale", 1.0))
	return rules
