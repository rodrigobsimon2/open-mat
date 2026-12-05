class_name GrapplingArena
extends Node3D
## Standing-start no-gi BJJ grappling arena controlled with PS5 DualSense.
##
## You control the BLUE fighter (Fighter A); the RED fighter (Fighter B) is a CPU
## modelled on the original AI scripts (OpponentDriver, docs/ia_oponente.md) that
## attacks, defends and submits too. Every transition is a real animated YANM clip (including releasing submissions and removing hooks from Back Mount)
## aligned and blended in world space, with shared YCX contact against the mat.

const CLINCH_RANGE_M: float = StandingRange.CLINCH_REACH_M
## Prototype adaptation: shots start from striking distance; the solo entry
## (StandingEntry) covers the remaining gap during the penetration step.
const SHOT_RANGE_M: float = StandingRange.SHOT_REACH_M
const MIN_BODY_SEPARATION_M: float = StandingLocomotion.BODY_DISTANCE_M
## Original 16-frame link blend window (+0x6c40 = 16.0f at 60 fps in 0x82ba8618,
## 0x82ba15d0 and 0x82d6bc68); paired animations run at 1.0x speed (0x82c64bf0).
const TRANSITION_BLEND_SEC: float = 16.0 / 60.0
const DEFENSE_WINDOW_FRAMES: int = 18

const ROUTES: Script = preload("res://arena/grappling_routes.gd")
const STATE_IDLE_CLIPS: Dictionary = ROUTES.STATE_IDLE_CLIPS
const STATE_ROLE_TITLES: Dictionary = ROUTES.STATE_ROLE_TITLES
const STATE_TRANSITIONS: Dictionary = ROUTES.STATE_TRANSITIONS
const BOTTOM_TRANSITIONS: Dictionary = ROUTES.BOTTOM_TRANSITIONS

@export var attributes_a: GrapplingAttributes = GrapplingAttributes.new()
@export var attributes_b: GrapplingAttributes = GrapplingAttributes.new()
@export var train_submission_defense: bool = false
## Original CPU levels 0..4 (Player.GetSt(324)); 2 is the middle setting.
@export_range(0, 4) var opponent_level: int = 2
@export var opponent_ai: bool = true
## CafArchetype id of the red CPU's game plan (GamePlan); "" = the neutral CPU.
@export var opponent_archetype: String = ""
@export var play_pre_fight_intro: bool = false
## Federation/event format (BoutRules.RULESETS); UFC BJJ by default.
@export var ruleset: String = BoutRules.DEFAULT_RULESET
## Bout card shown by the broadcast graphic (ScoreboardHud); fictional defaults.
@export var blue_name: String = "Lucas Moraes"
@export var blue_country: String = "br"
@export var red_name: String = "Ryan Cole"
@export var red_country: String = "us"
## Roster athlete in the red corner (AthleteRoster id, "" = the default red
## fighter): his own model when assets/athletes/<id>/model.glb exists, else a
## generic CAF body; name, flag and ratings come from the roster.
@export var red_athlete_id: String = ""
var blue_gym_id: String = ""
var red_gym_id: String = ""
## Official invitation bouts may use their event-issued gear.
var event_uniform: bool = false
@export var weight_class: String = "Lightweight / 155 lbs"
## Career fight day: share of the blue fighter's stamina ceiling at the bell
## (CareerWeek.stamina_ceiling); 1.0 outside the career.
@export_range(0.4, 1.0) var starting_ceiling: float = 1.0
## Career event being fought: its name and poster replace the ruleset's
## generic ones on the scoreboard and in the venue ("" = keep the ruleset's).
@export var event_title: String = ""
@export var event_art: String = ""
## Generic CAF characters (docs/modelos_genericos.md): no real roster fighter on the mat.
const BLUE_CHARACTER: String = "fighter_blue"
const ROUND_CUT_HOLD_SEC: float = 0.8
const ROUND_CUT_FADE_SEC: float = 0.6
## Most the post-bout body separation moves the pair apart in one frame.
const POST_BOUT_SEPARATION_STEP_M: float = 0.02

var round_cut: CanvasLayer = null
var _round_cut_tween: Tween = null
const RED_CHARACTER: String = "fighter_red"
## Created fighter (CREATE A FIGHTER menu) for the blue corner; null keeps the defaults.
var caf_profile: CafProfile = null
## Only official career bouts advance the saved record.
var career_profile_path: String = ""
## Skill points the created fighter earned in this bout (-1 = not awarded yet).
var caf_points_awarded: int = -1

var contest: SubmissionContest
var stamina_hud: StaminaHud
var submission_hud: SubmissionHud
var bout_finished: bool = false
var fighter_a: FighterRig
var fighter_b: FighterRig
var fight_camera: GrapplingCamera
var grapple_anchor: Node3D
var bout: BoutDirector
var scoreboard: ScoreboardHud
## Times the IBJJF referee restarted the bout in the centre (out of bounds).
var area_restarts: int = 0
## IBJJF points scoreboard (replaces `scoreboard` under points rulesets).
var ibjjf_scoreboard: IbjjfScoreboardHud
var adcc_scoreboard: AdccScoreboardHud
var adcc_guard_pull: bool = false
var corner_advice_hud: CornerAdviceHud
## True during the rest between rounds (fighters wait, controls frozen).
var interval: bool = false
## Bout result: winner side and how ("submission", "decision", "draw").
var winner_red: bool = false
var finish_method: String = ""
## Separation, celebration, replay and hand raise after the bout (BoutCeremony).
var ceremony: BoutCeremony
var intro: BoutIntro

