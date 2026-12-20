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
## Reworked again 17/12/2026 ("tá indo pro sparring direto eu nem estou conseguindo
## escolher o treino específico", "o botão X aparece em cima [da hud] totalmente
## aleatorio"): the strip always offers the free roll and the six drills, whatever the
## block planned; the end is a card of its own with the scoreboard gone; after it he is
## loose in the room again and leaves by the door. ○ while walking does nothing.
## Reworked 18/12/2026 ("tá congelando nas escolhas", "abrir uma hud lateral para eu
## escolher os exercícios separados por categoria", "quando eu não escolho nada eu fico
## dentro do outro personagem preso", "heavy sparring/open mat é só roll mesmo não tenho
## que escolher nada lá, são 2 rolls de 5 min"): the sparring block starts at ✕, two
## rolls; the drill block opens DojoChoicePanel at the side with nobody posed or frozen
## behind it, and ○ leaves him where he stood. The session pauses with the game and
## sits under the pause menu.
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
## A sparring block is this many rolls of the academy's 5 minutes (operator 18/12/2026).
const ROLLS: int = 2
const PARTNER_PROMPT: String = "✕  TRAIN"
const ROLL_PROMPT: String = "✕  ROLL · 2 × 5 MIN"
const PARTNER_REACH_M: float = 1.7
## Where he stands again after training: out of the partner's blocked square.
const APART_M: float = 1.2
const DOOR_PROMPT: String = "✕  LEAVE THE ACADEMY"
const SPARRING: String = "sparring"
const RESULT: Rect2 = Rect2(600.0, 380.0, 720.0, 0.0)
const CARD_PX: float = 452.0

var arena: GrapplingArena
var session: CareerSession
var slot: int = 0
## "sparring" or "drill": what the block planned.
var activity: String = SPARRING
## "walk" (to the partner, or to the door), "choose" on the panel, "train", then "over"
## while a result card shows.
var phase: String = "walk"
## What there is to do in the room (ArenaQuests), a child of the walk under way.
var board: ArenaQuests
## The drill being trained.
var drill: String = ""
## True once a session was trained: only the door is left.
var trained: bool = false
var reps: int = 0
var left_sec: float = DRILL_SEC
## What each roll already ended was worth.
var roll_grades: PackedFloat32Array = []
var over: bool = false
var stroll: VenueStroll
var panel: DojoChoicePanel = null
var card: PanelContainer = null
var card_pips: TrainingPips
var clock: ProgressBar
var result: PanelContainer = null
var _way: VenueWalkway
var _partner_at: Vector2
var _door: Vector2
var _room_inside: Rect2
var _closed: bool = false
var _seen: int = 0
var _restage_in: float = -1.0
var _done: bool = false
var _on_mat: Transform3D
var _met_at: Vector2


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
	partner.overall = career.overall()
	partner.archetype = career.profile.archetype_id
	room.attributes_b = partner.attributes()
	room.opponent_archetype = partner.archetype
	room.caf_profile = career.profile  # no career_profile_path: a roll is not on the record
	dojo.name = "DojoSession"
	dojo.layer = 5  # under the pause menu (10)
	dojo.arena = room
	dojo.session = career
	dojo.slot = block
	var tree: SceneTree = from.get_tree()
	tree.root.add_child(room)
	tree.current_scene = room
	room.add_child(dojo)
	from.queue_free()
	return dojo


func _ready() -> void:
	var planned: PackedStringArray = CareerTraining.chosen(session.state.slots[slot])
	drill = planned[0] if not planned.is_empty() and DRILL_STAGE.has(planned[0]) else DojoChoicePanel.drills()[0]
	SoundtrackPlayer.ensure(get_tree()).set_muffled(true)
	_walk_in.call_deferred()


func _notification(what: int) -> void:
	# Nothing of the session shows over the pause menu (operator 18/12/2026).
	if what == NOTIFICATION_PAUSED or what == NOTIFICATION_UNPAUSED:
		visible = what == NOTIFICATION_UNPAUSED


