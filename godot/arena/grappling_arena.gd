class_name GrapplingArena
extends Node3D
## Standing-start no-gi BJJ grappling arena controlled with PS5 DualSense.
##
## You control the BLUE fighter (Fighter A); the RED fighter (Fighter B) is a CPU
## modelled on the original AI scripts (OpponentDriver, AGENTS.md) that
## attacks, defends and submits too. Every transition is a real animated YANM clip (including releasing submissions and removing hooks from Back Mount)
## aligned and blended in world space, with shared support against the mat.

const CLINCH_RANGE_M: float = StandingRange.CLINCH_REACH_M
## Prototype adaptation: shots start from striking distance; the solo entry
## (StandingEntry) covers the remaining gap during the penetration step.
const SHOT_RANGE_M: float = StandingRange.SHOT_REACH_M
const MIN_BODY_SEPARATION_M: float = StandingLocomotion.BODY_DISTANCE_M
## Original 16-frame link blend window (+0x6c40 = 16.0f at 60 fps in 0x82ba8618,
## 0x82ba15d0 and 0x82d6bc68); paired animations run at 1.0x speed (0x82c64bf0).
const TRANSITION_BLEND_SEC: float = 16.0 / 60.0

const ROUTES: Script = preload("res://arena/grappling_routes.gd")
const STATE_IDLE_CLIPS: Dictionary = ROUTES.STATE_IDLE_CLIPS
const STATE_ROLE_TITLES: Dictionary = ROUTES.STATE_ROLE_TITLES
const STATE_TRANSITIONS: Dictionary = ROUTES.STATE_TRANSITIONS
const BOTTOM_TRANSITIONS: Dictionary = ROUTES.BOTTOM_TRANSITIONS

@export var attributes_a: GrapplingAttributes = GrapplingAttributes.new()
@export var attributes_b: GrapplingAttributes = GrapplingAttributes.new()
@export var train_submission_defense: bool = false
## Body weights of the two fighters in kg (WeightEdge); 0 = unknown, no edge.
@export var weight_kg_a: float = 0.0
@export var weight_kg_b: float = 0.0
var _weight_edge_applied: bool = false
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
var blue_gym_id: String = ""
var red_gym_id: String = ""
## Official invitation bouts may use their event-issued gear.
var event_uniform: bool = false
## Blue fights without the rash guard (ADCC only, CareerState.adcc_shirtless).
var blue_shirtless: bool = false
## Leggings under the shorts, "" or a colour of HumanClothes.LEGGING_COLOURS (IBJJF only).
var blue_leggings: String = ""
var red_leggings: String = ""
var red_roster_id: String = ""
## The red fighter's own kits ({"rashguard_kit", "trunks_kit"}); {} = his academy's uniform.
var red_kits: Dictionary = {}
## The mat this bout is called to (CareerTournament.mat_label); empty: the ruleset's own.
var mat_label: String = ""
@export var weight_class: String = "Light / 168.0 lbs / 76.0 kg"
## Career fight day: share of the blue fighter's stamina ceiling at the bell
## (CareerWeek.stamina_ceiling); 1.0 outside the career.
@export_range(0.4, 1.0) var starting_ceiling: float = 1.0
## The red rival's share: he arrives with his own camp fatigue, trip and the
## bouts he already won that day (CareerTournament.Entrant.stamina_ceiling).
@export_range(0.4, 1.0) var opponent_ceiling: float = 1.0
## Career event being fought: its name and poster replace the ruleset's
## generic ones on the scoreboard and in the venue ("" = keep the ruleset's).
@export var event_title: String = ""
@export var event_art: String = ""
## Most the post-bout body separation moves the pair apart in one frame.
const POST_BOUT_SEPARATION_STEP_M: float = 0.02

