class_name DojoSession
extends CanvasLayer
## A session played in the athlete's academy (operator 16/12/2026: "um da propria
## academia para treinarmos os especificos de jj tipo sparring e treino tecnico",
## "sparring é tipo um treino livre", "isso não deve ser uma trava e sim um treat"): a
## GrapplingArena in the DojoRoom against a training partner. Sparring is one roll by the
## clock; the technical drill starts over from the drill's position, and each move of the
## drill's kind is a repetition. Nothing goes to the record: only the block's worth.
## The grades, the drill's length and its repetitions are my calibration.
## Example: DojoSession.start(hub, 0)

const DRILL_SEC: float = 90.0
const DRILL_REPS: int = 3
const RESTAGE_SEC: float = 1.4
## drill -> [position, Blue underneath, RouteTags that make a repetition]. The
## submission drill counts the chases he starts instead.
const DRILL_STAGE: Dictionary = {
	"pass": ["GROUND_OPENGUARD", false, ["pass"]],
	"guard": ["GROUND_OPENGUARD", true, ["sweep", "back_take"]],
	"takedown": ["NEUTRAL", false, ["takedown"]],
	"clinch": ["NEUTRAL", false, ["grip"]],
	"submission": ["GROUND_SIDECTRL", false, []],
	"escape": ["GROUND_SIDECTRL", true, ["escape", "guard_recovery", "sweep"]],
}
## Sparring: what the roll is worth by how it ended for him.
const ROLL_WON: float = 1.0
const ROLL_ON_POINTS: float = 0.5
const ROLL_SUBMITTED: float = 0.25
const EXIT_PROMPT: String = "✕  BACK TO THE CAMP"
const PROMPT_AT: Vector2 = Vector2(80.0, 960.0)
const TITLE_AT: Vector2 = Vector2(80.0, 200.0)

var arena: GrapplingArena
var session: CareerSession
var slot: int = 0
## "sparring" or "drill": the activity of the block.
var activity: String = "sparring"
## The drill of DRILL_STAGE, chosen here ("" before the choice, and in sparring).
var drill: String = ""
## The list of drills, while he chooses (operator 17/12/2026: "deixe eu escolher no gym
## ... qual especifico fazer"). The roll stands still behind it.
var menu: VBoxContainer = null
var options: Dictionary[String, Button] = {}
var _frames: int = 0
var reps: int = 0
var left_sec: float = DRILL_SEC
var over: bool = false
var title: Label
var counter: Label
var prompt: RichTextLabel
var _seen: int = 0
var _restage_in: float = -1.0
var _done: bool = false


static func start(hub: CareerHub, block: int) -> DojoSession:
	var career: CareerSession = hub.session
	var room: GrapplingArena = (load(CareerHub.ARENA_SCENE_PATH) as PackedScene).instantiate() as GrapplingArena
	room.ruleset = BoutRules.ACADEMY_ROLL
	room.training = true
	room.play_pre_fight_intro = false
	room.event_title = str(CareerCatalog.gym(career.state.active_gym_id).get("name", "")).to_upper()
	room.red_name = LocalText.label("Training partner")
	room.blue_gym_id = career.state.active_gym_id
	room.red_gym_id = career.state.active_gym_id
	var partner: CareerTournament.Entrant = CareerTournament.Entrant.new()
	partner.overall = career.overall()
	partner.archetype = career.profile.archetype_id
	room.attributes_b = partner.attributes()
	room.opponent_archetype = partner.archetype
	room.caf_profile = career.profile  # no career_profile_path: a roll is not on the record
	var dojo: DojoSession = DojoSession.new()
	dojo.name = "DojoSession"
	dojo.layer = 20
	dojo.arena = room
	dojo.session = career
	dojo.slot = block
	dojo.activity = str(career.state.slots[block]).get_slice(CareerTraining.CHOICE_MARK, 0)
	dojo.process_mode = Node.PROCESS_MODE_ALWAYS  # the list works with the roll standing still
	var tree: SceneTree = hub.get_tree()
	tree.root.add_child(room)
	tree.current_scene = room
	room.add_child(dojo)
	hub.queue_free()
	return dojo


func _ready() -> void:
	title = UiTokens.head("", UiTokens.TITLE, UiTokens.INK)
	title.position = TITLE_AT
	add_child(title)
	counter = UiTokens.text("", UiTokens.LEAD, UiTokens.INK)
	counter.position = TITLE_AT + Vector2(0.0, 44.0)
	add_child(counter)
	prompt = PadGlyphs.rich(LocalText.label(EXIT_PROMPT), 22, UiTokens.INK)
	prompt.position = PROMPT_AT
	prompt.size = Vector2(600.0, 40.0)
	prompt.visible = false
	add_child(prompt)
	if activity == "sparring":
		title.text = LocalText.label("Sparring")
	else:
		_ask()