func _walk_in() -> void:
	## From the door to the partner, who waits on the mat.
	var room: DojoRoom = arena.get_node("DojoRoom") as DojoRoom
	var shift: Vector2 = Vector2(room.position.x, room.position.z)
	_on_mat = arena.fighter_a.transform
	_door = DojoRoom.DOOR + shift
	_room_inside = Rect2(room.inside.position + shift, room.inside.size)
	_way = room.arena_way()
	_way.blocked.append(Rect2())
	_partner_waits()
	(arena.get_node("PauseMenu") as PauseMenu).set_leave(DOOR_PROMPT.trim_prefix("✕  "), leave)
	_show_fight_hud(false)
	_loose(DojoRoom.START + shift, Vector2(-1, -0.6))
	stroll.face_camera(_room_inside)


func _partner_waits() -> void:
	## The partner on his feet at ease, and the floor under him closed to the walk.
	var partner: FighterRig = arena.fighter_b
	MixamoMotion.install(partner)
	partner.play_clip(VenueStroll.IDLE_CLIP, true, 0.0)
	partner.advance_pose(0.0)
	# Where his body is: a clip carries it away from the rig's own origin.
	var body: Vector3 = partner.get_bone_world_position("Bip Pelvis")
	_partner_at = Vector2(body.x, body.z)
	_way.blocked[-1] = Rect2(_partner_at - Vector2(0.45, 0.45), Vector2(0.9, 0.9))  # nobody walks through him


func _loose(at: Vector2, facing: Vector2) -> void:
	## He walks the room: to the partner while there is training to do, else to the door.
	phase = "walk"
	stroll = VenueStroll.create(arena, arena.fighter_a, _way, at, facing, _partner_at, PARTNER_PROMPT)
	stroll.reach = PARTNER_REACH_M
	stroll.camera_room = _room_inside
	stroll.arrived.connect(_confirmed)
	# The board of the room (operator 18/12/2026: "coloque a hud de mini quests nos gyms
	# também"); it goes with the walk, so nothing of it reads L3 during the roll.
	board = ArenaQuests.install(stroll, stroll)
	board.add(LocalText.label("TRAIN WITH THE PARTNER"), func() -> Vector2: return _partner_at, func() -> bool: return not trained)
	board.add(LocalText.label("LEAVE THE ACADEMY"), func() -> Vector2: return _door)


func near_partner() -> bool:
	return not trained and stroll.ground_point().distance_to(_partner_at) <= PARTNER_REACH_M


func _point_the_way() -> void:
	## The prompt of where he stands; it also arms the walk again after a ○, which does
	## nothing here (operator 17/12/2026).
	if near_partner():
		stroll.retarget(_partner_at, ROLL_PROMPT if activity == SPARRING else PARTNER_PROMPT, PARTNER_REACH_M)
	else:
		stroll.retarget(_door, DOOR_PROMPT)


func _confirmed() -> void:
	if near_partner():
		meet()
	else:
		leave()


func _show_fight_hud(shown: bool) -> void:
	## The scoreboard belongs to the roll: nothing of it shows on the way in, behind the
	## strip or under the result (operator 17/12/2026: "muita poluição visual").
	(arena.get_node("CanvasLayer") as CanvasLayer).visible = shown


func meet() -> void:
	## ✕ beside the partner: the sparring block rolls at once, the drill block asks which.
	_met_at = stroll.ground_point()
	if activity == SPARRING:
		begin()
	else:
		_ask()


func _on_the_mat() -> void:
	var walker: FighterRig = arena.fighter_a
	walker.mode = FighterRig.Mode.GRAPPLE
	walker.transform = _on_mat
	walker.anim_player.speed_scale = 1.0
	stroll.queue_free()
	stroll = null
	arena.fight_camera.make_current()


## The drill's panel ---------------------------------------------------------