var round_cut: CanvasLayer = null
var round_cut_tween: Tween = null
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
## The clip space the original's ground cameras were placed in; not the anchor's under a bank idle.
var camera_space: Node3D
var bout: BoutDirector
var scoreboard: ScoreboardHud
## Times the IBJJF referee restarted the bout in the centre (out of bounds).
var area_restarts: int = 0
## IBJJF points scoreboard (replaces `scoreboard` under points rulesets).
var ibjjf_scoreboard: IbjjfScoreboardHud
var adcc_scoreboard: AdccScoreboardHud
## The player's grade as he fights, in career bouts (null elsewhere).
var performance_bar: PerformanceBar
var adcc_guard_pull: bool = false
var corner_advice_hud: CornerAdviceHud
## True during the rest between rounds (fighters wait, controls frozen).
var interval: bool = false
## Bout result: winner side and how ("submission", "decision", "draw").
var winner_red: bool = false
var finish_method: String = ""
## Separation and celebration after the bout (BoutCeremony).
var ceremony: BoutCeremony
var intro: BoutIntro

var state_machine: GrappleStateMachine = GrappleStateMachine.new()
var input_buffer: InputRingBuffer = InputRingBuffer.new()
var submission_minigame: SubmissionOctagon = SubmissionOctagon.new()
var follow_up: ArenaControls.FollowUp
var follow_up_ready: bool = false
var active_clip: String = "AA000_00"
var is_transitioning: bool = false
var pending_state: String = ""
var pending_slot: String = ""
var transition_frames: int = 0
var _frame_part: float = 0.0
var last_defense_msg: String = ""
var frame_counter: int = 0
const STICK_GESTURE: Script = preload("res://arena/stick_gesture.gd")
const PAIR_ALIGNMENT: Script = preload("res://arena/paired_pose_alignment.gd")
var stick_gesture: StickGesture = STICK_GESTURE.new()
var submission_button_held: bool = false
var release_button_held: bool = false
var stand_up_button_held: bool = false
@onready var submission_cue: AudioStreamPlayer = get_node_or_null("SubmissionCue") as AudioStreamPlayer
var stand_dist_m: float = 1.00
var locomotion: StandingLocomotion = StandingLocomotion.new()
var limb_contact: LimbDepenetration = LimbDepenetration.new()
var skin_separation: SkinSeparation = SkinSeparation.new()
## Off in bouts since 13/12/2026 (operator: "a maioria delas parece ter um gap e travamentos,
## pulos de quadro", "vamos reverter tudo ao original"): the drawn pose is the ragdoll's, as in
## the original. With the pass the jump of a tick over the 31 holds was 11.8 mm at p95 and 21 cm at
## worst, against 2.6 mm and 7 cm without it (tools/measure_pose_smoothness.gd), and a tick cost
## 8-12 ms against 5-7. SKIN_SEPARATION=1 in the environment turns it on for the capture tools.
var separate_skin: bool = OS.get_environment("SKIN_SEPARATION") == "1"
var ragdolls: Array[RagdollBodies] = []  # the original's simulated bodies, [a, b]
var _mat_a: MatContact
var _mat_b: MatContact
var _mat_display_lift: float = 0.0
## The lift moves this much a tick at most: taken whole, it threw the pair 3-4 cm up or down
## in one tick whenever the deeper body changed between lying and not (back mount: jumps of
## 23-33 mm, tools/measure_pose_smoothness.gd, 13/12/2026).
const MAT_LIFT_STEP_M: float = 0.0015
var _mat_lift_before: float = 0.0
var _mat_lift_running: bool = false
var turtle_side: TurtleSide = TurtleSide.new()
var ground: UfcGround = UfcGround.new()  # the ground clips of UFC (mobile, 2014)
## The way out of a staged hold while the pair walks it, before the clip that ends the hold.
var hold_exit: HoldExit
## The animations the player has on the pad (the CPU keeps every route of the game).
var loadout: MoveLoadout = MoveLoadout.new()
## Solo first half of the standing shot and the kani basami (StandingEntry).
var standing_entry: StandingEntry = StandingEntry.new()
var _entry_route: Dictionary = {}
## Frames the measure of the running standing entry adds to the block window.
var pending_range_frames: int = 0
## Frames left to decide a sprawl already pressed (TransitionDefense.press).
var sprawl_wait: int = 0
## R2 and RS against Red's moves.
var block_press: BlockPress = BlockPress.new()
var range_letters: RangeLetters
var clinch_walk: ClinchWalk = ClinchWalk.new()
## Second paired clip of the transition in progress and the clip it follows.
var _chain_clip: String = ""
var _chain_after: String = ""
var _entry_blue_track: String = "A"
## Track ("A"/"B") Blue plays in the current idle; "B" after pulling guard.
var blue_track: String = "A"
var _clip_track: String = "A"
var _pending_track: String = "A"
var practice_start: int = 0
var practice: bool = false
## A training roll of the career (DojoSession): the bout runs by its rules with nobody
## around it, no referee, crowd, corners nor ceremony.
var training: bool = false
var coach: PracticeCoach
var opponent: OpponentDriver
## Who started the running transition / the current submission hold.
var transition_by_red: bool = false
var submission_by_red: bool = false
var transition_serial: int = 0
## RouteTags tag and start state of the running transition (AGENTS.md).
var pending_tag: String = ""
var pending_from: String = ""
## Canonical clip, its end side and the attacker's idle track (TransitionDefense).
var pending_route: Dictionary = {}
## Blend into the next idle: longer after a route that ends off it (OriginalRoutes.blend_sec).
var settle_sec: float = TRANSITION_BLEND_SEC
## What each fighter did this bout (BoutStats; career trait progress).
var bout_stats: BoutStats = BoutStats.new()
## 1 once that fighter was behind on the IBJJF scoreboard (CLUTCH comebacks).
var trailed: PackedInt32Array = PackedInt32Array([0, 0])
## Seconds the current idle position has lasted (IBJJF out-of-bounds restarts).
var state_seconds: float = 0.0


