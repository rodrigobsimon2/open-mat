extends Node
## RunSheet runner: root of boot.tscn. It stays under the tree root for the whole series and runs every
## run line of the plan with a freshly loaded scene: settings applied before the target's _ready, then
## a warm-up and a measured time (real time), then the next line. At the end it writes the summary
## (TXT and CSV) and quits. Each run's scene becomes the current scene; the runner itself is never
## freed by it.

const PlanScript := preload("plan.gd")
const TARGET_GROUP := "runsheet_target"
const FALLBACK_VERSION := "0.1.0"
const COLUMNS: Array[String] = [
	"run", "label", "settings", "status", "warmup_s", "measured_s", "frames",
	"fps_avg", "frame_ms_avg", "frame_ms_p95", "frame_ms_max", "process_peak_ms", "physics_peak_ms",
	"mem_static_mb", "draw_calls", "nodes",
]
## Godot publishes the process / physics monitors once per second, as the slowest frame of the last
## (about one) second. A value read in the first 2 s of the measured time can still contain frames of
## the warm-up or the scene load, so the peak columns ignore that part.
const PEAK_SKIP_SECONDS := 2.0
## Optional methods of the target node
const METHOD_START := "start_test_measurement"
const METHOD_METRICS := "get_test_metrics"

enum Phase { IDLE, WARMUP, MEASURED }

var _plan: PlanScript
var _plan_path := ""
var _run_index := -1
## One Dictionary per finished or skipped run: column name -> text (missing column = "-")
var _rows: Array[Dictionary] = []
## Columns from get_test_metrics(), in order of first appearance
var _custom_columns: Array[String] = []
var _report_path := ""
var _started_at := ""

var _scene: Node = null
var _target: Node = null
var _phase := Phase.IDLE
var _phase_start_usec := 0
var _warmup := 0.0
var _duration := 0.0
var _warmup_measured := 0.0

# Measured time only. The frame time buffer is allocated before the measured time starts and only
# grows (doubles) if a run has more frames than expected.
var _frames := 0
var _last_frame_usec := 0
var _frame_usec := PackedInt64Array()
var _monitor_samples := 0
## Samples after PEAK_SKIP_SECONDS (0 = the peak columns stay "-")
var _peak_samples := 0
var _process_peak := 0.0
var _physics_peak := 0.0
var _mem_static_max := 0.0
var _draw_calls_max := 0.0
var _nodes_max := 0.0

# Values replaced during the series, restored before quitting
var _saved_vsync := DisplayServer.VSYNC_ENABLED
var _saved_max_fps := 0
var _saved_low_processor := false
var _timing_changed := false

var _label: Label
var _label_seconds := -1


func _ready() -> void:
	# Keep timing and switching runs even if a run pauses the tree
	process_mode = Node.PROCESS_MODE_ALWAYS
	_build_label()
	_plan_path = PlanScript.plan_path()
	if not FileAccess.file_exists(_plan_path):
		_quit_with_message("RunSheet: plan file not found: " + _plan_path)
		return
	_plan = PlanScript.new()
	_plan.parse(FileAccess.get_file_as_string(_plan_path))
	if _plan.runs.is_empty():
		_quit_with_message("RunSheet: the plan has no run lines: " + _plan_path)
		return
	_set_unlimited_timing()
	_started_at = Time.get_datetime_string_from_system(false, true)
	_report_path = _make_report_path()
	print("RunSheet: series '%s', %d runs, summary: %s" % [
			_plan.name, _plan.runs.size(), ProjectSettings.globalize_path(_report_path)])
	# The tree root is busy adding the boot scene now, so the first run starts deferred
	_start_next_run.call_deferred()


func _quit_with_message(message: String) -> void:
	push_warning(message)
	print(message)
	get_tree().quit.call_deferred()


## Vsync off, no fps limit, low processor mode off: for the series only, the project settings are
## not changed
func _set_unlimited_timing() -> void:
	_saved_vsync = DisplayServer.window_get_vsync_mode()
	_saved_max_fps = Engine.max_fps
	_saved_low_processor = OS.low_processor_usage_mode
	DisplayServer.window_set_vsync_mode(DisplayServer.VSYNC_DISABLED)
	Engine.max_fps = 0
	OS.low_processor_usage_mode = false
	_timing_changed = true


