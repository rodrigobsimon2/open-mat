class_name DojoSession
extends CanvasLayer
## A session played in the athlete's academy (operator 16/12/2026: "um da propria
## academia para treinarmos os especificos de jj tipo sparring e treino tecnico",
## "sparring é tipo um treino livre"): a GrapplingArena in the DojoRoom against a
## training partner. Reworked 17/12/2026 ("deixe eu chegar até o parceiro de treino",
## "não entre em tela preta dizendo rep 1/3 faça igual que é no aprenda a jogar",
## "melhore a hud de escolha"): he walks from the door to the partner on the mat; ✕ there
## starts the roll, or opens the strip where ◀ ▶ picks the drill with the pair already
## posed in it. The drill is a Learn to Play lesson's position and commands on a small
## card; a move of the drill's kind is a repetition and the position is set again with no
## cut. Nothing goes to the record: only the block's worth. The grades, the drill's
## length, its repetitions and the partner's level are my calibration.
## Example: DojoSession.start(session, 0, hub)

const DRILL_SEC: float = 120.0
const DRILL_REPS: int = 3
const RESTAGE_SEC: float = 1.4
## The partner of a drill gives way a little (operator: "certa dificuldade mas não tão
## difícil"): this many overall points under the athlete. Sparring is level.
const DRILL_PARTNER_EDGE: int = -8
## drill -> [the lesson of PracticeLessons whose position and commands it uses, the
## RouteTags that make a repetition]. The submission drill counts the chases he starts.
const DRILL_STAGE: Dictionary = {
	"pass": [PracticeCoach.GUARD_PASS, ["pass", "advance"]],
	"guard": [PracticeCoach.SWEEP, ["sweep", "back_take"]],
	"takedown": [PracticeCoach.SHOT, ["takedown"]],
	"clinch": [PracticeCoach.GRIP, ["grip"]],
	"submission": [PracticeCoach.SUBMIT, []],
	"escape": [PracticeCoach.RECOVER, ["escape", "guard_recovery", "sweep"]],
}
## Sparring: what the roll is worth by how it ended for him.
const ROLL_WON: float = 1.0
const ROLL_ON_POINTS: float = 0.5
const ROLL_SUBMITTED: float = 0.25
const PARTNER_PROMPT: String = "✕  TRAIN"
const PARTNER_REACH_M: float = 1.7
const EXIT_PROMPT: String = "✕  CONTINUE"
const CARD_PX: float = 452.0
## Above the music toast of the bottom right corner.
const STRIP: Rect2 = Rect2(360.0, 730.0, 1200.0, 190.0)
const POSED_FRAMES: int = 4

var arena: GrapplingArena
var session: CareerSession
var slot: int = 0
## "sparring" or "drill": the activity of the block.
var activity: String = "sparring"
## "walk" to the partner, "choose" the drill, "train", then "over".
var phase: String = "walk"
## The drill of DRILL_STAGE under the cursor, then the one being trained.
var drill: String = ""
var reps: int = 0
var left_sec: float = DRILL_SEC
var over: bool = false
var stroll: VenueStroll
var strip: PanelContainer = null
var strip_name: Label
var strip_detail: Label
var strip_pips: TrainingPips
var card: PanelContainer = null
var card_pips: TrainingPips
var clock: ProgressBar
var prompt: RichTextLabel
var _seen: int = 0
var _restage_in: float = -1.0
var _posed_for: int = 0
var _done: bool = false
var _on_mat: Transform3D


