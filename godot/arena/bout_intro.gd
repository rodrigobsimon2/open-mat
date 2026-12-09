class_name BoutIntro
extends Node
## Pre-bout broadcast presentation (NBA 2K / UFC BJJ style) before Round 1 starts:
## 1. RED_CORNER: camera frames Red in his corner bowing to the mat with the
##    broadcast lower-third card (flag, name, corner, weight class);
## 2. BLUE_CORNER: camera frames Blue in his corner bowing with his card;
## 3. TALE_OF_THE_TAPE: the fighters shake hands at centre mat with the referee
##    performing the original JA400 bout-start gesture while the Tale of the Tape
##    matchup graphic is displayed.
## Bows, handshake and the corner wait are Mixamo clips (operator, 09/12/2026:
## "hoje só temos os fighting idles"); the bow is the greeting to step on the
## mat, then each fighter waits in Idle.
## Pressing Cross (✕) creates an immediate smooth cut to Round 1.
## Example: BoutIntro.create(arena)

enum Phase { IDLE, RED_CORNER, BLUE_CORNER, TALE_OF_THE_TAPE, DONE, ARENA_PAN, WALK_IN }

const PAN_SECONDS: float = 2.4
const CORNER_SECONDS: float = 2.8
const TAPE_SECONDS: float = 3.6
const FADE_SECONDS: float = 0.45
const BOW_CLIPS: PackedStringArray = ["MX_BOW_FORMAL", "MX_BOW_INFORMAL"]
const WAIT_CLIP: String = "MX_IDLE"
## Blue plays the first handshake, Red the second. Each steps 0.23 m in and
## reaches 0.43 m past his pelvis, so their right hands meet 1.5-2.1 s in
## when they start 1.3 m apart, face to face (measured on the CAF rig).
const HANDSHAKE_CLIPS: PackedStringArray = ["MX_SHAKE_HANDS_1", "MX_SHAKE_HANDS_2"]
const HANDSHAKE_OFFSET_M: float = 0.655
const CORNER_CAM_DIST_M: float = 2.35
const CORNER_CAM_HEIGHT_M: float = 1.32
const TAPE_CAM_DIST_M: float = 4.2
const TAPE_CAM_HEIGHT_M: float = 1.48

var arena: GrapplingArena
var phase: Phase = Phase.IDLE
## Walk from the warm-up area to the mat first (BoutWalkIn) where the venue
## has a walkway.
var walk_in: bool = true
var elapsed: float = 0.0
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()
var intro_camera: Camera3D
var layer: CanvasLayer
var fighter_card: Control
var card_panel: BroadcastPanel
var card_flag: TextureRect
var card_name: Label
var card_subtitle: Label
var tape_card: Control
var tape_header_label: Label
var tape_red_name: Label
var tape_blue_name: Label
var tape_red_flag: TextureRect
var tape_blue_flag: TextureRect
var tape_format_label: Label


static func create(owner_arena: GrapplingArena) -> BoutIntro:
	var intro: BoutIntro = BoutIntro.new()
	intro.name = "BoutIntro"
	intro.arena = owner_arena
	owner_arena.add_child(intro)
	return intro


func _ready() -> void:
	_rng.randomize()
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		if rig != null:
			MixamoMotion.install(rig)
	intro_camera = Camera3D.new()
	intro_camera.name = "IntroCamera"
	intro_camera.fov = 46.0
	add_child(intro_camera)
	CinematicLens.apply(intro_camera, TAPE_CAM_DIST_M)
	_build_hud()


func active() -> bool:
	return phase in [Phase.RED_CORNER, Phase.BLUE_CORNER, Phase.TALE_OF_THE_TAPE, Phase.ARENA_PAN, Phase.WALK_IN]


func begin() -> void:
	if arena == null or arena.fighter_a == null or arena.fighter_b == null:
		return
	if walk_in and _start_walk_in():
		return
	_present()