func _restore_timing() -> void:
	if not _timing_changed:
		return
	DisplayServer.window_set_vsync_mode(_saved_vsync)
	Engine.max_fps = _saved_max_fps
	OS.low_processor_usage_mode = _saved_low_processor
	_timing_changed = false


func _process(_delta: float) -> void:
	if _phase == Phase.IDLE:
		return
	var now := Time.get_ticks_usec()
	if _phase == Phase.WARMUP:
		var warm := float(now - _phase_start_usec) / 1000000.0
		if warm >= _warmup:
			_warmup_measured = warm
			_begin_measurement(now)
			_update_label(_duration)
		else:
			_update_label(_warmup - warm + _duration)
		return

	# Measured time: no allocation, no output, the label changes at most once per second
	if _frames == _frame_usec.size():
		_frame_usec.resize(_frame_usec.size() * 2)
	_frame_usec[_frames] = now - _last_frame_usec
	_last_frame_usec = now
	_frames += 1
	_monitor_samples += 1
	_mem_static_max = maxf(_mem_static_max, Performance.get_monitor(Performance.MEMORY_STATIC))
	_draw_calls_max = maxf(_draw_calls_max, Performance.get_monitor(Performance.RENDER_TOTAL_DRAW_CALLS_IN_FRAME))
	_nodes_max = maxf(_nodes_max, Performance.get_monitor(Performance.OBJECT_NODE_COUNT))
	var elapsed := float(now - _phase_start_usec) / 1000000.0
	if elapsed >= PEAK_SKIP_SECONDS:
		_peak_samples += 1
		_process_peak = maxf(_process_peak, Performance.get_monitor(Performance.TIME_PROCESS))
		_physics_peak = maxf(_physics_peak, Performance.get_monitor(Performance.TIME_PHYSICS_PROCESS))
	if elapsed >= _duration:
		_finish_run(elapsed)
		return
	_update_label(_duration - elapsed)


# ---------------------------------------------------------------------------------------------------
# Runs

func _start_next_run() -> void:
	_run_index += 1
	if _run_index >= _plan.runs.size():
		_label.text = ""
		_write_report()
		print("RunSheet: series finished, summary written to " + ProjectSettings.globalize_path(_report_path))
		_restore_timing()
		get_tree().quit()
		return
	var run: Dictionary = _plan.runs[_run_index]
	var error := _prepare_run(run)
	if not error.is_empty():
		print("RunSheet: run %d/%d '%s' SKIPPED: %s" % [_run_index + 1, _plan.runs.size(), run["label"], error])
		_rows.append(_base_row(run, "SKIPPED: " + error))
		_write_report()
		_start_next_run.call_deferred()
		return
	# Frame time buffer for the expected frames (about 1000 fps), so the measured time does not allocate
	_frame_usec.resize(maxi(1024, int(_duration * 1000.0)))
	var tree := get_tree()
	tree.paused = false
	tree.root.add_child(_scene)
	tree.current_scene = _scene
	_phase = Phase.WARMUP
	_phase_start_usec = Time.get_ticks_usec()
	_frames = 0
	_label_seconds = -1
	_update_label(_warmup + _duration)


func _begin_measurement(now: int) -> void:
	_phase = Phase.MEASURED
	_phase_start_usec = now
	_last_frame_usec = now
	_frames = 0
	_monitor_samples = 0
	_peak_samples = 0
	_process_peak = 0.0
	_physics_peak = 0.0
	_mem_static_max = 0.0
	_draw_calls_max = 0.0
	_nodes_max = 0.0
	if is_instance_valid(_target) and _target.has_method(METHOD_START):
		_target.call(METHOD_START)