func _ready() -> void:
	if DisplayServer.window_get_mode() != DisplayServer.WINDOW_MODE_FULLSCREEN:
		DisplayServer.window_set_mode(DisplayServer.WINDOW_MODE_FULLSCREEN)
	EventVenue.install(self, event_rules())  # bowl (UFC BJJ) or IBJJF hall, under the mat called
	grapple_anchor = Node3D.new()
	grapple_anchor.name = "GrappleAnchor"
	add_child(grapple_anchor)
	camera_space = Node3D.new()
	grapple_anchor.add_child(camera_space)
	ArenaSetup.build_fighters(self)
	_mat_a = MatContact.new(fighter_a)
	_mat_b = MatContact.new(fighter_b)
	ContactShade.install(self, fighter_a)
	ContactShade.install(self, fighter_b)
	fill_stamina()
	StaminaErosion.preload_catalog()  # no JSON parse on the first transition
	ArenaHud.install(self)
	state_machine.current_state = "NEUTRAL"
	active_clip = "AA000_00"
	fighter_a.crossfade_to("AA000_00_A", true, 0.0)
	fighter_b.crossfade_to("AA000_00_B", true, 0.0)
	fighter_a.advance_pose(0.0)
	fighter_b.advance_pose(0.0)
	_clamp_fighters_above_tatame()
	_setup_camera()
	_install_bout_flow()


func fill_stamina() -> void:
	## Fresh two-tier pools; the blue fighter may start below full (career fatigue).
	## The weight edge moves the ratings once per bout, before the pools are sized.
	if not _weight_edge_applied:
		_weight_edge_applied = true
		WeightEdge.apply(attributes_a, weight_kg_a, weight_kg_b)
		WeightEdge.apply(attributes_b, weight_kg_b, weight_kg_a)
	state_machine.stamina_a = StaminaPool.new(attributes_a.stamina_capacity())
	state_machine.stamina_b = StaminaPool.new(attributes_b.stamina_capacity())
	state_machine.stamina_a.start_at_ceiling(starting_ceiling)
	state_machine.stamina_b.start_at_ceiling(opponent_ceiling)
	state_machine.stamina_a.drain_scale = WeightEdge.stamina_scale(weight_kg_a, weight_kg_b)
	state_machine.stamina_b.drain_scale = WeightEdge.stamina_scale(weight_kg_b, weight_kg_a)
	fighter_a.reset_sweat()
	fighter_b.reset_sweat()


func _setup_camera() -> void:
	fight_camera = $Camera3D as GrapplingCamera
	fight_camera.setup(fighter_a, fighter_b)
	fight_camera.original_shots = OriginalCameraShots.load_default()
	fight_camera.clip_space = camera_space
	BroadcastFocus.install(fight_camera)