static func start(career: CareerSession, block: int, from: Node) -> DojoSession:
	var room: GrapplingArena = (load(CareerHub.ARENA_SCENE_PATH) as PackedScene).instantiate() as GrapplingArena
	var dojo: DojoSession = DojoSession.new()
	dojo.activity = str(career.state.slots[block]).get_slice(CareerTraining.CHOICE_MARK, 0)
	room.ruleset = BoutRules.ACADEMY_ROLL
	room.training = true
	room.play_pre_fight_intro = false
	room.event_title = str(CareerCatalog.gym(career.state.active_gym_id).get("name", "")).to_upper()
	room.red_name = LocalText.label("Training partner")
	room.blue_gym_id = career.state.active_gym_id
	room.red_gym_id = career.state.active_gym_id
	var partner: CareerTournament.Entrant = CareerTournament.Entrant.new()
	partner.overall = career.overall() + (0 if dojo.activity == "sparring" else DRILL_PARTNER_EDGE)
	partner.archetype = career.profile.archetype_id
	room.attributes_b = partner.attributes()
	room.opponent_archetype = partner.archetype
	room.caf_profile = career.profile  # no career_profile_path: a roll is not on the record
	dojo.name = "DojoSession"
	dojo.layer = 20
	dojo.arena = room
	dojo.session = career
	dojo.slot = block
	dojo.process_mode = Node.PROCESS_MODE_ALWAYS  # the strip works with the pair standing still
	var tree: SceneTree = from.get_tree()
	tree.root.add_child(room)
	tree.current_scene = room
	room.add_child(dojo)
	from.queue_free()
	return dojo


func _ready() -> void:
	prompt = PadGlyphs.rich(LocalText.prompt(EXIT_PROMPT), 26, Color.WHITE, BroadcastStyle.font(true), HORIZONTAL_ALIGNMENT_CENTER)
	prompt.position = Vector2(0.0, 960.0)
	prompt.size = Vector2(1920.0, 44.0)
	prompt.visible = false
	add_child(prompt)
	var planned: PackedStringArray = CareerTraining.chosen(session.state.slots[slot])
	drill = planned[0] if not planned.is_empty() and DRILL_STAGE.has(planned[0]) else str(DRILL_STAGE.keys()[0])
	_walk_in.call_deferred()


func _walk_in() -> void:
	## From the door to the partner, who waits on the mat.
	var room: DojoRoom = arena.get_node("DojoRoom") as DojoRoom
	var shift: Vector2 = Vector2(room.position.x, room.position.z)
	_on_mat = arena.fighter_a.transform
	var partner: FighterRig = arena.fighter_b
	MixamoMotion.install(partner)
	partner.play_clip(VenueStroll.IDLE_CLIP, true, 0.0)
	partner.advance_pose(0.0)
	# Where his body is: a clip carries it away from the rig's own origin.
	var body: Vector3 = partner.get_bone_world_position("Bip Pelvis")
	var at: Vector2 = Vector2(body.x, body.z)
	var way: VenueWalkway = room.arena_way()
	way.blocked.append(Rect2(at - Vector2(0.45, 0.45), Vector2(0.9, 0.9)))  # nobody walks through him
	_show_fight_hud(false)
	stroll = VenueStroll.create(arena, arena.fighter_a, way, DojoRoom.START + shift, Vector2(-1, -0.6), at, PARTNER_PROMPT)
	stroll.reach = PARTNER_REACH_M
	stroll.arrived.connect(meet)
	stroll.skipped.connect(finish)


func _show_fight_hud(shown: bool) -> void:
	## The scoreboard belongs to the roll: nothing of it shows on the way in or behind
	## the strip (operator 17/12/2026: "muita poluição visual").
	(arena.get_node("CanvasLayer") as CanvasLayer).visible = shown


func meet() -> void:
	## ✕ beside the partner: the roll, or the choice of the drill.
	var walker: FighterRig = arena.fighter_a
	walker.mode = FighterRig.Mode.GRAPPLE
	walker.transform = _on_mat
	walker.anim_player.speed_scale = 1.0
	stroll.queue_free()
	stroll = null
	arena.fight_camera.make_current()
	if activity == "sparring":
		phase = "train"
		_show_fight_hud(true)
		PracticeDrills.stage(arena, "NEUTRAL", false, StandingEntry.DEFENDER_IDLE_GAP_M, LocalText.label("Sparring"))
		arena.bout.reset()
	else:
		_ask()


