@tool
extends EditorPlugin
## RunSheet editor plugin: adds the project settings and the toolbar button "Run test <name> (~m:ss)".
## A press plays the addon's boot scene, which runs the plan. The normal Play (F5) is not changed.
## While the plan file does not exist the button reads "Create sample plan" and writes one instead.

const PlanScript := preload("plan.gd")
const TOOLTIP := "RunSheet: runs every line of the plan file as a timed run, then writes a summary"

var _button: Button
var _timer: Timer
var _plan_path := ""
var _plan_mtime := -1


func _enter_tree() -> void:
	_add_setting(PlanScript.SETTING_PLAN_FILE, PlanScript.DEFAULT_PLAN_FILE, PROPERTY_HINT_FILE, "*.txt")
	_add_setting(PlanScript.SETTING_REPORT_DIR, PlanScript.DEFAULT_REPORT_DIR, PROPERTY_HINT_DIR, "")
	_add_setting(PlanScript.SETTING_LABEL_FONT_SIZE, PlanScript.DEFAULT_LABEL_FONT_SIZE, PROPERTY_HINT_RANGE, "8,96")

	_button = Button.new()
	_button.tooltip_text = TOOLTIP
	_button.pressed.connect(_on_pressed)
	add_control_to_container(CONTAINER_TOOLBAR, _button)

	# The button text follows the plan file: it is checked once per second
	_timer = Timer.new()
	_timer.wait_time = 1.0
	_timer.timeout.connect(_check_plan)
	add_child(_timer)
	_timer.start()
	_check_plan(true)


func _exit_tree() -> void:
	remove_control_from_container(CONTAINER_TOOLBAR, _button)
	_button.queue_free()
	_timer.queue_free()


## Registers a project setting with its default value (a value equal to the default is not saved)
func _add_setting(setting: String, default_value: Variant, hint: PropertyHint, hint_string: String) -> void:
	if not ProjectSettings.has_setting(setting):
		ProjectSettings.set_setting(setting, default_value)
	ProjectSettings.set_initial_value(setting, default_value)
	ProjectSettings.add_property_info({
		"name": setting,
		"type": typeof(default_value),
		"hint": hint,
		"hint_string": hint_string,
	})
	ProjectSettings.set_as_basic(setting, true)


func _check_plan(force: bool = false) -> void:
	var path := PlanScript.plan_path()
	var mtime := 0
	if FileAccess.file_exists(path):
		mtime = FileAccess.get_modified_time(path)
	if not force and path == _plan_path and mtime == _plan_mtime:
		return
	_plan_path = path
	_plan_mtime = mtime
	if mtime == 0:
		_button.text = "Create sample plan"
		_button.disabled = false
		_button.tooltip_text = ("RunSheet: no plan file yet. A press writes a sample plan (it runs the addon's demo) to:\n%s\n"
				+ "It does not start a series. Another path: project setting %s.") % [path, PlanScript.SETTING_PLAN_FILE]
		return
	_button.disabled = false
	_button.tooltip_text = TOOLTIP
	var plan := PlanScript.new()
	plan.parse(FileAccess.get_file_as_string(path))
	var title := "Run tests" if plan.name.is_empty() else "Run test " + plan.name
	_button.text = title + " (~" + PlanScript.format_minutes(plan.estimate_seconds()) + ")"


func _on_pressed() -> void:
	_check_plan(true)
	if _plan_mtime == 0:
		_create_sample_plan()
		return
	EditorInterface.play_custom_scene(_addon_dir().path_join("boot.tscn"))


func _addon_dir() -> String:
	return (get_script() as Script).resource_path.get_base_dir()


## Writes the sample plan to the configured plan path (never over an existing file); no series starts
func _create_sample_plan() -> void:
	var path := PlanScript.plan_path()
	var error := PlanScript.write_sample_plan(path, _addon_dir().path_join("demo/demo.tscn"))
	if error != OK:
		push_error("RunSheet: could not create the sample plan %s: %s" % [path, error_string(error)])
		_check_plan(true)
		return
	print("RunSheet: sample plan created: ", path)
	# Show the new file in the FileSystem dock once the scan has found it
	var file_system := EditorInterface.get_resource_filesystem()
	file_system.filesystem_changed.connect(_show_in_file_system.bind(path), CONNECT_ONE_SHOT)
	file_system.scan()
	_check_plan(true)


func _show_in_file_system(path: String) -> void:
	EditorInterface.get_file_system_dock().navigate_to_path(path)