var state_machine: GrappleStateMachine = GrappleStateMachine.new()
var input_buffer: InputRingBuffer = InputRingBuffer.new()
var submission_minigame: SubmissionOctagon = SubmissionOctagon.new()
var active_clip: String = "AA000_00"
var is_transitioning: bool = false
var pending_state: String = ""
var pending_slot: String = ""
var transition_frames: int = 0
var last_defense_msg: String = ""
var frame_counter: int = 0
const STICK_GESTURE: Script = preload("res://arena/stick_gesture.gd")
const PAIR_ALIGNMENT: Script = preload("res://arena/paired_pose_alignment.gd")
var stick_gesture: StickGesture = STICK_GESTURE.new()
var stand_dist_m: float = 1.00
var locomotion: StandingLocomotion = StandingLocomotion.new()
var limb_contact: LimbDepenetration = LimbDepenetration.new()
var turtle_side: TurtleSide = TurtleSide.new()
## Solo first half of the standing shot and the kani basami (StandingEntry).
var standing_entry: StandingEntry = StandingEntry.new()
var _entry_route: Dictionary = {}
## Frames the measure of the running standing entry adds to the block window.
var pending_range_frames: int = 0
var range_arc: RangeArc
var clinch_walk: ClinchWalk = ClinchWalk.new()
## Second paired clip of the transition in progress and the clip it follows.
var _chain_clip: String = ""
var _chain_after: String = ""
var _entry_blue_track: String = "A"
var _submission_buttons_held: Array[bool] = [false, false, false, false]
## Track ("A"/"B") Blue plays in the current idle; "B" after pulling guard.
var blue_track: String = "A"
var _clip_track: String = "A"
var _pending_track: String = "A"
var practice_start: int = 0
var practice: bool = false
var coach: PracticeCoach
var opponent: OpponentDriver
## Who started the running transition / the current submission hold.
var transition_by_red: bool = false
var submission_by_red: bool = false
var transition_serial: int = 0
## RouteTags tag and start state of the running transition (docs/traits.md).
var pending_tag: String = ""
var pending_from: String = ""
## What each fighter did this bout (BoutStats; career trait progress).
var bout_stats: BoutStats = BoutStats.new()
## 1 once that fighter was behind on the IBJJF scoreboard (CLUTCH comebacks).
var trailed: PackedInt32Array = PackedInt32Array([0, 0])
## Seconds the current idle position has lasted (IBJJF out-of-bounds restarts).
var state_seconds: float = 0.0
const HOLD_SLOTS: PackedStringArray = ["sub", "sub_alt", "sub_third", "sub_fourth", "escape"]


func _ready() -> void:
	if DisplayServer.window_get_mode() != DisplayServer.WINDOW_MODE_FULLSCREEN:
		DisplayServer.window_set_mode(DisplayServer.WINDOW_MODE_FULLSCREEN)
	EventVenue.install(self, event_rules())  # bowl (UFC BJJ) or IBJJF hall

	grapple_anchor = Node3D.new()
	grapple_anchor.name = "GrappleAnchor"
	add_child(grapple_anchor)

	fighter_a = FighterRig.new()
	fighter_a.name = "FighterA"
	grapple_anchor.add_child(fighter_a)
	if caf_profile != null:
		fighter_a.setup(
			Color(0.18, 0.42, 0.82), caf_profile.character(), _bout_appearance(caf_profile.appearance(), false, blue_gym_id)
		)
	else:
		fighter_a.setup(Color(0.18, 0.42, 0.82), BLUE_CHARACTER, _bout_appearance({}, false, blue_gym_id))
	_apply_caf_profile()
	if BoutRules.named(ruleset).is_adcc():
		var entered_weight: float = caf_profile.weight_lbs if caf_profile != null else 155.0
		weight_class = AdccScoring.division(entered_weight, not ruleset.begins_with(BoutRules.ADCC_OPEN))
	fighter_a.clip_finished.connect(_on_fighter_a_clip_finished)

	fighter_b = FighterRig.new()
	fighter_b.name = "FighterB"
	grapple_anchor.add_child(fighter_b)
	_setup_red_fighter()
	locomotion.setup(fighter_a, fighter_b)
	opponent = OpponentDriver.new(
		self,
		OpponentBrain.new(
			opponent_level, null, GamePlan.for_archetype(opponent_archetype, attributes_b.traits)
		)
	)
	SubmissionFinish.install(fighter_a)
	SubmissionFinish.install(fighter_b)
	TurtleSide.install(fighter_a)
	TurtleSide.install(fighter_b)
	for library: String in ExtraMotion.LIBRARY_PATHS:
		ExtraMotion.install(fighter_a, library)
		ExtraMotion.install(fighter_b, library)
	MirrorBaker.alias_all(fighter_a)  # after every library: no additions mid-fight
	MirrorBaker.alias_all(fighter_b)

	state_machine.stamina_a = StaminaPool.new(attributes_a.stamina_capacity())
	state_machine.stamina_b = StaminaPool.new(attributes_b.stamina_capacity())
	state_machine.stamina_a.start_at_ceiling(starting_ceiling)
	StaminaErosion.preload_catalog()  # no JSON parse on the first transition
	submission_hud = SubmissionHud.new()
	$CanvasLayer.add_child(submission_hud)
	submission_hud.configure(submission_minigame)
	range_arc = RangeArc.new()
	add_child(range_arc)
	stamina_hud = StaminaHud.new()
	$CanvasLayer.add_child(stamina_hud)
	stamina_hud.refresh(state_machine.stamina_a, state_machine.stamina_b)
	_install_scoreboard()
	corner_advice_hud = CornerAdviceHud.new()
	$CanvasLayer.add_child(corner_advice_hud)
	state_machine.current_state = "NEUTRAL"
	active_clip = "AA000_00"
	fighter_a.crossfade_to("AA000_00_A", true, 0.0)
	fighter_b.crossfade_to("AA000_00_B", true, 0.0)
	fighter_a.advance_pose(0.0)
	fighter_b.advance_pose(0.0)
	_clamp_fighters_above_tatame()
	fight_camera = $Camera3D as GrapplingCamera
	fight_camera.adcc_broadcast = adcc_scoreboard != null
	fight_camera.setup(fighter_a, fighter_b)
	fight_camera.original_shots = OriginalCameraShots.load_default()
	fight_camera.clip_space = grapple_anchor
	if not practice:
		MatchPresence.install(self)
	if not practice:
		ceremony = BoutCeremony.create(self)  # after the referee (docs/cerimonia_pos_luta.md)
	bout = BoutDirector.create(self, event_rules())
	intro = BoutIntro.create(self)
	PauseMenu.create(self)
	RenderBudget.install(self)  # steady frame cadence on slow GPUs
	if practice:
		coach = PracticeCoach.new()
		coach.arena = self
		$CanvasLayer.add_child(coach)
	if play_pre_fight_intro:
		intro.begin()
		_update_hud()
	else:
		_ring_round(FightSfx.ROUND_START_CUE)


func event_rules() -> BoutRules:
	## The ruleset with this bout's event name and poster (career events).
	var rules: BoutRules = BoutRules.named(ruleset)
	if not event_title.is_empty():
		rules.event_title = event_title
	if not event_art.is_empty():
		rules.event_art = event_art
	return rules


func _install_scoreboard() -> void:
	## UFC BJJ broadcast graphic, or the IBJJF points board for points rulesets.
	var rules: BoutRules = event_rules()
	if rules.is_adcc():
		adcc_scoreboard = AdccScoreboardHud.new()
		$CanvasLayer.add_child(adcc_scoreboard)
		adcc_scoreboard.set_fighters(red_name, red_country, blue_name, blue_country)
		stamina_hud.place(AdccScoreboardHud.red_rect(), AdccScoreboardHud.blue_rect(), true)
		return
	if not rules.uses_points():
		scoreboard = ScoreboardHud.new()
		$CanvasLayer.add_child(scoreboard)
		return
	ibjjf_scoreboard = IbjjfScoreboardHud.new()
	$CanvasLayer.add_child(ibjjf_scoreboard)
	ibjjf_scoreboard.configure(rules.broadcast, rules.event_title, rules.mat_label)
	if rules.is_opens():
		ibjjf_scoreboard.use_opens_columns()
	stamina_hud.place(
		IbjjfScoreboardHud.stamina_rect(false), IbjjfScoreboardHud.stamina_rect(true), true
	)


