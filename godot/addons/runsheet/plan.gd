extends RefCounted
## RunSheet plan file parser, shared by the editor plugin (button text and estimate) and the runner.
##
## Syntax: "#" lines and empty lines are ignored. "name:", "warmup:" and "duration:" are header lines
## (seconds). Every other line is a run: "<label> | key=value | key=value ...".

const SETTING_PLAN_FILE := "runsheet/plan_file"
const SETTING_REPORT_DIR := "runsheet/report_dir"
const DEFAULT_PLAN_FILE := "res://runsheet/test-plan.txt"
const DEFAULT_REPORT_DIR := "res://runsheet/reports"
const SETTING_LABEL_FONT_SIZE := "runsheet/label_font_size"
const DEFAULT_LABEL_FONT_SIZE := 28

const DEFAULT_WARMUP := 5.0
const DEFAULT_DURATION := 30.0
## Added per run to the time estimate (scene loading and switching)
const RUN_OVERHEAD_SECONDS := 1.0
const RESERVED_KEYS: Array[String] = ["scene", "warmup", "duration"]

var name := ""
## Header values as text; empty = not given (the default is used)
var warmup_text := ""
var duration_text := ""
## One entry per run line: { "label": String, "pairs": Array[PackedStringArray] ([key, value]),
## "settings_text": String, "error": String (syntax error of the line, empty = none) }
var runs: Array[Dictionary] = []


static func plan_path() -> String:
	return str(ProjectSettings.get_setting(SETTING_PLAN_FILE, DEFAULT_PLAN_FILE))


static func report_dir() -> String:
	return str(ProjectSettings.get_setting(SETTING_REPORT_DIR, DEFAULT_REPORT_DIR))


func parse(text: String) -> void:
	name = ""
	warmup_text = ""
	duration_text = ""
	runs.clear()
	for raw_line: String in text.split("\n"):
		var line := raw_line.strip_edges()
		if line.is_empty() or line.begins_with("#"):
			continue
		var lower := line.to_lower()
		if lower.begins_with("name:"):
			if name.is_empty():
				name = line.substr(5).strip_edges()
			continue
		if lower.begins_with("warmup:"):
			warmup_text = line.substr(7).strip_edges()
			continue
		if lower.begins_with("duration:"):
			duration_text = line.substr(9).strip_edges()
			continue
		runs.append(_parse_run(line))


func _parse_run(line: String) -> Dictionary:
	var parts := line.split("|")
	var pairs: Array[PackedStringArray] = []
	var texts: PackedStringArray = []
	var error := ""
	for k in range(1, parts.size()):
		var part := parts[k].strip_edges()
		if part.is_empty():
			continue
		texts.append(part)
		var eq := part.find("=")
		var key := part.substr(0, eq).strip_edges() if eq >= 0 else ""
		if key.is_empty():
			if error.is_empty():
				error = "bad setting '%s' (expected key=value)" % part
			continue
		pairs.append(PackedStringArray([key, part.substr(eq + 1).strip_edges()]))
	return {
		"label": parts[0].strip_edges(),
		"pairs": pairs,
		"settings_text": " ".join(texts),
		"error": error,
	}


## Value of a key in a run line, or "" when the key is not given (the last one wins)
static func run_value(run: Dictionary, key: String) -> String:
	var value := ""
	for pair: PackedStringArray in run["pairs"]:
		if pair[0] == key:
			value = pair[1]
	return value


static func run_has(run: Dictionary, key: String) -> bool:
	for pair: PackedStringArray in run["pairs"]:
		if pair[0] == key:
			return true
	return false


## Warm-up and duration of a run: { "warmup": float, "duration": float, "error": String }.
## The run line overrides the plan header, the header overrides the defaults. On an error the
## invalid value is replaced by its default (used by the estimate only).
func run_times(run: Dictionary) -> Dictionary:
	var result := { "warmup": DEFAULT_WARMUP, "duration": DEFAULT_DURATION, "error": "" }
	var warmup := warmup_text
	var warmup_source := "plan header"
	if run_has(run, "warmup"):
		warmup = run_value(run, "warmup")
		warmup_source = "run line"
	if not warmup.is_empty() or warmup_source == "run line":
		if warmup.is_valid_float() and warmup.to_float() >= 0.0:
			result["warmup"] = warmup.to_float()
		else:
			result["error"] = "bad warmup '%s' in %s (needs a number >= 0)" % [warmup, warmup_source]
	var duration := duration_text
	var duration_source := "plan header"
	if run_has(run, "duration"):
		duration = run_value(run, "duration")
		duration_source = "run line"
	if not duration.is_empty() or duration_source == "run line":
		if duration.is_valid_float() and duration.to_float() > 0.0:
			result["duration"] = duration.to_float()
		elif str(result["error"]).is_empty():
			result["error"] = "bad duration '%s' in %s (needs a number > 0)" % [duration, duration_source]
	return result


## Expected seconds of the whole series: warm-up + duration + overhead for every run line
func estimate_seconds() -> float:
	var total := 0.0
	for run: Dictionary in runs:
		var times := run_times(run)
		total += float(times["warmup"]) + float(times["duration"]) + RUN_OVERHEAD_SECONDS
	return total


## Text of the sample plan: the addon's demo scene with 100 / 400 / 800 dots
static func sample_plan_text(demo_scene: String) -> String:
	var lines: PackedStringArray = [
		"# RunSheet sample plan: runs the demo scene that comes with the addon",
		"# (%s). Edit this file or replace it with your own plan." % demo_scene,
		"name: demo",
		"warmup: 2",
		"duration: 5",
	]
	for count: int in [100, 400, 800]:
		lines.append("%d dots | scene=%s | count=%d" % [count, demo_scene, count])
	return "\n".join(lines) + "\n"


## Writes the sample plan to `path` (missing folders are created). An existing file is never
## touched: then ERR_ALREADY_EXISTS is returned.
static func write_sample_plan(path: String, demo_scene: String) -> Error:
	if FileAccess.file_exists(path):
		return ERR_ALREADY_EXISTS
	var dir_error := DirAccess.make_dir_recursive_absolute(path.get_base_dir())
	if dir_error != OK:
		return dir_error
	var file := FileAccess.open(path, FileAccess.WRITE)
	if file == null:
		return FileAccess.get_open_error()
	var stored := file.store_string(sample_plan_text(demo_scene))
	file.close()
	return OK if stored else ERR_FILE_CANT_WRITE


## "m:ss" (minutes may go above 59)
static func format_minutes(seconds: float) -> String:
	var s := int(round(seconds))
	return "%d:%02d" % [s / 60, s % 60]