func _install_bout_flow() -> void:
	if training:
		MatchPresence.sounds(self)
	elif not practice:
		MatchPresence.install(self)
		ceremony = BoutCeremony.create(self)  # after the referee (AGENTS.md)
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
		ArenaHud.refresh(self)
	else:
		ArenaBoutFlow.ring_round(self, FightSfx.ROUND_START_CUE)


func event_rules() -> BoutRules:
	## The ruleset with this bout's event name and poster (career events).
	var rules: BoutRules = BoutRules.named(ruleset)
	if not event_title.is_empty():
		rules.event_title = event_title
	if not mat_label.is_empty():
		rules.mat_label = mat_label
	if not event_art.is_empty():
		rules.event_art = event_art
	return rules


func _physics_process(delta: float) -> void:
	if bout != null and bout.adcc != null and bout.adcc.stoppage_left > 0.0:
		bout.adcc.stoppage_left = maxf(0.0, bout.adcc.stoppage_left - delta)
		ArenaHud.refresh(self)
		return
	frame_counter += 1
	if fighter_a.mode == FighterRig.Mode.WALK:  # on his way to the mat (BoutWalkIn)
		fighter_b.advance_pose(delta)
		return
	var in_intro: bool = intro != null and intro.active()
	if not in_intro and not bout_finished and not interval and frame_counter % 12 == 0:
		fighter_a.update_sweat(state_machine.stamina_a)
		fighter_b.update_sweat(state_machine.stamina_b)
	if is_transitioning:
		_count_frame()
	else:
		state_seconds += delta
	if standing_entry.active() and standing_entry.advance():
		_finish_standing_entry()
	if not in_intro:
		ArenaControls.poll(self, delta)
	if opponent_ai and not interval and not in_intro:
		opponent.tick(delta)
	grapple_anchor.position.y -= _mat_display_lift
	_mat_display_lift = 0.0
	skin_separation.restore()
	RagdollBodies.restore_all(ragdolls)
	limb_contact.restore()
	fighter_b.advance_pose(delta)
	fighter_a.advance_pose(delta)
	_separate_bodies()
	_clamp_fighters_above_tatame()
	# As the original (0x82ca64b0): the ragdoll chases the clip's pose and the
	# skeleton shows the ragdoll; no grip IK before it (LimbDepenetration).
	# Engaged pairs only: apart, the original's single cylinder
	# (FighterSeparation) is what keeps them from crossing.
	RagdollBodies.set_twist([fighter_a, fighter_b], false)
	var apart: bool = ceremony != null and ceremony.fighters_apart()
	var engaged: bool = (state_machine.current_state != "NEUTRAL" or is_transitioning) and not apart
	if not engaged or limb_contact.before_ragdoll:
		limb_contact.apply(fighter_a, fighter_b, delta)
	var simulated: bool = engaged and ground.needs_ragdoll(active_clip)
	if simulated:
		RagdollBodies.step_fighters(self, ragdolls, fighter_a, fighter_b, delta, transition_serial)
	RagdollBodies.set_twist([fighter_a, fighter_b], true, simulated)
	if engaged:
		if separate_skin:
			skin_separation.apply(fighter_a, fighter_b, not is_transitioning)
		# Collider shape differs from cloth and skin; align the displayed pair
		# once, without feeding the correction back into the rigid-body target.
		var wanted_lift: float = MatContact.pair_lift(_mat_a, _mat_b)
		_mat_display_lift = move_toward(_mat_lift_before, wanted_lift, MAT_LIFT_STEP_M) if _mat_lift_running else wanted_lift
		grapple_anchor.position.y += _mat_display_lift
	_mat_lift_before = _mat_display_lift
	_mat_lift_running = engaged
	if not in_intro:
		_advance_submission(delta)
		fight_camera.shot_family = OriginalCameraShots.family_of(
			idle_clip(BejjMoves.like(state_machine.current_state))
		)
		fight_camera.finish_clip = (
			SubmissionFinish.clip_for_state(state_machine.current_state)
			if bout_finished and finish_method == "submission" and ground.hold == null
			else ""  # the authored finish camera fits the original's tap, not the bank's
		)
		fight_camera.advance(delta, state_machine.current_state, is_transitioning, bout_finished)
	var exerting: bool = is_transitioning or submission_minigame.active or bout_finished
	var contact: bool = state_machine.current_state != "NEUTRAL" and not interval
	state_machine.stamina_a.regenerate(
		delta, GrapplingEffort.regeneration_rate(attributes_a, exerting, contact)
	)
	state_machine.stamina_b.regenerate(
		delta, GrapplingEffort.regeneration_rate(attributes_b, exerting, contact)
	)
	if bout != null and not in_intro and not practice:
		bout.advance(delta)
		ArenaBoutFlow.update_clutch(self)
		ArenaBoutFlow.track_penalties(self)
		if bout.phase not in [BoutDirector.Phase.REST, BoutDirector.Phase.CHAMPIONSHIP_REST, BoutDirector.Phase.OVER]:
			bout_stats.clock(delta * bout.rules.clock_scale)
		ArenaBoutFlow.check_area_exit(self)
	ArenaHud.refresh(self)


