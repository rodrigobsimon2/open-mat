class_name TitlePoster
extends Control
## The call for a UFC BJJ title bout (operator 30/12/2026, with the poster of UFC BJJ 13:
## "Gere chamadas como essa para quando disputarmos o cinturão do UFC BJJ"): the champion
## in front of the challenger, waist up in the event's uniform, over white paper with red
## stripes and the bowl in red at the foot. Both are the fighters of the bout, rendered
## live. The colours are the printed object's own, as in MagazineCover (DESIGN.md).
## Example: add_child(TitlePoster.create(TitlePoster.facts(session, event), session.profile, 800.0))

const BASE: Vector2 = Vector2(900.0, 1080.0)
const PRINT_PAPER: Color = Color("#eceded")
const PRINT_FOLD: Color = Color("#d9dbdc")
const PRINT_BLACK: Color = Color("#111214")
const PRINT_RED: Color = Color("#d2121a")
const PRINT_WHITE: Color = Color("#ffffff")
const HORIZON: float = 484.0
const LEFT: float = 76.0
const NAME_PX: int = 124
const NAME_WIDTH: float = 640.0
const SLANT: float = 0.2
const BOWL_PHOTO: String = "res://assets/presentation/venues/ufc_bjj_bowl.jpg"
const LOGO: String = "res://assets/presentation/ufc-bjj-logo-on-light.png"
## The stage, in metres: the champion stands closer to the camera and to the left.
const CHAMPION_AT: Vector3 = Vector3(-0.17, 0.0, 0.24)
const CHALLENGER_AT: Vector3 = Vector3(0.2, 0.0, -0.16)
const LENS_FOV: float = 13.5
const LENS_DISTANCE_M: float = 6.0
## The lens aims this far below the taller head.
const LENS_DROP_M: float = 0.31
const SETTLE_FRAMES: int = 3
## Beside white paper the preview's light bleaches a fair skin.
const EXPOSURE: float = 0.72

var data: Dictionary = {}
var profile: CafProfile
var canvas: Control
var stage: SubViewport
var rigs: Array[FighterRig] = []
var _camera: Camera3D
var _frames: int = 0


static func facts(session: CareerSession, event: CareerCalendar.CareerEvent) -> Dictionary:
	## What the poster says: {"champion", "challenger": {"name", "own", "id", "kg"}, "division",
	## "number", "date", "city"}. The rival is who the card seats (CareerUfcBjj.opponent).
	var kg: float = session.profile.weight_lbs * CafProfile.LBS_TO_KG
	var seated: CareerTournament.Entrant = session.cup.next_opponent() if session.cup != null and session.event_id == event.id else null
	var row: Dictionary = {"name": seated.name, "id": seated.roster_id, "weight_kg": seated.weight_kg} if seated != null else CareerUfcBjj.opponent(session.state, kg, session.overall())
	var own: Dictionary = {"name": session.athlete_name(), "own": true, "id": "", "kg": kg}
	var rival: Dictionary = {"name": str(row.get("name", "")), "own": false, "id": str(row.get("id", "")), "kg": float(row.get("weight_kg", kg))}
	var defends: bool = CareerUfcBjj.belt(session.state, CareerUfcBjj.division_for(kg)) == CareerUfcBjj.PLAYER
	return {
		"champion": own if defends else rival, "challenger": rival if defends else own,
		"division": CareerUfcBjj.division_for(kg), "number": event.name.get_slice(" ", event.name.get_slice_count(" ") - 1),
		"date": date_line(event), "city": event.city,
	}


static func date_line(event: CareerCalendar.CareerEvent) -> String:
	## Example: date_line(card of October) -> "OCT 27 SAT", in Portuguese "27 OUT SÁB"
	var day: int = CareerCalendarTab.day_of(event)
	return LocalText.message("{month} {day} {weekday}").format({
		"month": LocalText.message(CareerCalendar.month_name(event.month)), "day": day,
		"weekday": LocalText.message(CareerCalendarTab.WEEKDAYS[(day - 1) % CareerCalendarTab.WEEKDAYS.size()]),
	})


static func surname(full: String) -> String:
	## Example: surname("William Tackett") -> "TACKETT"
	var words: PackedStringArray = full.strip_edges().split(" ", false)
	return words[-1].to_upper() if not words.is_empty() else ""


static func create(poster: Dictionary, athlete: CafProfile, height: float) -> TitlePoster:
	var page: TitlePoster = TitlePoster.new()
	page.name = "TitlePoster"
	page.data = poster
	page.profile = athlete
	page.custom_minimum_size = BASE * (height / BASE.y)
	page.size = page.custom_minimum_size
	page.clip_contents = true
	page.mouse_filter = Control.MOUSE_FILTER_IGNORE
	page._build(height / BASE.y)
	return page