func _start_walk_in() -> bool:
	## Opponent and referee wait at their places while he walks to his corner.
	_enter(Phase.RED_CORNER)
	_pose_fighter(arena.fighter_b, -_blue_direction() * CornerTeam.REST_APOTHEM_M, _blue_direction(), WAIT_CLIP, true)
	layer.visible = false
	var corner: Vector2 = _blue_direction() * CornerTeam.REST_APOTHEM_M
	if BoutWalkIn.start(arena, corner, _present) == null:
		return false
	phase = Phase.WALK_IN
	return true


func _blue_direction() -> Vector2:
	var corners: CornerTeam = arena.get_node_or_null("Corners") as CornerTeam
	return corners.blue_direction if corners != null else Vector2(-1.0, 0.0)


func _present() -> void:
	layer.visible = true
	intro_camera.current = true
	if arena.bout.rules.is_adcc():
		phase = Phase.ARENA_PAN
		elapsed = 0.0
		fighter_card.hide()
		tape_card.hide()
		_pan_arena()
	else:
		_enter(Phase.RED_CORNER)


func finish() -> void:
	if not active():
		return
	phase = Phase.DONE
	elapsed = 0.0
	layer.visible = false
	if arena != null:
		if arena.fight_camera != null:
			arena.fight_camera.current = true
		arena.start_bout_after_intro()


func _unhandled_input(event: InputEvent) -> void:
	if not active() or phase == Phase.WALK_IN:
		return
	if event.is_action_pressed(&"ui_accept") or event.is_action_pressed(&"ui_cancel"):
		finish()
		get_viewport().set_input_as_handled()


func _physics_process(delta: float) -> void:
	if not active() or phase == Phase.WALK_IN:
		return
	elapsed += delta
	if phase == Phase.ARENA_PAN:
		_pan_arena()
		if elapsed >= PAN_SECONDS:
			_enter(Phase.RED_CORNER)
		return
	_update_card_fade()
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		_wait_when_done(rig)
	match phase:
		Phase.RED_CORNER:
			_orbit_corner_camera(false)
			if elapsed >= CORNER_SECONDS:
				_enter(Phase.BLUE_CORNER)
		Phase.BLUE_CORNER:
			_orbit_corner_camera(true)
			if elapsed >= CORNER_SECONDS:
				_enter(Phase.TALE_OF_THE_TAPE)
		Phase.TALE_OF_THE_TAPE:
			_orbit_tape_camera()
			if elapsed >= TAPE_SECONDS:
				finish()


static func _wait_when_done(rig: FighterRig) -> void:
	## A bow or the handshake flows into the Idle wait when it ends.
	var clip: String = rig.current_clip()
	if not (clip in BOW_CLIPS or clip in HANDSHAKE_CLIPS):
		return
	if rig.current_position() >= rig.anim_player.current_animation_length - 0.05:
		rig.play_clip(WAIT_CLIP, true, 0.4)


func _bow() -> String:
	return BOW_CLIPS[_rng.randi_range(0, BOW_CLIPS.size() - 1)]


func _pan_arena() -> void:
	var progress: float = smoothstep(0.0, 1.0, clampf(elapsed / PAN_SECONDS, 0.0, 1.0))
	if arena.bout.rules.venue == BoutRules.VENUE_ADCC_WORLDS:
		var offset: float = (2 - arena.bout.rules.mat_label.right(2).to_int()) * AdccWorldsVenue.PITCH
		intro_camera.fov = 64.0
		intro_camera.global_position = Vector3(19,16,32+offset).lerp(Vector3(9,8,19+offset),progress)
		intro_camera.look_at(Vector3(0,4,-14+offset))
		return
	intro_camera.fov = 72.0
	intro_camera.global_position = Vector3(20, 14.9, 42).lerp(Vector3(16, 12, 31), progress)
	intro_camera.look_at(Vector3(AdccArenaVenue.COLUMN_X, 0.0, -1.0))