func _finish_run(measured: float) -> void:
	_phase = Phase.IDLE
	var run: Dictionary = _plan.runs[_run_index]
	var row := _base_row(run, "OK")
	row["warmup_s"] = "%.2f" % _warmup_measured
	row["measured_s"] = "%.2f" % measured
	row["frames"] = str(_frames)
	if _frames > 0:
		var times := _frame_usec.slice(0, _frames)
		times.sort()
		var total := 0
		for t in times:
			total += t
		row["fps_avg"] = "%.1f" % (_frames / measured)
		row["frame_ms_avg"] = "%.3f" % (total / 1000.0 / _frames)
		row["frame_ms_p95"] = "%.3f" % (times[ceili(0.95 * _frames) - 1] / 1000.0)
		row["frame_ms_max"] = "%.3f" % (times[_frames - 1] / 1000.0)
	if _peak_samples > 0:
		row["process_peak_ms"] = "%.3f" % (_process_peak * 1000.0)
		row["physics_peak_ms"] = "%.3f" % (_physics_peak * 1000.0)
	if _monitor_samples > 0:
		# Static memory is only tracked in debug builds, draw calls need a real renderer
		if OS.is_debug_build() and _mem_static_max > 0.0:
			row["mem_static_mb"] = "%.1f" % (_mem_static_max / 1048576.0)
		if not _is_headless():
			row["draw_calls"] = str(int(_draw_calls_max))
		row["nodes"] = str(int(_nodes_max))
	_add_custom_metrics(row)
	_rows.append(row)
	_write_report()
	_unload_scene()
	_start_next_run.call_deferred()


## Adds the values of the target's get_test_metrics() to the row (the run stays OK on any problem)
func _add_custom_metrics(row: Dictionary) -> void:
	if not is_instance_valid(_target) or not _target.has_method(METHOD_METRICS):
		return
	var result: Variant = _target.call(METHOD_METRICS)
	if typeof(result) != TYPE_DICTIONARY:
		print("RunSheet: %s() of run %d returned %s, not a Dictionary; ignored" % [
				METHOD_METRICS, _run_index + 1, type_string(typeof(result))])
		return
	var metrics: Dictionary = result
	for key: Variant in metrics:
		var column := str(key)
		if COLUMNS.has(column):
			column = "custom_" + column
		var value: Variant = metrics[key]
		var text := ""
		match typeof(value):
			TYPE_BOOL, TYPE_INT, TYPE_FLOAT, TYPE_STRING, TYPE_STRING_NAME:
				text = str(value)
			_:
				print("RunSheet: metric '%s' of run %d has an unsupported type (%s); ignored" % [
						column, _run_index + 1, type_string(typeof(value))])
				continue
		if not _custom_columns.has(column):
			_custom_columns.append(column)
		row[column] = text


func _base_row(run: Dictionary, status: String) -> Dictionary:
	return {
		"run": str(_run_index + 1),
		"label": str(run["label"]),
		"settings": str(run["settings_text"]),
		"status": status,
	}


func _unload_scene() -> void:
	var tree := get_tree()
	var current := tree.current_scene
	tree.current_scene = null
	# The run's scene may have switched scenes by itself: remove both, never the runner
	for node: Variant in [_scene, current]:
		if is_instance_valid(node) and node != self:
			if node.get_parent() != null:
				node.get_parent().remove_child(node)
			node.queue_free()
	_scene = null
	_target = null


## Loads and instantiates the run's scene (not added to the tree yet) and applies its settings to the
## target. Returns the reason for a skip, or "" when the run can start. Nothing is applied unless
## every setting of the line is valid.
func _prepare_run(run: Dictionary) -> String:
	if not str(run["error"]).is_empty():
		return str(run["error"])
	var times := _plan.run_times(run)
	if not str(times["error"]).is_empty():
		return str(times["error"])
	_warmup = times["warmup"]
	_duration = times["duration"]

	var scene_path := PlanScript.run_value(run, "scene")
	if not PlanScript.run_has(run, "scene"):
		scene_path = str(ProjectSettings.get_setting("application/run/main_scene", ""))
		if scene_path.is_empty():
			return "no scene given and no main scene set"
	if scene_path.is_empty() or not ResourceLoader.exists(scene_path):
		return "scene cannot be loaded: '%s'" % scene_path
	# A fresh copy of the scene for every run, also when the same scene repeats
	var packed := ResourceLoader.load(scene_path, "PackedScene", ResourceLoader.CACHE_MODE_REPLACE) as PackedScene
	if packed == null:
		return "scene cannot be loaded: '%s'" % scene_path
	var instance := packed.instantiate()
	if instance == null:
		return "scene cannot be instantiated: '%s'" % scene_path

	var target := _find_target(instance)
	var settings: Array[PackedStringArray] = []
	for pair: PackedStringArray in run["pairs"]:
		if not PlanScript.RESERVED_KEYS.has(pair[0]):
			settings.append(pair)
	if not settings.is_empty() and target == null:
		instance.free()
		return "settings given but no node in group '%s' in '%s'" % [TARGET_GROUP, scene_path]
	# Check every setting first, then apply them all (before the target's _ready)
	var values: Array = []
	for pair: PackedStringArray in settings:
		var converted := _convert(target, pair[0], pair[1])
		if not str(converted["error"]).is_empty():
			instance.free()
			return str(converted["error"])
		values.append(converted["value"])
	for k in settings.size():
		target.set(settings[k][0], values[k])
	_scene = instance
	_target = target
	return ""