func _build(scale_by: float) -> void:
	canvas = Control.new()
	canvas.size = BASE
	canvas.scale = Vector2(scale_by, scale_by)
	canvas.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(canvas)
	_paper()
	_masthead()
	_stage()
	CareerFifa.gradient(canvas, Rect2(0.0, HORIZON, BASE.x, BASE.y - HORIZON), Color(PRINT_BLACK, 0.0), Color(PRINT_BLACK, 0.8), 180.0)
	CareerFifa.gradient(canvas, Rect2(0.0, HORIZON, BASE.x * 0.7, BASE.y - HORIZON), Color(PRINT_BLACK, 0.62), Color(PRINT_BLACK, 0.0), 90.0)
	_names()
	_foot()


func _paper() -> void:
	_block(Rect2(Vector2.ZERO, BASE), PRINT_PAPER)
	_shape([Vector2(0, 0), Vector2(330, 0), Vector2(180, 96), Vector2(0, 250)], PRINT_FOLD)
	_shape([Vector2(0, 0), Vector2(150, 0), Vector2(64, 70), Vector2(0, 120)], PRINT_PAPER.lightened(0.5))
	_stripes(Vector2(BASE.x, 0.0), HORIZON, PRINT_RED)
	_block(Rect2(0.0, HORIZON, BASE.x, BASE.y - HORIZON), PRINT_BLACK)
	var bowl: TextureRect = TextureRect.new()
	bowl.texture = CareerStyle.cached_texture(BOWL_PHOTO)
	bowl.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	bowl.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	bowl.modulate = PRINT_RED.lightened(0.15)
	bowl.mouse_filter = Control.MOUSE_FILTER_IGNORE
	CareerFifa.place(canvas, bowl, Vector2(430.0, 640.0), Vector2(470.0, 440.0))
	CareerFifa.gradient(canvas, Rect2(430.0, 640.0, 300.0, 440.0), PRINT_BLACK, Color(PRINT_BLACK, 0.0), 90.0)
	CareerFifa.gradient(canvas, Rect2(430.0, 640.0, 470.0, 200.0), PRINT_BLACK, Color(PRINT_BLACK, 0.0), 180.0)


func _stripes(corner: Vector2, foot: float, ink: Color) -> void:
	## Broken diagonal bars coming down from the top right corner.
	for band: int in 3:
		for step: int in 5:
			var at: Vector2 = Vector2(corner.x - 176.0 + band * 74.0 - step * 34.0 + band * 34.0, 30.0 + step * 96.0 + band * 22.0)
			var bar: PackedVector2Array = [at, at + Vector2(90, 56), at + Vector2(76, 98), at + Vector2(-14, 42)]
			if bar[2].y <= foot:
				_shape(bar, ink)


func _masthead() -> void:
	var row: HBoxContainer = CareerFifa.row(22)
	row.alignment = BoxContainer.ALIGNMENT_CENTER
	row.add_child(CareerStyle.logo(LOGO, Vector2(150.0, 106.0)))
	row.add_child(_print(str(data.get("number", "")), 116, PRINT_BLACK, true))
	CareerFifa.place(canvas, row, Vector2(0.0, 24.0), Vector2(BASE.x, 112.0))


func _names() -> void:
	var champion: String = surname(str((data["champion"] as Dictionary)["name"]))
	var challenger: String = surname(str((data["challenger"] as Dictionary)["name"]))
	var size_px: int = mini(_fitting(champion, NAME_WIDTH), _fitting(challenger, NAME_WIDTH - 70.0))
	var line: float = size_px * 0.86
	var top: float = 740.0 - 2.0 * line
	CareerFifa.place(canvas, _print(champion, size_px, PRINT_WHITE), Vector2(LEFT, top))
	var versus: Label = _print("VS", 44, PRINT_RED, true)
	CareerFifa.place(canvas, versus, Vector2(LEFT, top + line + size_px * 0.52))
	_block(Rect2(LEFT, top + line + size_px * 0.52 + 50.0, 42.0, 5.0), PRINT_RED)
	CareerFifa.place(canvas, _print(challenger, size_px, PRINT_WHITE), Vector2(LEFT + 58.0, top + line))
	var belt: String = LocalText.message("%s CHAMPIONSHIP") % LocalText.message(str(data.get("division", "")))
	CareerFifa.place(canvas, _print(belt, 42, PRINT_WHITE, true), Vector2(LEFT, 764.0))


func _foot() -> void:
	CareerFifa.place(canvas, _print(str(data.get("date", "")), 66, PRINT_WHITE), Vector2(LEFT, 900.0))
	var stream: HBoxContainer = CareerFifa.row(14)
	stream.add_child(_print(LocalText.message("LIVE ON"), 24, PRINT_WHITE))
	stream.add_child(CareerStyle.logo(str(CareerCatalog.STREAMS["ufc_fight_pass"]["logo"]), Vector2(108.0, 62.0)))
	CareerFifa.place(canvas, stream, Vector2(LEFT, 978.0), Vector2(0.0, 62.0))
	var place: VBoxContainer = CareerFifa.column(-4)
	for line: Array in [[LocalText.message("LIVE FROM"), 20], [str(data.get("city", "")), 34]]:
		var label: Label = _print(str(line[0]), int(line[1]), PRINT_WHITE, int(line[1]) == 20)
		label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
		place.add_child(label)
	CareerFifa.place(canvas, place, Vector2(BASE.x - 240.0, 972.0), Vector2(200.0, 0.0))