func reset() -> void:
	phase = Phase.IDLE
	elapsed = 0.0
	if layer != null:
		layer.visible = false
	if arena != null and arena.fight_camera != null:
		arena.fight_camera.current = true


func _enter(next: Phase) -> void:
	phase = next
	elapsed = 0.0
	intro_camera.fov = 46.0
	arena.grapple_anchor.global_transform = Transform3D.IDENTITY
	var corners: CornerTeam = arena.get_node_or_null("Corners") as CornerTeam
	var blue_dir: Vector2 = corners.blue_direction if corners != null else Vector2(-1.0, 0.0)
	var blue_spot: Vector2 = blue_dir * CornerTeam.REST_APOTHEM_M
	var red_spot: Vector2 = -blue_dir * CornerTeam.REST_APOTHEM_M
	var referee: Referee = arena.get_node_or_null("Referee") as Referee
	if next == Phase.RED_CORNER:
		_pose_fighter(arena.fighter_b, red_spot, blue_dir, _bow(), false)
		_pose_fighter(arena.fighter_a, blue_spot, -blue_dir, WAIT_CLIP, true)
		if referee != null:
			referee.place(Vector2(0.0, -1.35), Vector2(0.0, 1.0))
		_show_fighter_card(true)
		_orbit_corner_camera(false)
	elif next == Phase.BLUE_CORNER:
		_pose_fighter(arena.fighter_b, red_spot, blue_dir, WAIT_CLIP, true)
		_pose_fighter(arena.fighter_a, blue_spot, -blue_dir, _bow(), false)
		_show_fighter_card(false)
		_orbit_corner_camera(true)
	elif next == Phase.TALE_OF_THE_TAPE:
		_pose_fighter(
			arena.fighter_a, blue_dir * HANDSHAKE_OFFSET_M, -blue_dir, HANDSHAKE_CLIPS[0], false
		)
		_pose_fighter(
			arena.fighter_b, -blue_dir * HANDSHAKE_OFFSET_M, blue_dir, HANDSHAKE_CLIPS[1], false
		)
		if referee != null:
			referee.begin_start_at(Vector2(0.0, -1.35), Vector2(0.0, 1.0))
		_show_tape_card()
		_orbit_tape_camera()
	arena._clamp_fighters_above_tatame()


static func _pose_fighter(
	rig: FighterRig, spot: Vector2, facing: Vector2, clip: String, looped: bool
) -> void:
	rig.global_transform = Transform3D(
		Basis(Vector3.UP, atan2(facing.x, facing.y)), Vector3(spot.x, 0.0, spot.y)
	)
	rig.crossfade_to(clip, looped, 0.0)
	rig.anim_player.seek(0.0, true)  # sample now: the bip of the last clip moved the spot
	rig.pose_blend.duration = 0.0
	rig.advance_pose(0.0)
	var bip: Vector3 = rig.get_bip_world_position()
	rig.global_position += Vector3(spot.x - bip.x, 0.0, spot.y - bip.z)


func _orbit_corner_camera(blue_side: bool) -> void:
	var rig: FighterRig = arena.fighter_a if blue_side else arena.fighter_b
	var focus: Vector3 = rig.get_pelvis_world_position() + Vector3(0.0, 0.32, 0.0)
	var forward: Vector3 = rig.global_basis.z.normalized()
	var side: Vector3 = rig.global_basis.x.normalized() * (0.45 if blue_side else -0.45)
	var drift: float = lerpf(-0.18, 0.18, clampf(elapsed / CORNER_SECONDS, 0.0, 1.0))
	var offset: Vector3 = (forward + side + rig.global_basis.x * drift).normalized()
	intro_camera.global_position = (
		focus + offset * CORNER_CAM_DIST_M + Vector3(0.0, CORNER_CAM_HEIGHT_M - focus.y, 0.0)
	)
	intro_camera.look_at(focus + Vector3(0.0, 0.12, 0.0))