func _count_frame() -> void:
	## The frames of the move, not of the clock: slowed down, its block window lasts as much longer
	## (the reversal lesson of Learn to Play).
	_frame_part += Engine.time_scale
	transition_frames += int(_frame_part)
	_frame_part -= int(_frame_part)


func _separate_bodies() -> void:
	## Detailed YCX hull (42 spheres): no body passing through the other.
	if ceremony != null and ceremony.plays_scene():
		return  # the scene places them
	var standing: bool = (
		(state_machine.current_state == "NEUTRAL" and not is_transitioning)
		or (ceremony != null and ceremony.fighters_apart())
	)
	var after_bout: bool = ceremony != null and ceremony.fighters_apart()
	FighterSeparation.resolve(
		fighter_a, fighter_b, standing, POST_BOUT_SEPARATION_STEP_M if after_bout else INF
	)


func _clamp_fighters_above_tatame() -> void:
	var apart: bool = (
		(state_machine.current_state == "NEUTRAL" and not is_transitioning)
		or (ceremony != null and ceremony.fighters_apart())
	)
	if ceremony == null or not ceremony.plays_scene():
		CageContact.constrain(fighter_a, fighter_b, grapple_anchor, apart)
	fighter_a.position.y = 0.0
	fighter_b.position.y = 0.0
	var lift_a: float = _mat_a.lift()
	var lift_b: float = _mat_b.lift()
	# Paired clips keep their relative height; free fighters each need foot contact.
	grapple_anchor.position.y += lift_a if apart else MatContact.pair_lift(_mat_a, _mat_b)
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
	clip_base: String, looped: bool, backwards: bool = false, blue: String = "A",
	blend: float = TRANSITION_BLEND_SEC
) -> void:
	## blue: which paired track Fighter A (Blue) plays; Red always plays the other.
	MirrorBaker.ensure([fighter_a, fighter_b], clip_base)
	var old_a: Array[Transform3D] = fighter_a.snapshot_world_pose()
	var old_b: Array[Transform3D] = fighter_b.snapshot_world_pose()
	active_clip = clip_base
	_clip_track = blue
	camera_space.transform = Transform3D.IDENTITY
	_compute_aligned_anchor(clip_base, looped, backwards)
	fighter_a.crossfade_to(clip_base + "_" + blue, looped, 0.0, backwards)
	fighter_b.crossfade_to(clip_base + "_" + _other_track(blue), looped, 0.0, backwards)
	fighter_a.blend_from_world(old_a, blend)
	fighter_b.blend_from_world(old_b, blend)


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


func trigger_red_action(slot: String) -> void:
	## CPU entry point: same routes, costs and checks as the player, red's role.
	_trigger_action(slot, true)


func _trigger_action(slot: String, by_red: bool = false) -> void:
	ArenaActions.trigger(self, slot, by_red)


func _begin_contest(
	by_red: bool, kind: String = RouteTags.SUB_ARM, carry: float = 0.0, origin: String = ""
) -> void:
	ArenaActions.begin_contest(self, by_red, kind, carry, origin)


func _advance_submission(delta: float) -> void:
	ArenaActions.advance_submission(self, delta)


func _finish_standing_entry() -> void:
	ArenaActions.finish_standing_entry(self)


func actor_track(by_red: bool) -> String:
	## The idle track the acting fighter plays now (A = top on the ground).
	if state_machine.current_state == "NEUTRAL":
		return "A"
	return _other_track(blue_track) if by_red else blue_track