func _ask() -> void:
	## He waits where he stands, the partner at ease: nothing is posed behind the panel.
	phase = "choose"
	board.visible = false
	stroll.linger()
	stroll.rig.play_clip(VenueStroll.IDLE_CLIP, true, 0.25)
	panel = DojoChoicePanel.create(drill)
	add_child(panel)


func lesson() -> int:
	return int(DRILL_STAGE[drill][0])


func back_to_the_room() -> void:
	## ○ on the panel: nothing chosen, and he walks on from where he stood.
	panel.queue_free()
	panel = null
	phase = "walk"
	board.visible = true
	stroll.hold = false


func begin() -> void:
	## ✕: the one cut of the session, the pair on the mat and the clock running.
	if panel != null:
		drill = panel.chosen
		panel.queue_free()
		panel = null
	if stroll != null:
		_on_the_mat()
	phase = "train"
	# A drill is not a bout (operator 20/12/2026: "o tempo é corrido e tem contagem de
	# pontos no drill tecnico", "quando chega em 0:00 fica travando e resetando para o
	# meio"): no bout clock, no score and no scoreboard, only the card's own time, and a
	# partner who only defends. The bout clock ran out before the card's and set the
	# position again for ever.
	arena.practice = activity != SPARRING
	arena.opponent.defend_only = activity != SPARRING
	_show_fight_hud(true)
	_partner_level(0 if activity == SPARRING else DRILL_PARTNER_EDGE)
	_stage(true)
	if activity == SPARRING:
		arena.bout.reset()
	else:
		_build_card()


func _partner_level(edge: int) -> void:
	var partner: CareerTournament.Entrant = CareerTournament.Entrant.new()
	partner.overall = session.overall() + edge
	partner.archetype = session.profile.archetype_id
	arena.attributes_b = partner.attributes()


func _stand_apart() -> void:
	## The pair on their feet with no bout between them, and he walks from where he met
	## the partner, never from inside him (operator 18/12/2026: "fico dentro do outro
	## personagem preso").
	PracticeDrills.stage(arena, "NEUTRAL", false, StandingEntry.DEFENDER_IDLE_GAP_M, "", false)
	PracticeDrills.cut_pose(arena)
	_partner_waits()
	var away: Vector2 = _met_at - _partner_at
	away = away.normalized() if away.length() > 0.01 else Vector2.RIGHT
	_loose(_partner_at + away * APART_M, -away)


func _stage(cut: bool) -> void:
	if activity == SPARRING:
		PracticeDrills.stage(arena, "NEUTRAL", false, StandingEntry.DEFENDER_IDLE_GAP_M, LocalText.label("Sparring"), cut)
		return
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
	if phase == "walk":
		_point_the_way()
		return
	if phase != "train":
		return
	if activity != SPARRING:
		_run_drill(delta)
	elif arena.bout != null and arena.bout.phase == BoutDirector.Phase.OVER:
		roll_grades.append(_roll_grade())
		over = roll_grades.size() >= ROLLS
		_show_result()
		return
	if over:
		_show_result()


func _run_drill(delta: float) -> void:
	left_sec -= delta
	if moves_done() > _seen:
		_seen = moves_done()
		reps += 1
		_restage_in = RESTAGE_SEC
	elif _restage_in < 0.0 and (arena.bout_finished or arena.bout.phase == BoutDirector.Phase.OVER):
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
	## 0..1: the drill by its repetitions, sparring by the mean of its rolls (a roll not
	## rolled is worth nothing).
	if activity != SPARRING:
		return clampf(float(reps) / DRILL_REPS, 0.0, 1.0)
	var sum: float = 0.0
	for roll: float in roll_grades:
		sum += roll
	return sum / ROLLS


func _roll_grade() -> float:
	## The roll just ended, by how it ended for him.
	var verdict: Dictionary = arena.bout.result
	if int(verdict.get("winner", -1)) == 0:
		return ROLL_WON
	return ROLL_SUBMITTED if str(verdict.get("kind", "")) == "submission" else ROLL_ON_POINTS


## The end ------------------------------------------------------------------