## The first node in the target group (the group must be stored in the scene or added in _init)
func _find_target(node: Node) -> Node:
	if node.is_in_group(TARGET_GROUP):
		return node
	for child: Node in node.get_children():
		var found := _find_target(child)
		if found != null:
			return found
	return null


## Converts the text to the type of the property's current value: { "value": Variant, "error": String }
func _convert(target: Node, key: String, text: String) -> Dictionary:
	var info: Dictionary = {}
	for prop: Dictionary in target.get_property_list():
		if prop["name"] == key:
			info = prop
			break
	if info.is_empty():
		return { "value": null, "error": "unknown property '%s' on %s" % [key, target.name] }
	var bad := { "value": null, "error": "value '%s' of '%s' does not convert to %s" % [text, key, type_string(info["type"])] }
	match int(info["type"]):
		TYPE_BOOL:
			var lower := text.to_lower()
			if lower in ["true", "1", "yes", "on"]:
				return { "value": true, "error": "" }
			if lower in ["false", "0", "no", "off"]:
				return { "value": false, "error": "" }
			return bad
		TYPE_INT:
			if text.is_valid_int():
				return { "value": text.to_int(), "error": "" }
			if int(info["hint"]) == PROPERTY_HINT_ENUM:
				var value: Variant = _enum_value(str(info["hint_string"]), text)
				if value != null:
					return { "value": value, "error": "" }
			return bad
		TYPE_FLOAT:
			if text.is_valid_float():
				return { "value": text.to_float(), "error": "" }
			return bad
		TYPE_STRING:
			return { "value": text, "error": "" }
		TYPE_STRING_NAME:
			return { "value": StringName(text), "error": "" }
	return { "value": null, "error": "property '%s' has an unsupported type (%s)" % [key, type_string(info["type"])] }


## Value of an enum entry given by name ("Name" or "Name:value" entries); null if not found
func _enum_value(hint_string: String, text: String) -> Variant:
	var next := 0
	for entry: String in hint_string.split(","):
		var entry_name := entry.get_slice(":", 0).strip_edges()
		var value := next
		if entry.contains(":"):
			value = entry.get_slice(":", 1).strip_edges().to_int()
		if entry_name.to_lower() == text.to_lower():
			return value
		next = value + 1
	return null


func _is_headless() -> bool:
	return DisplayServer.get_name() == "headless"


# ---------------------------------------------------------------------------------------------------
# Label

func _build_label() -> void:
	var font_size := clampi(int(ProjectSettings.get_setting(
			PlanScript.SETTING_LABEL_FONT_SIZE, PlanScript.DEFAULT_LABEL_FONT_SIZE)), 8, 96)
	var layer := CanvasLayer.new()
	layer.layer = 128
	add_child(layer)
	_label = Label.new()
	_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	_label.set_anchors_and_offsets_preset(Control.PRESET_TOP_RIGHT)
	_label.grow_horizontal = Control.GROW_DIRECTION_BEGIN
	_label.offset_right = -0.4 * font_size
	_label.offset_top = 0.3 * font_size
	_label.add_theme_font_size_override("font_size", font_size)
	_label.add_theme_color_override("font_color", Color.WHITE)
	_label.add_theme_color_override("font_outline_color", Color.BLACK)
	# The outline grows with the font (4 px at the default 28)
	_label.add_theme_constant_override("outline_size", maxi(2, roundi(font_size / 7.0)))
	layer.add_child(_label)


## Sets the label text only when the whole seconds left change (at most once per second)
func _update_label(seconds_left: float) -> void:
	var seconds := ceili(maxf(seconds_left, 0.0))
	if seconds == _label_seconds:
		return
	_label_seconds = seconds
	_label.text = "RunSheet %s  run %d/%d: %s  %d s" % [
			_plan.name, _run_index + 1, _plan.runs.size(), _plan.runs[_run_index]["label"], seconds]