func _ask() -> void:
	## The six drills, the one the plan named under the cursor.
	title.text = LocalText.label("CHOOSE THE DRILL")
	menu = VBoxContainer.new()
	menu.position = TITLE_AT + Vector2(0.0, 60.0)
	menu.add_theme_constant_override("separation", 8)
	add_child(menu)
	for id: String in CareerTraining.DRILLS:
		var names: PackedStringArray = []
		for key: String in CareerTraining.DRILLS[id][1]:
			names.append(CareerTraining.rating_name(key))
		var button: Button = CareerFifa.option(LocalText.label(str(CareerTraining.DRILLS[id][0])) + "\n" + ", ".join(names), CareerFifa.CYAN, 620.0)
		button.custom_minimum_size.y = 84.0
		button.pressed.connect(choose.bind(id))
		menu.add_child(button)
		options[id] = button
	var planned: PackedStringArray = CareerTraining.chosen(session.state.slots[slot])
	(options.get(planned[0] if not planned.is_empty() else "", options.values()[0]) as Button).grab_focus.call_deferred()


func choose(id: String) -> void:
	## ✕ on a drill: its position is set and the clock starts.
	drill = id
	menu.queue_free()
	menu = null
	arena.process_mode = Node.PROCESS_MODE_INHERIT
	title.text = "%s · %s" % [LocalText.label("Technical Drill"), LocalText.label(str(CareerTraining.DRILLS[drill][0]))]
	_stage()


func _stage() -> void:
	var row: Array = DRILL_STAGE[drill]
	PracticeDrills.stage(arena, row[0], row[1], 1.0, LocalText.message("REP %d / %d") % [mini(reps + 1, DRILL_REPS), DRILL_REPS])
	_seen = 0
	_restage_in = -1.0


func moves_done() -> int:
	## How many moves of the drill's kind Blue got done since the position was set.
	var stats: BoutStats = arena.bout_stats
	if drill == "submission":
		return stats.chases[0].size() + (1 if stats._chase_attacker == 0 else 0)
	var count: int = 0
	for tag: String in DRILL_STAGE[drill][2]:
		count += int(stats.done[0].get(tag, 0))
	return count


func _physics_process(delta: float) -> void:
	if over:
		return
	if menu != null:
		_frames += 1
		if _frames == 4:  # posed once, the two wait for the choice
			arena.process_mode = Node.PROCESS_MODE_DISABLED
		return
	if activity == "sparring":
		over = arena.bout != null and arena.bout.phase == BoutDirector.Phase.OVER
	else:
		_run_drill(delta)
	prompt.visible = over
	_refresh()


func _run_drill(delta: float) -> void:
	left_sec -= delta
	if moves_done() > _seen:
		_seen = moves_done()
		reps += 1
		_restage_in = RESTAGE_SEC
	elif _restage_in < 0.0 and arena.bout.phase == BoutDirector.Phase.OVER:
		_restage_in = RESTAGE_SEC  # tapped or the clock: the position is set again
	over = reps >= DRILL_REPS or left_sec <= 0.0
	if over or _restage_in < 0.0:
		return
	_restage_in -= delta
	if _restage_in <= 0.0:
		_stage()


func _refresh() -> void:
	if activity == "sparring":
		counter.text = ""
		return
	counter.text = "%s   %s" % [
		LocalText.message("REP %d / %d") % [mini(reps + (0 if over else 1), DRILL_REPS), DRILL_REPS],
		LocalText.message("%d S") % ceili(maxf(left_sec, 0.0)),
	]


func grade() -> float:
	## 0..1: the drill by its repetitions, the roll by how it ended.
	if activity != "sparring":
		return clampf(float(reps) / DRILL_REPS, 0.0, 1.0)
	if not over:
		return 0.0
	var verdict: Dictionary = arena.bout.result
	if int(verdict.get("winner", -1)) == 0:
		return ROLL_WON
	return ROLL_SUBMITTED if str(verdict.get("kind", "")) == "submission" else ROLL_ON_POINTS


func _unhandled_input(event: InputEvent) -> void:
	if over and event.is_action_pressed(&"ui_accept"):
		get_viewport().set_input_as_handled()
		finish()


func finish() -> CareerHub:
	## The session ends: the block keeps its worth and he is back in the camp.
	if _done:
		return null
	_done = true
	if not drill.is_empty():
		session.state.slots[slot] = CareerTraining.block_id("drill", [drill])
	CareerTraining.grade_block(session.state, slot, grade())
	session.save()
	var hub: CareerHub = CareerHub.create(session)
	var tree: SceneTree = arena.get_tree()
	tree.root.add_child(hub)
	tree.current_scene = hub
	hub.switch_tab(1)
	arena.queue_free()
	return hub