func routes_for(state: String) -> Dictionary:
	## The player's moves in his role there, each command with the animation he has on it.
	return loadout.routes(state, blue_track, ruleset)


func routes_for_red(state: String) -> Dictionary:
	## Red plays the other track; standing is symmetric, so Red reuses NEUTRAL's A moves.
	var track: String = "A" if state == "NEUTRAL" else _other_track(blue_track)
	var table: Dictionary = _routes_for_track(state, track, ruleset)
	return BejjMoves.with_rival_moves(table, state, track, ruleset)


static func _routes_for_track(state: String, track: String, event: String = "") -> Dictionary:
	var curated: Dictionary = (
		(BOTTOM_TRANSITIONS if track == "B" else STATE_TRANSITIONS).get(state, {}) as Dictionary
	)
	return OriginalRoutes.merge(curated, state, track, event)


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
	if hold_exit != null:
		hold_exit.next(self)
		return
	if is_transitioning and pending_state != "":
		if ArenaActions.play_chained_finish(self):
			return
		var target: String = pending_state
		if pending_tag != "":
			bout_stats.completed(1 if transition_by_red else 0, pending_tag, pending_from)
		var link_ready: bool = ArenaControls.can_link(self)
		if opponent_ai and opponent != null:
			opponent.settled_tag = pending_slot if pending_slot == TransitionDefense.REVERSAL_SLOT else pending_tag
		pending_state = ""
		pending_slot = ""
		pending_tag = ""
		blue_track = _pending_track
		_enter_idle_state(target, link_ready)
	elif clinch_walk.stepping:
		ArenaControls.finish_clinch_step(self)


func _enter_idle_state(new_state: String, link_ready: bool = false) -> void:
	if new_state != state_machine.current_state:
		state_seconds = 0.0
	hold_exit = null
	is_transitioning = false
	transition_frames = 0
	clinch_walk.stepping = false
	standing_entry.cancel()
	state_machine.current_state = new_state
	turtle_side.settle(new_state)
	ground.settle(new_state)
	if new_state == "NEUTRAL":
		# AA000_00 places Fighter B exactly 1.0 m ahead; footwork offsets start from there.
		stand_dist_m = 1.0
		# Standing is symmetric and the footwork expects Blue on track A, Red on
		# B (StandingLocomotion turns Red by 180 deg). A Red standing attack plays
		# Red on A; when it came back to standing with the tracks still swapped
		# (leg lock escape KJ030, single leg release EL700), the footwork turned
		# Red's back to Blue before his next attack (operator 30/11/2026).
		blue_track = "A"
	bout_stats.settled(new_state, blue_track)
	follow_up_ready = link_ready
	if link_ready:
		return
	follow_up = null
	var game_idle: String = turtle_side.idle_for(new_state, idle_clip(new_state, "AA000_00"))
	var idle_base: String = ground.idle(game_idle)
	_play_paired_aligned(idle_base, true, false, ground.blue_plays(blue_track), settle_sec)
	camera_space.transform = UfcGround.camera_space(game_idle, idle_base)
	settle_sec = TRANSITION_BLEND_SEC


# Public entry points other scenes call (BoutDirector, BoutIntro, PauseMenu,
# OpponentDriver, AdccAreaExit); the work lives in the split modules.
func restart_bout() -> void:
	ArenaBoutFlow.restart_bout(self)


func reset_bout() -> void:
	ArenaBoutFlow.reset_bout(self)


func start_bout_after_intro() -> void:
	ArenaBoutFlow.start_bout_after_intro(self)


func begin_interval() -> void:
	ArenaBoutFlow.begin_interval(self)


func start_round() -> void:
	ArenaBoutFlow.start_round(self)


func end_by_decision(winner: int, kind: String) -> void:
	ArenaBoutFlow.end_by_decision(self, winner, kind)


func restart_in_center(keep_position: bool) -> void:
	ArenaBoutFlow.restart_in_center(self, keep_position)


func defense_window_open() -> bool:
	return TransitionDefense.window_open(self)


func entry_in_range(slot: String, entry: Dictionary) -> bool:
	return ArenaControls.entry_in_range(self, slot, entry)