func _physics_process(delta: float) -> void:
	if bout != null and bout.adcc != null and bout.adcc.stoppage_left > 0.0:
		bout.adcc.stoppage_left = maxf(0.0, bout.adcc.stoppage_left - delta)
		_update_hud()
		return
	frame_counter += 1
	var in_intro: bool = intro != null and intro.active()
	if is_transitioning:
		transition_frames += 1
	else:
		state_seconds += delta
	if standing_entry.active() and standing_entry.advance():
		_finish_standing_entry()
	if not in_intro:
		_poll_controls(delta)
	if opponent_ai and not interval and not in_intro:
		opponent.tick(delta)
	if ceremony != null and ceremony.replaying():
		ceremony.step_replay(delta)  # recorded poses replace sampling and contact
	else:
		limb_contact.restore()
		fighter_b.advance_pose(delta)
		fighter_a.advance_pose(delta)
		_separate_bodies()
		_clamp_fighters_above_tatame()
		# Holds and transitions alike: with the twist bones restored before each
		# blend (TwistBones.restore) the push no longer bends the entries.
		limb_contact.apply(fighter_a, fighter_b, delta)
		if ceremony != null and not in_intro:
			ceremony.record()
	if not in_intro:
		_advance_submission(delta)
		fight_camera.shot_family = OriginalCameraShots.family_of(
			idle_clip(state_machine.current_state)
		)
		fight_camera.finish_clip = (
			SubmissionFinish.clip_for_state(state_machine.current_state)
			if bout_finished and finish_method == "submission"
			else ""
		)
		fight_camera.advance(delta, state_machine.current_state, is_transitioning, bout_finished)
	var engaged: bool = is_transitioning or submission_minigame.active or bout_finished
	var contact: bool = state_machine.current_state != "NEUTRAL" and not interval
	state_machine.stamina_a.regenerate(
		delta, GrapplingEffort.regeneration_rate(attributes_a, engaged, contact)
	)
	state_machine.stamina_b.regenerate(
		delta, GrapplingEffort.regeneration_rate(attributes_b, engaged, contact)
	)
	if bout != null and not in_intro and not practice:
		bout.advance(delta)
		update_clutch()
		_check_area_exit()
	_update_hud()


func _separate_bodies() -> void:
	## Detailed YCX hull (42 spheres): no body passing through the other.
	var standing: bool = (
		(state_machine.current_state == "NEUTRAL" and not is_transitioning)
		or (ceremony != null and ceremony.fighters_apart())
	)
	var after_bout: bool = ceremony != null and ceremony.fighters_apart()
	FighterSeparation.resolve(
		fighter_a, fighter_b, standing, POST_BOUT_SEPARATION_STEP_M if after_bout else INF
	)


func _clamp_fighters_above_tatame() -> void:
	# Limit first: the bowl floor height depends on where the pair ends up.
	var apart: bool = (
		(state_machine.current_state == "NEUTRAL" and not is_transitioning)
		or (ceremony != null and ceremony.fighters_apart())
	)
	CageContact.constrain(fighter_a, fighter_b, grapple_anchor, apart)
	fighter_a.position.y = 0.0
	fighter_b.position.y = 0.0
	var lift_a: float = BowlGeometry.lift_for(fighter_a.get_contact_world_spheres())
	var lift_b: float = BowlGeometry.lift_for(fighter_b.get_contact_world_spheres())
	# Engaged pairs share one lift (keeps contact); standing fighters each rest on their spot.
	grapple_anchor.position.y += 0.002 + (lift_a if apart else maxf(lift_a, lift_b))
	if apart:
		fighter_b.position.y = lift_b - lift_a


func _fighter_distance_m() -> float:
	var pa: Vector3 = fighter_a.get_bip_world_position()
	var pb: Vector3 = fighter_b.get_bip_world_position()
	return Vector2(pa.x - pb.x, pa.z - pb.z).length()


func _pair_landmarks() -> PackedVector3Array:
	var points: PackedVector3Array = PackedVector3Array()
	for fighter: FighterRig in [fighter_a, fighter_b]:
		for bone: String in ["Bip Pelvis", "Bip Spine1", "Bip Head"]:
			points.append(fighter.get_bone_world_position(bone))
	return points


static func _other_track(track: String) -> String:
	return "B" if track == "A" else "A"


func _play_paired_aligned(
	clip_base: String, looped: bool, backwards: bool = false, blue: String = "A"
) -> void:
	## blue: which paired track Fighter A (Blue) plays; Red always plays the other.
	MirrorBaker.ensure([fighter_a, fighter_b], clip_base)
	var old_a: Array[Transform3D] = fighter_a.snapshot_world_pose()
	var old_b: Array[Transform3D] = fighter_b.snapshot_world_pose()
	active_clip = clip_base
	_clip_track = blue
	_compute_aligned_anchor(clip_base, looped, backwards)
	fighter_a.crossfade_to(clip_base + "_" + blue, looped, 0.0, backwards)
	fighter_b.crossfade_to(clip_base + "_" + _other_track(blue), looped, 0.0, backwards)
	fighter_a.blend_from_world(old_a, TRANSITION_BLEND_SEC)
	fighter_b.blend_from_world(old_b, TRANSITION_BLEND_SEC)


func _compute_aligned_anchor(clip_base: String, looped: bool, backwards: bool = false) -> void:
	var target_points: PackedVector3Array = _pair_landmarks()
	fighter_a.position = Vector3.ZERO
	fighter_b.position = Vector3.ZERO
	fighter_a.rotation = Vector3.ZERO
	fighter_b.rotation = Vector3.ZERO
	var clip_a: String = clip_base + "_" + _clip_track
	var clip_b: String = clip_base + "_" + _other_track(_clip_track)
	var start_a: float = fighter_a.anim_player.get_animation(clip_a).length if backwards else 0.0
	var start_b: float = fighter_b.anim_player.get_animation(clip_b).length if backwards else 0.0
	fighter_a.pose_clip_at(clip_a, looped, start_a)
	fighter_b.pose_clip_at(clip_b, looped, start_b)
	grapple_anchor.global_transform = (
		PAIR_ALIGNMENT.fit(_pair_landmarks(), target_points) * grapple_anchor.global_transform
	)
	var clamped: Vector3 = OctagonBoundary.clamp_inside(grapple_anchor.global_position)
	grapple_anchor.global_position.x = clamped.x
	grapple_anchor.global_position.z = clamped.z