func _orbit_tape_camera() -> void:
	var angle: float = lerpf(-0.14, 0.14, clampf(elapsed / TAPE_SECONDS, 0.0, 1.0))
	var dir: Vector3 = Vector3(sin(angle), 0.0, cos(angle))
	intro_camera.global_position = (dir * TAPE_CAM_DIST_M + Vector3(0.0, TAPE_CAM_HEIGHT_M, 0.0))
	intro_camera.look_at(Vector3(0.0, 1.15, 0.0))


func _update_card_fade() -> void:
	var duration: float = TAPE_SECONDS if phase == Phase.TALE_OF_THE_TAPE else CORNER_SECONDS
	var fade_in: float = smoothstep(0.0, 1.0, clampf(elapsed / FADE_SECONDS, 0.0, 1.0))
	var fade_out: float = smoothstep(
		0.0, 1.0, clampf((duration - elapsed) / FADE_SECONDS, 0.0, 1.0)
	)
	var alpha: float = minf(fade_in, fade_out)
	fighter_card.modulate.a = alpha
	tape_card.modulate.a = alpha


func _show_fighter_card(red_side: bool) -> void:
	fighter_card.visible = true
	tape_card.visible = false
	card_panel.stripe = BroadcastStyle.RED if red_side else BroadcastStyle.BLUE
	card_panel.shade = BroadcastStyle.RED_SHADE if red_side else BroadcastStyle.BLUE_SHADE
	card_panel.queue_redraw()
	var fighter_name: String = arena.red_name if red_side else arena.blue_name
	var country: String = arena.red_country if red_side else arena.blue_country
	var corner_title: String = "RED CORNER" if red_side else "BLUE CORNER"
	card_name.text = fighter_name.to_upper()
	card_flag.texture = BroadcastStyle.flag(country)
	card_subtitle.text = (
		LocalText.message("%s  ·  %s  ·  NO-GI SUBMISSION GRAPPLING") % [corner_title, LocalText.division(arena.weight_class)]
	)


func _show_tape_card() -> void:
	fighter_card.visible = false
	tape_card.visible = true
	var rules_title: String = arena.bout.rules.title.to_upper() if arena.bout != null else "UFC BJJ"
	tape_header_label.text = (
		LocalText.message("%s  ·  TALE OF THE TAPE  ·  %s") % [rules_title, LocalText.division(arena.weight_class)]
	)
	tape_red_name.text = arena.red_name.to_upper()
	tape_blue_name.text = arena.blue_name.to_upper()
	tape_red_flag.texture = BroadcastStyle.flag(arena.red_country)
	tape_blue_flag.texture = BroadcastStyle.flag(arena.blue_country)
	if arena.bout.rules.is_adcc():
		var minutes: int = int(arena.bout.rules.round_seconds) / 60
		tape_format_label.text = LocalText.message("%d:00 REGULATION  ·  UP TO %d × %d:00 OT") % [minutes, arena.bout.rules.max_overtimes, minutes / 2]
		return
	var rounds_count: int = arena.bout.rules.rounds if arena.bout != null else 3
	tape_format_label.text = (
		LocalText.message("%d ROUNDS × 5:00  ·  10-POINT MUST  ·  SUBMISSION FINISH") % rounds_count
	)


func _build_hud() -> void:
	layer = CanvasLayer.new()
	layer.name = "BoutIntroHud"
	layer.layer = 6
	layer.visible = false
	add_child(layer)
	_build_fighter_card()
	_build_tape_card()
	var skip: RichTextLabel = PadGlyphs.rich(
		"✕  SKIP PRESENTATION", 17, Color(0.82, 0.84, 0.88), BroadcastStyle.font(true)
	)
	skip.position = Vector2(1580.0, 1020.0)
	skip.size = Vector2(280.0, 32.0)
	layer.add_child(skip)