# ---------------------------------------------------------------------------------------------------
# Summary

func _make_report_path() -> String:
	var dir := PlanScript.report_dir()
	DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(dir))
	var gdignore := dir.path_join(".gdignore")
	if not FileAccess.file_exists(gdignore):
		var f := FileAccess.open(gdignore, FileAccess.WRITE)
		if f != null:
			f.close()
	var safe_name := ""
	for c: String in _plan.name:
		safe_name += c if (c.is_valid_identifier() or c.is_valid_int() or c == "-") else "_"
	if safe_name.is_empty():
		safe_name = "plan"
	var stamp := _started_at.replace(" ", "_").replace(":", "-")
	var base := dir.path_join("Series_%s_%s" % [safe_name, stamp])
	var path := base + ".txt"
	var n := 2
	while FileAccess.file_exists(path) or FileAccess.file_exists(path.get_basename() + ".csv"):
		path = "%s_%d.txt" % [base, n]
		n += 1
	return path


## All columns of the table and the rows as text (missing values are "-")
func _table() -> Array[PackedStringArray]:
	var columns: Array[String] = []
	columns.append_array(COLUMNS)
	columns.append_array(_custom_columns)
	var table: Array[PackedStringArray] = [PackedStringArray(columns)]
	for row: Dictionary in _rows:
		var cells: PackedStringArray = []
		for column in columns:
			cells.append(str(row.get(column, "-")))
		table.append(cells)
	return table


## Writes the whole summary again, TXT and CSV (called after every run, so a stopped series keeps its
## finished rows)
func _write_report() -> void:
	var table := _table()
	var lines: PackedStringArray = []
	lines.append("RunSheet %s - series summary" % _version())
	lines.append("Date: " + _started_at)
	lines.append("Godot: %s, %s build" % [
			str(Engine.get_version_info()["string"]), "debug" if OS.is_debug_build() else "release"])
	lines.append("OS: %s %s" % [OS.get_name(), OS.get_version()])
	lines.append("CPU: %s (%d threads)" % [OS.get_processor_name(), OS.get_processor_count()])
	var gpu := RenderingServer.get_video_adapter_name()
	lines.append("GPU: " + (gpu if not gpu.is_empty() else "(none)"))
	var window := DisplayServer.window_get_size()
	lines.append("Window: %dx%d, rendering method: %s, headless: %s" % [
			window.x, window.y, RenderingServer.get_current_rendering_method(),
			"yes" if _is_headless() else "no"])
	lines.append("Timing: vsync off, fps unlimited (for the series only)")
	lines.append("Note: draw_calls include the RunSheet label; process_peak_ms / physics_peak_ms are the")
	lines.append("      highest values of Godot's process / physics time monitors (slowest frame of the last")
	lines.append("      second) in the measured time; its first %d s are not counted" % int(PEAK_SKIP_SECONDS))
	lines.append("Plan: %s (%s)" % [_plan.name if not _plan.name.is_empty() else "(no name)", _plan_path])
	lines.append("Runs: %d of %d done" % [_rows.size(), _plan.runs.size()])
	lines.append("")
	var widths: Array[int] = []
	for c in table[0].size():
		var w := 0
		for row: PackedStringArray in table:
			w = maxi(w, row[c].length())
		widths.append(w)
	for row: PackedStringArray in table:
		var cells: PackedStringArray = []
		for c in row.size():
			cells.append(row[c].rpad(widths[c]))
		lines.append("  ".join(cells).strip_edges(false, true))
	var f := FileAccess.open(_report_path, FileAccess.WRITE)
	if f == null:
		push_error("RunSheet: could not write " + _report_path)
		return
	f.store_string("\n".join(lines) + "\n")
	f.close()

	var csv_path := _report_path.get_basename() + ".csv"
	var csv := FileAccess.open(csv_path, FileAccess.WRITE)
	if csv == null:
		push_error("RunSheet: could not write " + csv_path)
		return
	for row: PackedStringArray in table:
		csv.store_csv_line(row)
	csv.close()


func _version() -> String:
	var config := ConfigFile.new()
	var cfg_path: String = (get_script() as Script).resource_path.get_base_dir().path_join("plugin.cfg")
	if config.load(cfg_path) == OK:
		return str(config.get_value("plugin", "version", FALLBACK_VERSION))
	return FALLBACK_VERSION