func _poll_controls(delta: float) -> void:
	if bout_finished or interval:
		return
	if state_machine.current_state == "NEUTRAL" and not is_transitioning:
		_apply_footwork_motion(PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y), delta)
		active_clip = fighter_a.current_clip().trim_suffix("_A")

	_walk_clinch(PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y))
	var rs: Vector2 = PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y)
	var standing: bool = state_machine.current_state == "NEUTRAL"
	var flicked: bool = stick_gesture.consume(
		rs, PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y), standing, PadModifiers.l2_held()
	)
	var face_slot: String = PadModifiers.submission_slot(_submission_buttons_held, true)

	if is_transitioning:
		# R2 defends only the red fighter's transitions; the CPU defends its own.
		if (
			transition_by_red
			and defense_window_open()
			and Input.is_action_just_pressed("grapple_block")
		):
			_defend_active_transition()
		return

	if submission_minigame.active:
		# RS steers the chase. Only the attacker may release or switch holds.
		if contest != null and contest.player_is_attacker:
			if face_slot.begins_with("sub") or face_slot == "escape":
				_trigger_action(face_slot)
			elif Input.is_action_just_pressed("grapple_escape"):
				_trigger_action("escape")
		return
	if Input.is_action_just_pressed("grapple_escape") and not submission_by_red:
		_trigger_action("escape")
		return
	if face_slot != "":
		_press_face(face_slot, standing)
		return
	if flicked:
		_flick_move(rs, standing)


func _walk_clinch(ls: Vector2) -> void:
	## LS in a grip starts one of the original's paired steps (ClinchWalk).
	var busy: bool = is_transitioning or submission_minigame.active or clinch_walk.stepping
	var toward: Vector3 = ClinchWalk.heading(ls, fight_camera.global_basis)
	if toward == Vector3.ZERO or not ClinchWalk.allowed(state_machine.current_state, busy):
		return
	var ahead: Vector3 = grapple_anchor.global_position + toward * ClinchWalk.CLEARANCE_M
	if not OctagonBoundary.clamp_inside(ahead).is_equal_approx(ahead):
		return  # no room for a whole step: the pair stays inside the area
	var clip: String = ClinchWalk.clip_for(
		idle_clip(state_machine.current_state),
		blue_track,
		grapple_anchor.global_basis.inverse() * toward
	)
	if not _has_paired_clip(clip):
		return
	_play_paired_aligned(clip, false, false, blue_track)
	clinch_walk.stepping = true


func _finish_clinch_step() -> void:
	## Back to the grip, or straight into the next step while LS is held.
	_enter_idle_state(state_machine.current_state)
	_walk_clinch(PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y))


func _press_face(face_slot: String, standing: bool) -> void:
	## L1 + face is a submission anywhere; alone, □ and △ only take the two
	## standing grips and ○ lets go (ControlScheme).
	if not face_slot.begins_with(PadModifiers.GRIP_PREFIX):
		_trigger_action(face_slot)
	elif standing:
		_trigger_action(face_slot.trim_prefix(PadModifiers.GRIP_PREFIX))


func _flick_move(rs: Vector2, standing: bool) -> void:
	## RS moves the position, L2 + RS takes down, L1 + RS is the second page.
	var l2: bool = PadModifiers.l2_held()
	if standing and not (l2 and rs.y < -absf(rs.x)):
		return  # standing apart, RS only shoots (operator 03/12/2026)
	var state: String = state_machine.current_state
	var slot: String = ControlScheme.slot_for(
		ControlScheme.layout(routes_for(state), state),
		ControlScheme.TAKEDOWN if l2 else ControlScheme.MOVE,
		1 if PadModifiers.l1_held() and not l2 else 0,
		ControlScheme.quantize(rs)
	)
	if slot == "":
		return
	input_buffer.push_command(
		OriginalRoutes.flick_command(rs, PadModifiers.l1_held(), l2, false), frame_counter
	)
	_trigger_action(slot, rs)


func _submission_slot() -> String:
	return PadModifiers.submission_slot(_submission_buttons_held)


func _defend_active_transition() -> void:
	## The fighter who did not start the transition pays and blocks it.
	var defender: GrapplingAttributes = attributes_a if transition_by_red else attributes_b
	var pool: StaminaPool = (
		state_machine.stamina_a if transition_by_red else state_machine.stamina_b
	)
	var who: String = "You" if transition_by_red else "Red"
	var cost: float = GrapplingEffort.defense_cost(defender, 4.0, pending_tag)
	if pool.current < cost:
		last_defense_msg = "%s is too tired to defend the transition." % who
		return
	standing_entry.cancel()
	pool.apply_drain(cost, GrapplingEffort.max_stamina_drain_ratio(defender))
	bout_stats.blocked(0 if transition_by_red else 1, pending_tag)
	pending_tag = ""
	if (
		pending_slot == "takedown"
		and (
			state_machine.current_state == "NEUTRAL"
			or state_machine.current_state.begins_with("CLINCH_")
		)
	):
		last_defense_msg = "SPRAWL! %s stuffed the takedown -> Front Headlock!" % who
		pending_state = "GROUND_SPRAWLNORMAL"
		pending_slot = "sprawl"
		transition_frames = _defense_window_frames() + 1
		# MC101 track A ends on top: the sprawling defender (fixed 27/11/2026).
		_pending_track = "A" if transition_by_red else "B"
		_play_paired_aligned("MC101_00", false, false, _pending_track)
	else:
		last_defense_msg = (
			"%s DEFENDED THE TRANSITION! (Stays in %s)"
			% [who.to_upper(), state_machine.current_state]
		)
		pending_state = ""
		pending_slot = ""
		_enter_idle_state(state_machine.current_state)


func trigger_red_action(slot: String) -> void:
	## CPU entry point: same routes, costs and checks as the player, red's role.
	_trigger_action(slot, Vector2.ZERO, true)