func _build_fighter_card() -> void:
	fighter_card = Control.new()
	fighter_card.name = "FighterIntroCard"
	fighter_card.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	layer.add_child(fighter_card)
	card_panel = BroadcastPanel.new()
	card_panel.stripe = BroadcastStyle.RED
	card_panel.shade = BroadcastStyle.RED_SHADE
	card_panel.position = Vector2(120.0, 820.0)
	card_panel.size = Vector2(760.0, 118.0)
	fighter_card.add_child(card_panel)
	card_flag = TextureRect.new()
	card_flag.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	card_flag.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	card_flag.position = Vector2(36.0, 24.0)
	card_flag.size = Vector2(54.0, 38.0)
	card_panel.add_child(card_flag)
	card_name = BroadcastStyle.label("", 40, Color.WHITE, true)
	card_name.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	card_name.position = Vector2(108.0, 14.0)
	card_name.size = Vector2(620.0, 52.0)
	card_panel.add_child(card_name)
	card_subtitle = BroadcastStyle.label("", 20, Color(0.84, 0.86, 0.90), true)
	card_subtitle.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	card_subtitle.position = Vector2(36.0, 70.0)
	card_subtitle.size = Vector2(690.0, 34.0)
	card_panel.add_child(card_subtitle)


func _build_tape_card() -> void:
	tape_card = Control.new()
	tape_card.name = "TaleOfTheTapeCard"
	tape_card.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	layer.add_child(tape_card)
	var width: float = 1160.0
	var left: float = (1920.0 - width) * 0.5
	var header: BroadcastPanel = BroadcastPanel.new()
	header.stripe = BroadcastStyle.RED
	header.shade = BroadcastStyle.RED_SHADE
	header.position = Vector2(left, 720.0)
	header.size = Vector2(width, 48.0)
	tape_card.add_child(header)
	tape_header_label = BroadcastStyle.label("", 22, Color.WHITE, true)
	tape_header_label.size = header.size
	header.add_child(tape_header_label)
	var body: BroadcastPanel = BroadcastPanel.new()
	body.stripe = BroadcastStyle.BLUE
	body.shade = BroadcastStyle.BLUE_SHADE
	body.stripe_left = false
	body.position = Vector2(left, 774.0)
	body.size = Vector2(width, 136.0)
	tape_card.add_child(body)
	_populate_tape_body(body, width)


func _populate_tape_body(body: BroadcastPanel, width: float) -> void:
	tape_red_flag = _flag_rect(Vector2(38.0, 30.0))
	body.add_child(tape_red_flag)
	tape_red_name = BroadcastStyle.label("", 34, Color.WHITE, true)
	tape_red_name.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	tape_red_name.position = Vector2(102.0, 18.0)
	tape_red_name.size = Vector2(400.0, 52.0)
	body.add_child(tape_red_name)
	var vs_label: Label = BroadcastStyle.label("VS", 32, BroadcastStyle.RED, true)
	vs_label.position = Vector2(width * 0.5 - 50.0, 18.0)
	vs_label.size = Vector2(100.0, 52.0)
	body.add_child(vs_label)
	tape_blue_name = BroadcastStyle.label("", 34, Color.WHITE, true)
	tape_blue_name.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	tape_blue_name.position = Vector2(width - 502.0, 18.0)
	tape_blue_name.size = Vector2(400.0, 52.0)
	body.add_child(tape_blue_name)
	tape_blue_flag = _flag_rect(Vector2(width - 86.0, 30.0))
	body.add_child(tape_blue_flag)
	tape_format_label = BroadcastStyle.label("", 20, Color(0.84, 0.86, 0.90), true)
	tape_format_label.position = Vector2(0.0, 82.0)
	tape_format_label.size = Vector2(width, 36.0)
	body.add_child(tape_format_label)


static func _flag_rect(pos: Vector2) -> TextureRect:
	var rect: TextureRect = TextureRect.new()
	rect.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	rect.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	rect.position = pos
	rect.size = Vector2(48.0, 32.0)
	return rect