func _stage() -> void:
	## Without a profile (a save being read by a tool) the poster prints without people.
	if profile == null:
		return
	var holder: SubViewportContainer = SubViewportContainer.new()
	holder.stretch = true
	holder.mouse_filter = Control.MOUSE_FILTER_IGNORE
	CareerFifa.place(canvas, holder, Vector2.ZERO, BASE)
	stage = SubViewport.new()
	stage.own_world_3d = true
	stage.transparent_bg = true
	stage.msaa_3d = Viewport.MSAA_4X
	stage.render_target_update_mode = SubViewport.UPDATE_ALWAYS
	holder.add_child(stage)
	CafPreview.light(stage).tonemap_exposure = EXPOSURE
	_camera = Camera3D.new()
	_camera.fov = LENS_FOV
	stage.add_child(_camera)
	_stand(data["champion"], CHAMPION_AT, 0.1)
	_stand(data["challenger"], CHALLENGER_AT, -0.08)
	_aim()


func _stand(who: Dictionary, at: Vector3, turn: float) -> void:
	## One fighter as he will be in the bout: the athlete in blue, the rival in red.
	var rig: FighterRig = FighterRig.new()
	stage.add_child(rig)
	if bool(who["own"]):
		rig.setup(ArenaSetup.BLUE_COLOR, profile.character(), _uniform(profile.appearance(), false))
		profile.apply_to(rig)
	else:
		var body: Dictionary = RivalBody.of(str(who["name"]), float(who["kg"]), CareerRoster.look_for(str(who["id"])))
		var base: Dictionary = body.duplicate()
		base.erase("character")
		base.erase("height_cm")
		rig.setup(ArenaSetup.RED_COLOR, str(body["character"]), _uniform(base, true))
		RivalBody.apply(rig, body)
	MixamoMotion.install(rig)
	rig.play_clip(VenueStroll.IDLE_CLIP, true, 0.0)
	rig.position = at
	rig.rotation.y = turn
	rigs.append(rig)


static func _uniform(base: Dictionary, red: bool) -> Dictionary:
	return EventKits.dress(CafStandardUniform.appearance(base), CareerUfcBjj.TITLE_RULESET, red)


func _aim() -> void:
	var top: float = 0.0
	for rig: FighterRig in rigs:
		top = maxf(top, rig.get_head_world_position().y if rig.is_inside_tree() else 1.7)
	var aim: Vector3 = Vector3(0.0, top - LENS_DROP_M, 0.0)
	_camera.look_at_from_position(aim + Vector3(0.0, 0.0, LENS_DISTANCE_M), aim, Vector3.UP)


func _process(delta: float) -> void:
	## The picture is taken once, when the pose has settled (as MagazineCover).
	if stage == null or _frames > SETTLE_FRAMES:
		return
	_frames += 1
	for rig: FighterRig in rigs:
		rig.advance_pose(minf(delta, 1.0 / 30.0))
	_aim()
	if _frames > SETTLE_FRAMES:
		stage.render_target_update_mode = SubViewport.UPDATE_ONCE


func _block(rect: Rect2, ink: Color) -> void:
	var plate: ColorRect = ColorRect.new()
	plate.color = ink
	plate.mouse_filter = Control.MOUSE_FILTER_IGNORE
	CareerFifa.place(canvas, plate, rect.position, rect.size)


func _shape(points: PackedVector2Array, ink: Color) -> void:
	var shape: Polygon2D = Polygon2D.new()
	shape.polygon = points
	shape.color = ink
	shape.antialiased = true
	canvas.add_child(shape)


static func _fitting(text: String, width: float) -> int:
	## The largest type, up to NAME_PX, that keeps the name on one line.
	var wide: float = CareerFifa.title_font(800).get_string_size(text, HORIZONTAL_ALIGNMENT_LEFT, -1, NAME_PX).x
	return NAME_PX if wide <= width else int(NAME_PX * width / wide)


static func _print(text: String, size: int, ink: Color, slanted: bool = false) -> Label:
	var label: Label = CareerFifa.title(text, size, ink, 800, true)
	label.mouse_filter = Control.MOUSE_FILTER_IGNORE
	if slanted:
		var face: FontVariation = FontVariation.new()
		face.base_font = CareerFifa.title_font(800)
		face.variation_transform = Transform2D(Vector2(1.0, SLANT), Vector2(0.0, 1.0), Vector2.ZERO)
		label.add_theme_font_override("font", face)
	return label