func _trigger_action(slot: String, direction: Vector2 = Vector2.ZERO, by_red: bool = false) -> void:
	if is_transitioning or bout_finished:
		return
	var cur: String = state_machine.current_state
	var table: Dictionary = routes_for_red(cur) if by_red else routes_for(cur)
	if not table.has(slot):
		return
	var entry: Dictionary = table[slot]
	if cur == "NEUTRAL" and not _in_entry_range(slot, entry):
		return
	var previous_side: int = turtle_side.side
	var clip: String = turtle_side.select_clip(cur, slot, direction, str(entry.get("clip", "")))
	turtle_side.side *= int(entry.get("side", entry.get("side_rel", 1)))  # end side relative to the start
	var next_st: String = str(entry.get("next", cur))
	var idle: String = turtle_side.idle_for(next_st, idle_clip(next_st))
	if not _has_paired_clip(clip) or not _has_paired_clip(idle):
		turtle_side.side = previous_side
		last_defense_msg = "Animation unavailable: %s -> %s (expected an A/B pair)." % [clip, idle]
		return
	if bout != null and bout.adcc != null:
		var foul: String = str(entry.get("adcc_foul", ""))
		var label: String = str(entry.get("label", "")).to_lower()
		if foul.is_empty() and "slam" in label:
			foul = "slam"
		var escaping: bool = cur.begins_with("SUBMIT_") and by_red != submission_by_red
		if not AdccScoring.legal(foul, escaping):
			turtle_side.side = previous_side
			bout.adcc.report_foul(int(by_red), foul, escaping)
			return
	var actor: GrapplingAttributes = attributes_b if by_red else attributes_a
	var pool: StaminaPool = state_machine.stamina_b if by_red else state_machine.stamina_a
	var tag: String = RouteTags.tag_of(cur, entry, actor_track(by_red))
	var cost: float = GrapplingEffort.transition_cost(
		actor, 5.0, tag, attributes_a if by_red else attributes_b
	)
	if cur.begins_with("SUBMIT_") and slot == "escape":
		cost = 0.0  # An exhausted defender must still be able to leave the hold.
	if pool.current < cost:
		turtle_side.side = previous_side
		if not by_red:
			last_defense_msg = "Not enough stamina: %.1f; needs %.1f." % [pool.current, cost]
		return
	var erosion: float = StaminaErosion.ratio_for(clip, cur)  # original wdat+0x28 ratio
	pool.apply_drain(cost, GrapplingEffort.max_stamina_drain_ratio(actor, erosion))
	last_defense_msg = "Red: %s" % str(entry.get("label", slot)) if by_red else ""
	bout_stats.attempted(1 if by_red else 0, tag)
	if slot.begins_with("sub") and next_st.begins_with("SUBMIT_"):
		var carry: float = 0.0
		if cur.begins_with("SUBMIT_") and submission_minigame.active:
			carry = maxf(submission_minigame.meter, 0.0) * FighterTraits.chain_carry(actor)
		var origin: String = contest.from_state if cur.begins_with("SUBMIT_") and contest != null else cur
		_begin_contest(by_red, RouteTags.sub_kind(next_st), carry, origin)
	elif cur.begins_with("SUBMIT_"):
		if contest != null and submission_minigame.active:
			contest.cancel()
		bout_stats.chase_ended("cancelled")
		submission_minigame.active = false
	if clip == "":
		bout_stats.completed(1 if by_red else 0, tag, cur)
		_enter_idle_state(next_st)
		return
	is_transitioning = true
	transition_frames = 0
	transition_by_red = by_red
	adcc_guard_pull = (
		IbjjfScoring.is_guard(next_st)
		and not cur.begins_with("GROUND_")
		and str(entry.get("then", "A")) == "B"
	)
	transition_serial += 1
	pending_state = next_st
	pending_slot = slot
	pending_tag = tag
	pending_from = cur
	pending_range_frames = 0
	_chain_after = clip
	_chain_clip = str(entry.get("finish", ""))
	if cur == "NEUTRAL":
		pending_range_frames = StandingRange.window_frames(
			StandingRange.quality(slot, entry, _fighter_distance_m())
		)
	# Entry tracks belong to whoever acts; Blue takes the other one when Red acts.
	var actor_track: String = str(entry.get("blue", "A"))
	var then_track: String = str(entry.get("then", "A"))
	_pending_track = _other_track(then_track) if by_red else then_track
	var blue_plays: String = _other_track(actor_track) if by_red else actor_track
	if StandingEntry.has_entry(entry) and _has_entry_clip(entry["entry"] as Dictionary):
		_play_standing_entry(entry, by_red, blue_plays)
		return
	_play_paired_aligned(clip, false, bool(entry.get("reverse", false)), blue_plays)


func _has_entry_clip(solo: Dictionary) -> bool:
	return fighter_a.has_clip(str(solo.get("clip", "")) + "_A")


func _play_standing_entry(route: Dictionary, by_red: bool, blue_plays: String) -> void:
	## The attacker plays the solo entry on track A while the defender keeps the
	## stance where he stands; the paired clip takes over at the junction frame.
	var solo: Dictionary = route["entry"]
	var attacker: FighterRig = fighter_b if by_red else fighter_a
	var defender: FighterRig = fighter_a if by_red else fighter_b
	var distance: float = _fighter_distance_m()
	var old_a: Array[Transform3D] = fighter_a.snapshot_world_pose()
	var old_b: Array[Transform3D] = fighter_b.snapshot_world_pose()
	var target_points: PackedVector3Array = _pair_landmarks()
	for fighter: FighterRig in [fighter_a, fighter_b]:
		fighter.position = Vector3.ZERO
		fighter.rotation = Vector3.ZERO
	active_clip = str(solo["clip"])
	_clip_track = "B" if by_red else "A"
	attacker.pose_clip_at(active_clip + "_A", false, 0.0)
	defender.pose_clip_at(StandingEntry.DEFENDER_IDLE, true, 0.0)
	defender.position.z = distance - StandingEntry.DEFENDER_IDLE_GAP_M
	grapple_anchor.global_transform = (
		PAIR_ALIGNMENT.fit(_pair_landmarks(), target_points) * grapple_anchor.global_transform
	)
	attacker.crossfade_to(active_clip + "_A", false, 0.0)
	defender.crossfade_to(StandingEntry.DEFENDER_IDLE, true, 0.0)
	fighter_a.blend_from_world(old_a, TRANSITION_BLEND_SEC)
	fighter_b.blend_from_world(old_b, TRANSITION_BLEND_SEC)
	_entry_route = route
	_entry_blue_track = blue_plays
	standing_entry.begin(attacker, solo, distance)


func _finish_standing_entry() -> void:
	## Junction frame: the paired clip starts from the pose the entry reached.
	standing_entry.cancel()
	_play_paired_aligned(
		str(_entry_route.get("clip", "")),
		false,
		bool(_entry_route.get("reverse", false)),
		_entry_blue_track
	)


func actor_track(by_red: bool) -> String:
	## The idle track the acting fighter plays now (A = top on the ground).
	if state_machine.current_state == "NEUTRAL":
		return "A"
	return _other_track(blue_track) if by_red else blue_track


func _begin_contest(
	by_red: bool, kind: String = RouteTags.SUB_ARM, carry: float = 0.0, origin: String = ""
) -> void:
	## The attacker's ratings and pool drive the chase; the player plays their side.
	## `carry`: meter kept from the previous hold (CHAIN ATTACKER); `origin`: the
	## position the first hold of the chain was locked from.
	submission_by_red = by_red
	bout_stats.chase_started(1 if by_red else 0, kind)
	var pools: Array = (
		[state_machine.stamina_b, state_machine.stamina_a]
		if by_red
		else [state_machine.stamina_a, state_machine.stamina_b]
	)
	contest = SubmissionContest.new(
		submission_minigame,
		attributes_b if by_red else attributes_a,
		attributes_a if by_red else attributes_b,
		pools[0],
		pools[1],
		kind
	)
	contest.guided = practice and coach != null and coach.lesson != PracticeCoach.FREE
	contest.from_state = origin
	contest.begin(false if by_red else not train_submission_defense, carry)