func result_text() -> String:
	## What he got done, in one line.
	if activity != SPARRING:
		return LocalText.message("%d OF %d REPETITIONS") % [reps, DRILL_REPS]
	var verdict: Dictionary = arena.bout.result
	var by_tap: bool = str(verdict.get("kind", "")) == "submission"
	if int(verdict.get("winner", -1)) == 0:
		return LocalText.label("YOU SUBMITTED YOUR PARTNER" if by_tap else "YOU WON ON POINTS")
	return LocalText.label("YOU TAPPED" if by_tap else "YOUR PARTNER WON ON POINTS")


func _show_result() -> void:
	## The session's own card, with nothing of the fight under it (operator 17/12/2026:
	## the ✕ CONTINUE sat over the scoreboard, "totalmente aleatorio").
	phase = "over"
	_show_fight_hud(false)
	if card != null:
		card.queue_free()
		card = null
	result = PanelContainer.new()
	result.add_theme_stylebox_override("panel", HudRows.box(Color(UiTokens.PAPER, 0.96), 8, 36.0, 28.0))
	result.position = RESULT.position
	result.custom_minimum_size.x = RESULT.size.x
	add_child(result)
	var rows: VBoxContainer = VBoxContainer.new()
	rows.add_theme_constant_override("separation", 10)
	result.add_child(rows)
	var title: String = LocalText.label(str(CareerTraining.DRILLS[drill][0])) if activity != SPARRING else LocalText.message("ROLL %d OF %d") % [roll_grades.size(), ROLLS]
	rows.add_child(_centered(title, UiTokens.DISPLAY, UiTokens.INK))
	rows.add_child(_centered(result_text(), UiTokens.LEAD, UiTokens.INK_2))
	if over:
		var worth: float = 1.0 + CareerTraining.PLAYED_BONUS * grade()
		rows.add_child(_centered(LocalText.message("THIS BLOCK IS WORTH ×%.2f") % worth, UiTokens.BODY, UiTokens.ACCENT))
	rows.add_child(UiKit.prompt_bar([["✕", "CONTINUE" if over else "NEXT ROLL"]], UiTokens.BODY, HORIZONTAL_ALIGNMENT_CENTER))


static func _centered(content: String, size: int, color: Color) -> Label:
	var label: Label = UiTokens.head(content, size, color)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	return label


func carry_on() -> void:
	## ✕ on the result: the next roll, or the block keeps its worth and he is loose in
	## the room with the door left.
	result.queue_free()
	result = null
	if not over:
		begin()
		return
	trained = true
	close()
	_stand_apart()


func _unhandled_input(event: InputEvent) -> void:
	if phase == "choose":
		if event.is_action_pressed(&"ui_up"):
			panel.step(-1)
		elif event.is_action_pressed(&"ui_down"):
			panel.step(1)
		elif event.is_action_pressed(&"ui_left"):
			panel.switch_group(-1)
		elif event.is_action_pressed(&"ui_right"):
			panel.switch_group(1)
		elif event.is_action_pressed(&"ui_accept"):
			begin()
		elif event.is_action_pressed(&"ui_cancel"):
			back_to_the_room()
		else:
			return
		get_viewport().set_input_as_handled()
	elif phase == "over" and event.is_action_pressed(&"ui_accept"):
		get_viewport().set_input_as_handled()
		carry_on()


func close() -> void:
	## The block keeps what the session was worth, and trains what he did here.
	if _closed:
		return
	_closed = true
	var done: bool = over or trained or not roll_grades.is_empty()
	if done:
		session.state.slots[slot] = SPARRING if activity == SPARRING else CareerTraining.block_id("drill", [drill])
	CareerTraining.grade_block(session.state, slot, grade() if done else 0.0)
	session.save()


func leave() -> void:
	## ✕ at the door: the camp goes on behind the loading cover.
	close()
	CampPlay.go(session, arena)


func finish() -> Node:
	## The same with no cover, at once (the hub comes back).
	if _done:
		return null
	_done = true
	close()
	return CampPlay.back(session, arena)