## The drill's strip ---------------------------------------------------------


func _ask() -> void:
	phase = "choose"
	strip = PanelContainer.new()
	strip.add_theme_stylebox_override("panel", HudRows.box(Color(UiTokens.PAPER, 0.94), 8, 28.0, 18.0))
	strip.position = STRIP.position
	strip.custom_minimum_size = STRIP.size
	add_child(strip)
	var rows: VBoxContainer = VBoxContainer.new()
	rows.add_theme_constant_override("separation", 6)
	strip.add_child(rows)
	var top: HBoxContainer = HBoxContainer.new()
	rows.add_child(top)
	top.add_child(_strip_label("◀", UiTokens.TITLE, UiTokens.ACCENT))
	strip_name = _strip_label("", UiTokens.DISPLAY, UiTokens.INK)
	strip_name.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	top.add_child(strip_name)
	top.add_child(_strip_label("▶", UiTokens.TITLE, UiTokens.ACCENT))
	strip_detail = _strip_label("", UiTokens.BODY, UiTokens.INK_2)
	rows.add_child(strip_detail)
	var bottom: HBoxContainer = HBoxContainer.new()
	rows.add_child(bottom)
	strip_pips = TrainingPips.new()
	strip_pips.total = DRILL_STAGE.size()
	strip_pips.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	bottom.add_child(strip_pips)
	bottom.add_child(UiKit.prompt_bar([["✕", "BEGIN"], ["○", "LEAVE"]], UiTokens.BODY, HORIZONTAL_ALIGNMENT_RIGHT))
	_show_choice()


static func _strip_label(content: String, size: int, color: Color) -> Label:
	var label: Label = UiTokens.head(content, size, color)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	return label


func step_choice(by: int) -> void:
	## ◀ ▶: the next drill, the pair posed in it behind the strip.
	var ids: Array = DRILL_STAGE.keys()
	drill = ids[posmod(ids.find(drill) + by, ids.size())]
	_show_choice()


func _show_choice() -> void:
	var row: Array = CareerTraining.DRILLS[drill]
	var names: PackedStringArray = []
	for key: String in row[1]:
		names.append(CareerTraining.rating_name(key))
	strip_name.text = LocalText.label(str(row[0]))
	strip_detail.text = "%s   ·   %s" % [PracticeCoach.title_of(lesson()).to_upper(), ", ".join(names)]
	strip_pips.show_done(DRILL_STAGE.keys().find(drill) + 1)
	_stage(false)
	_posed_for = 0
	arena.process_mode = Node.PROCESS_MODE_INHERIT  # posed for a few frames, then still


func lesson() -> int:
	return int(DRILL_STAGE[drill][0])


func choose() -> void:
	## ✕ on the strip: the one cut of the session, and the clock starts.
	strip.queue_free()
	strip = null
	phase = "train"
	arena.process_mode = Node.PROCESS_MODE_INHERIT
	_show_fight_hud(true)
	_stage(true)
	_build_card()


func _stage(cut: bool) -> void:
	var entry: Dictionary = PracticeLessons.TABLE[lesson()]
	PracticeDrills.stage(
		arena, PracticeLessons.start_state(entry), bool(entry.get("bottom", false)),
		float(entry.get("distance", StandingEntry.DEFENDER_IDLE_GAP_M)), LocalText.label(str(CareerTraining.DRILLS[drill][0])), cut
	)
	_seen = 0
	_restage_in = -1.0


## The drill's card ----------------------------------------------------------