func entry_in_range(slot: String, entry: Dictionary) -> bool:
	## Pure range check shared by the player and the CPU.
	var distance: float = _fighter_distance_m()
	return (
		distance <= _entry_reach(slot, entry) and distance >= float(entry.get("min_range_m", 0.0))
	)


static func _entry_reach(slot: String, entry: Dictionary) -> float:
	return StandingRange.reach(slot, entry)


func _in_entry_range(slot: String, entry: Dictionary) -> bool:
	## Shots reach farther; the kani basami also needs space to dive (min_range_m).
	var distance: float = _fighter_distance_m()
	var reach: float = _entry_reach(slot, entry)
	var minimum: float = float(entry.get("min_range_m", 0.0))
	if distance > reach:
		last_defense_msg = (
			"Out of range (%.2f m > %.2f m) — close the distance with the Left Stick (LS)!"
			% [distance, reach]
		)
		return false
	if distance < minimum:
		last_defense_msg = (
			"Too close (%.2f m < %.2f m) — back off with the LS to make space."
			% [distance, minimum]
		)
		return false
	return true


func routes_for(state: String) -> Dictionary:
	## Blue underneath (track B) only sees moves recovered for the bottom fighter;
	## original command routes for Blue's role fill RS directions and free buttons.
	return _routes_for_track(state, blue_track)


func routes_for_red(state: String) -> Dictionary:
	## Red plays the other track; standing is symmetric, so Red reuses NEUTRAL's A moves.
	return _routes_for_track(state, "A" if state == "NEUTRAL" else _other_track(blue_track))


static func _routes_for_track(state: String, track: String) -> Dictionary:
	var curated: Dictionary = (
		(BOTTOM_TRANSITIONS if track == "B" else STATE_TRANSITIONS).get(state, {}) as Dictionary
	)
	return OriginalRoutes.merge(curated, state, track)


static func idle_clip(state: String, fallback: String = "") -> String:
	var original: String = OriginalRoutes.idle(state)
	return str(STATE_IDLE_CLIPS.get(state, original if original != "" else fallback))


func _has_paired_clip(clip_base: String) -> bool:
	MirrorBaker.ensure([fighter_a, fighter_b], clip_base)
	return fighter_a.has_clip(clip_base + "_A") and fighter_b.has_clip(clip_base + "_B")


func _on_fighter_a_clip_finished(finished_name: String) -> void:
	# Blending can leave a completion from the previous clip in flight.
	if finished_name != active_clip + "_" + _clip_track:
		return
	if is_transitioning and pending_state != "":
		if _play_chained_finish():
			return
		var target: String = pending_state
		if pending_tag != "":
			bout_stats.completed(1 if transition_by_red else 0, pending_tag, pending_from)
		pending_state = ""
		pending_slot = ""
		pending_tag = ""
		blue_track = _pending_track
		_enter_idle_state(target)
	elif clinch_walk.stepping:
		_finish_clinch_step()


func _play_chained_finish() -> bool:
	## A route's "finish" clip follows its "clip" in the same transition (the
	## double leg: FC000 legs caught and driven, then FC010 the finish). A
	## defended move plays another clip, so nothing chains after it.
	if _chain_clip == "" or active_clip != _chain_after or not _has_paired_clip(_chain_clip):
		return false
	var finish: String = _chain_clip
	_chain_clip = ""
	_play_paired_aligned(finish, false, false, _clip_track)
	return true


func _check_area_exit() -> void:
	## In the square-mat venues, the referee can restart a bout at the centre.
	if bout_finished or interval or not bout.is_fighting():
		return
	if bout.adcc != null:
		AdccAreaExit.check(self)
		return
	if bout.points == null:
		return
	if bout.points.restart_standing and not is_transitioning:
		bout.points.restart_standing = false
		restart_in_center(false)
		return
	var center: Vector2 = IbjjfAreaExit.pair_center(_pair_landmarks())
	var restart: IbjjfAreaExit.Restart = IbjjfAreaExit.restart_for(
		state_machine.current_state, is_transitioning, center, state_seconds
	)
	if restart == IbjjfAreaExit.Restart.SUBMISSION_EXIT:
		bout.points.award_submission_exit(1 if submission_by_red else 0)
		if contest != null:
			contest.cancel()
		bout_stats.chase_ended("cancelled")
		submission_minigame.active = false
		restart_in_center(false)
	elif restart != IbjjfAreaExit.Restart.NONE:
		restart_in_center(restart == IbjjfAreaExit.Restart.KEEP_POSITION)


func restart_in_center(keep_position: bool) -> void:
	## Same position on the ground, or both standing apart; behind a short cut
	## (the walk back to the centre is not played).
	if not keep_position:
		_reset_positions(false)
	var center: Vector2 = IbjjfAreaExit.pair_center(_pair_landmarks())
	grapple_anchor.global_position -= Vector3(center.x, 0.0, center.y)
	area_restarts += 1
	_round_cut(IbjjfAreaExit.CAPTION)


func _enter_idle_state(new_state: String) -> void:
	if new_state != state_machine.current_state:
		state_seconds = 0.0
	is_transitioning = false
	transition_frames = 0
	clinch_walk.stepping = false
	standing_entry.cancel()
	state_machine.current_state = new_state
	turtle_side.settle(new_state)
	var idle_base: String = turtle_side.idle_for(new_state, idle_clip(new_state, "AA000_00"))
	if new_state == "NEUTRAL":
		# AA000_00 places Fighter B exactly 1.0 m ahead; footwork offsets start from there.
		stand_dist_m = 1.0
		# Standing is symmetric and the footwork expects Blue on track A, Red on
		# B (StandingLocomotion turns Red by 180 deg). A Red standing attack plays
		# Red on A; when it came back to standing with the tracks still swapped
		# (leg lock escape KJ030, single leg release EL700), the footwork turned
		# Red's back to Blue before his next attack (operator 30/11/2026).
		blue_track = "A"
	_play_paired_aligned(idle_base, true, false, blue_track)


func _apply_footwork_motion(ls: Vector2, delta: float) -> void:
	locomotion.advance(ls, delta, fight_camera.global_basis)
	CageContact.constrain(fighter_a, fighter_b, grapple_anchor, true)
	stand_dist_m = _fighter_distance_m()


func _update_range_hud(in_intro: bool) -> void:
	## Half-moon under Blue's feet: only while both stand apart and may attack.
	var standing: bool = (
		state_machine.current_state == "NEUTRAL"
		and not is_transitioning
		and not bout_finished
		and not interval
		and not in_intro
	)
	var blue: Vector3 = fighter_a.get_bip_world_position()
	var red: Vector3 = fighter_b.get_bip_world_position()
	blue.y = fighter_a.global_position.y
	red.y = fighter_b.global_position.y
	range_arc.refresh(standing, blue, red, routes_for("NEUTRAL") if standing else {})


func _update_hud() -> void:
	var in_intro: bool = intro != null and intro.active()
	if range_arc != null:
		_update_range_hud(in_intro)
	if stamina_hud != null:
		stamina_hud.visible = not in_intro
		stamina_hud.refresh(state_machine.stamina_a, state_machine.stamina_b)
	if scoreboard != null:
		scoreboard.visible = not in_intro and not practice
		scoreboard.refresh(bout)
	if ibjjf_scoreboard != null:
		ibjjf_scoreboard.visible = not in_intro and not practice
		ibjjf_scoreboard.refresh(bout, get_physics_process_delta_time())
	if adcc_scoreboard != null:
		adcc_scoreboard.visible = not in_intro and not practice
		adcc_scoreboard.refresh(bout, get_physics_process_delta_time())
	if corner_advice_hud != null and not practice:
		corner_advice_hud.refresh(bout)


func defense_window_open() -> bool:
	## Blocks fit between frame 4 and the rating/stamina window; holds cannot be blocked.
	return (
		is_transitioning
		and pending_slot not in HOLD_SLOTS
		and transition_frames >= 4
		and transition_frames <= _defense_window_frames()
	)


func _defense_window_frames() -> int:
	return pending_range_frames + defense_window_for(
		attributes_b if transition_by_red else attributes_a,
		attributes_a if transition_by_red else attributes_b,
		(state_machine.stamina_b if transition_by_red else state_machine.stamina_a).ratio(),
		(state_machine.stamina_a if transition_by_red else state_machine.stamina_b).ratio(),
		pending_tag,
		pending_from
	)


static func defense_window_for(
	attacker: GrapplingAttributes,
	defender: GrapplingAttributes,
	attacker_ratio: float,
	defender_ratio: float,
	tag: String,
	from_state: String
) -> int:
	## Frames the defender has to block: the tag's area ratings and stamina
	## (shared with BoutSim). Equal 50s at full stamina give 18 frames.
	var attack: float = attacker.attack_score(tag, from_state) * attacker_ratio
	var defense: float = defender.defense_score(tag, from_state) * defender_ratio
	return clampi(roundi(DEFENSE_WINDOW_FRAMES + (defense - attack) * 40.0), 7, 32)


func _advance_submission(delta: float) -> void:
	var in_hold: bool = state_machine.current_state.begins_with("SUBMIT_") and not is_transitioning
	if in_hold and submission_minigame.active and contest != null:
		var result: String = contest.advance(
			PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y), delta
		)
		bout_stats.chase_tick(
			clampf(submission_minigame.meter / SubmissionOctagon.METER_LIMIT, 0.0, 1.0), delta
		)
		if result == "tapout":
			bout_stats.chase_ended("tapout")
			_finish_submission()
		elif result == "escape":
			bout_stats.chase_ended("escape")
			_trigger_action("escape", Vector2.ZERO, submission_by_red)
			last_defense_msg = (
				"ESCAPE! %s escaped the submission." % ("You" if submission_by_red else "Red")
			)
	if submission_hud != null:
		var player_attacks: bool = contest.player_is_attacker if contest != null else true
		var ceremony_clear: bool = ceremony == null or ceremony.shows_submission_hud()
		if contest != null:
			submission_hud.show_factors(contest.player_profile(), contest.player_cost())
		submission_hud.refresh(
			(in_hold or bout_finished) and ceremony_clear,
			player_attacks,
			"TAPOUT" if bout_finished else ""
		)


func _finish_submission() -> void:
	## Play both completion roles once; keep their final pose until Menu restarts.
	bout_finished = true
	winner_red = submission_by_red
	finish_method = "submission"
	pending_state = ""
	pending_slot = ""
	var clip: String = turtle_side.oriented_finish(
		SubmissionFinish.clip_for_state(state_machine.current_state)
	)
	if clip != "" and _has_paired_clip(clip):
		_play_paired_aligned(clip, false, false, blue_track)
	last_defense_msg = "TAPOUT! %s won by submission." % ("Red" if submission_by_red else "Blue")
	_close_bout_stats(1 if winner_red else 0, "submission")
	_award_caf_points()


func restart_bout() -> void:
	## Start menu "Restart": a new bout from round 1 with fresh stamina.
	if coach != null:
		coach.select(coach.lesson)
		return
	reset_bout()
	if bout != null:
		bout.reset()


func start_bout_after_intro() -> void:
	## Called by BoutIntro when the pre-bout fighter presentation finishes or is skipped.
	_reset_positions(false)
	var referee: Referee = get_node_or_null("Referee") as Referee
	if referee != null:
		referee.take_position()
	_clamp_fighters_above_tatame()
	_update_hud()
	_ring_round(FightSfx.ROUND_START_CUE)


func begin_interval() -> void:
	## Round over: sound the horn, send both fighters to their corners and referee to centre.
	_reset_positions(false)
	interval = true
	_round_cut("END OF ROUND %d" % (bout.round_number if bout != null else 1))
	var corners: CornerTeam = get_node_or_null("Corners") as CornerTeam
	if corners != null:
		corners.send_fighters_to_corners()
	_clamp_fighters_above_tatame()
	_update_hud()
	_ring_round(FightSfx.ROUND_END_CUE)


func start_round() -> void:
	## Original round start (0x82c7c128 -> 0x82c7b668): fighters return from their
	## corners to centre mat, recover between-round stamina and hear the bell.
	interval = false
	_reset_positions(false)
	_round_cut("ROUND %d" % (bout.round_number if bout != null else 1))
	if opponent != null:
		opponent.reset()
	var referee: Referee = get_node_or_null("Referee") as Referee
	if referee != null:
		referee.release()
	var rounds_done: int = bout.round_number - 1 if bout != null else 0
	state_machine.stamina_a.round_break(attributes_a.cardio, rounds_done)
	state_machine.stamina_b.round_break(attributes_b.cardio, rounds_done)
	_update_hud()
	_ring_round(FightSfx.ROUND_START_CUE)