func _build_card() -> void:
	## As Learn to Play's: what the pad does, the repetitions as marks, the time as a bar.
	card = PanelContainer.new()
	card.add_theme_stylebox_override("panel", PracticeCoach._card_style())
	card.set_anchors_preset(Control.PRESET_TOP_RIGHT)
	card.grow_horizontal = Control.GROW_DIRECTION_BEGIN
	card.custom_minimum_size.x = CARD_PX
	card.offset_right = -PracticeCoach.MARGIN_PX
	card.offset_left = -PracticeCoach.MARGIN_PX - CARD_PX
	card.offset_top = PracticeCoach.MARGIN_PX
	add_child(card)
	var rows: VBoxContainer = VBoxContainer.new()
	rows.add_theme_constant_override("separation", 8)
	card.add_child(rows)
	rows.add_child(HudRows.text(LocalText.label(str(CareerTraining.DRILLS[drill][0])), 26, Color.WHITE, true))
	for row: Dictionary in PracticeLessons.rows(PracticeLessons.TABLE[lesson()]):
		rows.add_child(HudRows.command(str(row["keys"]), str(row["do"]), CARD_PX - 32.0))
	card_pips = TrainingPips.new()
	card_pips.total = DRILL_REPS
	rows.add_child(card_pips)
	clock = ProgressBar.new()
	clock.show_percentage = false
	clock.max_value = DRILL_SEC
	clock.custom_minimum_size.y = 4.0
	clock.add_theme_stylebox_override("background", HudRows.box(UiTokens.ACCENT_MUTED, 0, 0.0, 0.0))
	clock.add_theme_stylebox_override("fill", HudRows.box(UiTokens.ACCENT, 0, 0.0, 0.0))
	rows.add_child(clock)


func moves_done() -> int:
	## How many moves of the drill's kind Blue got done since the position was set.
	var stats: BoutStats = arena.bout_stats
	if drill == "submission":
		return stats.chases[0].size() + (1 if stats._chase_attacker == 0 else 0)
	var count: int = 0
	for tag: String in DRILL_STAGE[drill][1]:
		count += int(stats.done[0].get(tag, 0))
	return count


func _physics_process(delta: float) -> void:
	if over or phase == "walk":
		return
	if phase == "choose":
		_posed_for += 1
		if _posed_for == POSED_FRAMES:
			arena.process_mode = Node.PROCESS_MODE_DISABLED
		return
	if activity == "sparring":
		over = arena.bout != null and arena.bout.phase == BoutDirector.Phase.OVER
	else:
		_run_drill(delta)
	prompt.visible = over
	if over:
		phase = "over"


func _run_drill(delta: float) -> void:
	left_sec -= delta
	if moves_done() > _seen:
		_seen = moves_done()
		reps += 1
		_restage_in = RESTAGE_SEC
	elif _restage_in < 0.0 and arena.bout.phase == BoutDirector.Phase.OVER:
		_restage_in = RESTAGE_SEC  # tapped or the clock: the position is set again
	over = reps >= DRILL_REPS or left_sec <= 0.0
	if card != null:
		card_pips.show_done(reps)
		clock.value = maxf(left_sec, 0.0)
	if over or _restage_in < 0.0:
		return
	_restage_in -= delta
	if _restage_in <= 0.0:
		_stage(false)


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
	if phase == "choose":
		if event.is_action_pressed(&"ui_left"):
			step_choice(-1)
		elif event.is_action_pressed(&"ui_right"):
			step_choice(1)
		elif event.is_action_pressed(&"ui_accept"):
			choose()
		elif event.is_action_pressed(&"ui_cancel"):
			finish()
		else:
			return
		get_viewport().set_input_as_handled()
	elif over and event.is_action_pressed(&"ui_accept"):
		get_viewport().set_input_as_handled()
		finish()


func finish() -> Node:
	## The session ends: the block keeps its worth and the camp goes on (CampPlay).
	if _done:
		return null
	_done = true
	if phase in ["train", "over"] and activity != "sparring":
		session.state.slots[slot] = CareerTraining.block_id("drill", [drill])
	CareerTraining.grade_block(session.state, slot, grade())
	session.save()
	return CampPlay.next(session, arena)