func _round_cut(caption: String) -> void:
	## Broadcast cut between rounds: the fighters change places (centre <-> corners)
	## behind black, then the picture fades back in under the round caption.
	if round_cut == null:
		round_cut = CanvasLayer.new()
		round_cut.layer = 40
		round_cut.name = "RoundCut"
		add_child(round_cut)
		var black: ColorRect = ColorRect.new()
		black.name = "Black"
		black.color = Color.BLACK
		black.mouse_filter = Control.MOUSE_FILTER_IGNORE
		black.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		round_cut.add_child(black)
		var label: Label = BroadcastStyle.label("", 64, Color.WHITE, true)
		label.name = "Caption"
		label.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
		label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
		round_cut.add_child(label)
	var black_rect: ColorRect = round_cut.get_node("Black")
	var caption_label: Label = round_cut.get_node("Caption")
	caption_label.text = caption
	black_rect.modulate.a = 1.0
	caption_label.modulate.a = 1.0
	if _round_cut_tween != null:
		_round_cut_tween.kill()
	_round_cut_tween = create_tween()
	_round_cut_tween.tween_interval(ROUND_CUT_HOLD_SEC)
	_round_cut_tween.tween_property(black_rect, "modulate:a", 0.0, ROUND_CUT_FADE_SEC)
	_round_cut_tween.tween_property(caption_label, "modulate:a", 0.0, ROUND_CUT_FADE_SEC)


func end_by_decision(winner: int, kind: String) -> void:
	## Judges' decision (winner 0 = blue, 1 = red, -1 = draw) ends the bout.
	if contest != null:
		contest.cancel()
	submission_minigame.active = false
	interval = false
	bout_finished = true
	winner_red = winner == 1
	finish_method = "draw" if winner < 0 else "decision"
	if bout != null and bout.adcc != null and kind == "dq":
		finish_method = "dq"
	_close_bout_stats(winner, kind)
	_award_caf_points()
	_update_hud()
	_ring_round(FightSfx.ROUND_END_CUE)


func _close_bout_stats(winner: int, kind: String) -> void:
	## Result counters (BoutStats.finish) and the IBJJF positions banked.
	if bout != null and bout.points != null:
		for fighter: int in range(2):
			bout_stats.add(fighter, "positions_scored", bout.points.banked[fighter])
	else:
		for fighter: int in range(2):
			for tag: String in [RouteTags.TAKEDOWN, RouteTags.SWEEP, RouteTags.BACK_TAKE, RouteTags.PASS]:
				bout_stats.add(fighter, "positions_scored", int(bout_stats.done[fighter].get(tag, 0)))
	var distance: bool = kind not in ["submission", "dq"]
	bout_stats.finish(winner, kind, distance, trailed)


func update_clutch() -> void:
	## CLUTCH: behind on the IBJJF scoreboard with a minute or less on the clock.
	## Also remembers who trailed (comeback wins).
	attributes_a.clutch_active = false
	attributes_b.clutch_active = false
	if bout == null or bout.points == null or not bout.is_fighting():
		return
	var cards: Array[IbjjfScoring.Card] = bout.points.cards
	for fighter: int in range(2):
		if IbjjfScoring.behind(cards[fighter], cards[1 - fighter]):
			trailed[fighter] = 1
			if bout.time_left <= FighterTraits.CLUTCH_SECONDS:
				(attributes_a if fighter == 0 else attributes_b).clutch_active = true


func _award_caf_points() -> void:
	## Career progression: the blue (created) fighter banks skill points once per bout.
	if career_profile_path.is_empty() or caf_profile == null or caf_points_awarded >= 0:
		return
	var result: int = 0
	if finish_method != "draw":
		result = -1 if winner_red else 1
	caf_points_awarded = caf_profile.award_bout(result, finish_method == "submission")
	caf_profile.save(career_profile_path)


func _bout_appearance(base: Dictionary, red: bool, gym_id: String) -> Dictionary:
	var light: bool = red and (caf_profile == null or caf_profile.gear_color("rashguard").v < 0.6)
	var out: Dictionary = CafStandardUniform.appearance(base, light, gym_id)
	return EventKits.dress(out, ruleset, red) if event_uniform else out


func _setup_red_fighter() -> void:
	var athlete: RosterAthlete = AthleteRoster.by_id(red_athlete_id) if not red_athlete_id.is_empty() else null
	if athlete == null:
		fighter_b.setup(Color(0.82, 0.22, 0.22), RED_CHARACTER, _bout_appearance({}, true, red_gym_id))
		return
	var appearance: Dictionary = AthleteAssets.appearance(athlete)
	appearance.erase("rashguard")
	appearance.erase("trunks")
	fighter_b.setup(
		Color(0.82, 0.22, 0.22), AthleteAssets.character(athlete), _bout_appearance(appearance, true, athlete.gym_id)
	)
	var profile: CafProfile = athlete.to_profile()
	if not AthleteAssets.has_model(athlete.id):
		profile.apply_to(fighter_b)  # generic body: the athlete's height and build
	attributes_b = profile.build_attributes()
	red_name = athlete.name
	red_country = athlete.flag_code()


func _apply_caf_profile() -> void:
	## Physique, height and bout-card identity of the created fighter (docs/criar_lutador.md).
	if caf_profile == null:
		return
	caf_profile.apply_to(fighter_a)
	attributes_a = caf_profile.build_attributes()
	if not caf_profile.display_name().is_empty():
		blue_name = caf_profile.display_name()
	blue_country = caf_profile.country
	weight_class = caf_profile.weight_class()


func reset_bout() -> void:
	## Restart training with the configured profiles and fresh two-tier stamina.
	caf_points_awarded = -1
	if intro != null:
		intro.reset()
	if ceremony != null:
		ceremony.reset()
	_reset_positions(true)
	bout_stats = BoutStats.new()
	trailed = PackedInt32Array([0, 0])
	bout_finished = false
	area_restarts = 0
	interval = false
	finish_method = ""
	winner_red = false
	last_defense_msg = "New training bout."
	_update_hud()
	_ring_round(FightSfx.ROUND_START_CUE)


func _ring_round(cue: String) -> void:
	var sfx: FightSfx = get_node_or_null("FightSfx") as FightSfx
	if sfx != null:
		sfx.play_round_cue(cue)


func _reset_positions(fresh_stamina: bool) -> void:
	if contest != null:
		contest.cancel()
	transition_by_red = false
	adcc_guard_pull = false
	submission_by_red = false
	if opponent != null:
		opponent.reset()
	turtle_side.side = 1
	blue_track = "A"
	submission_minigame.active = false
	if fresh_stamina:
		state_machine.stamina_a = StaminaPool.new(attributes_a.stamina_capacity())
		state_machine.stamina_b = StaminaPool.new(attributes_b.stamina_capacity())
		state_machine.stamina_a.start_at_ceiling(starting_ceiling)
	pending_state = ""
	pending_slot = ""
	pending_tag = ""
	_enter_idle_state("NEUTRAL")
	# A reset is a cut, not a motion: blending from a ground pose to the standing
	# start dragged one body through the other for 0.3 s (27/11/2026).
	for fighter: FighterRig in [fighter_a, fighter_b]:
		fighter.pose_blend.duration = 0.0
		fighter.advance_pose(0.0)
