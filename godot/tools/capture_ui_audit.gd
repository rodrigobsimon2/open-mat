extends SceneTree
## Render real menu and HUD states without starting a playable bout.
## Usage: godot --headless --path godot -s tools/capture_ui_audit.gd -- /tmp/audit pt_BR [--png] [--only=title,caf]
## --only limits the run to some groups (title, caf, career, arena, practice).

const Snapshot: Script = preload("res://tools/ui_snapshot.gd")
const TITLE: PackedScene = preload("res://arena/title_presentation.tscn")
const ARENA: PackedScene = preload("res://arena/grappling_arena.tscn")
const AUDIT_SAVE: String = "user://ui-audit/career.json"
const AUDIT_FIGHTER: String = "user://ui-audit/fighter.json"

var output: String
var locale: String
var surfaces: int = 0
var failed: bool = false
var include_png: bool = false
var only: PackedStringArray = []


func _initialize() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	for flag: String in args.duplicate():
		if flag.begins_with("--only="):
			only = flag.trim_prefix("--only=").split(",")
			args.remove_at(args.find(flag))
	include_png = args.size() == 3 and args[2] == "--png"
	if args.size() != 2 and not include_png:
		push_error("Expected an output directory and a locale, e.g. /tmp/ui-audit pt_BR [--png]")
		quit(2)
		return
	output = args[0].path_join(args[1])
	locale = args[1]
	if DirAccess.make_dir_recursive_absolute(output) != OK:
		quit(2)
		return
	if include_png and DisplayServer.get_name() == "headless":
		push_error("--png requires an offscreen display such as Xvfb")
		quit(2)
		return
	root.size = Vector2i(1920, 1080)
	if include_png:
		root.disable_3d = true
	TranslationServer.set_locale(locale)
	GamePreferences.metric = locale == "pt_BR"
	if _wants("title"):
		await _title()
	if _wants("caf"):
		await _caf()
	if _wants("career"):
		await _career()
	if _wants("arena"):
		for ruleset: String in ["ufc_bjj", "ibjjf_open", "ufc_bjj_opens", "adcc_open", "adcc_worlds"]:
			await _arena(ruleset)
	if _wants("practice"):
		await _practice()
	print("UI snapshot %s: %d surfaces" % [locale, surfaces])
	quit(1 if failed else 0)


func _wants(group: String) -> bool:
	return only.is_empty() or group in only


func _save(surface: Node, id: String) -> void:
	await process_frame
	await process_frame
	var shot: Dictionary = Snapshot.capture(surface, id)
	shot["locale"] = locale
	if shot["nodes"].is_empty():
		push_error("No visible UI in %s" % id)
		failed = true
		return
	var file: FileAccess = FileAccess.open(output.path_join(id + ".json"), FileAccess.WRITE)
	if file == null:
		push_error("Cannot write %s" % id)
		failed = true
		return
	file.store_string(JSON.stringify(shot))
	if include_png:
		await _save_frame(id)
	surfaces += 1


func _save_frame(id: String) -> void:
	for child: Node in root.find_children("*", "SubViewport", true, false):
		(child as SubViewport).disable_3d = true
	await RenderingServer.frame_post_draw
	var image: Image = root.get_texture().get_image()
	if image.save_png(output.path_join(id + ".png")) != OK:
		push_error("Cannot save offscreen UI frame for %s" % id)
		failed = true


func _title() -> void:
	var title: TitlePresentation = TITLE.instantiate()
	root.add_child(title)
	title.set_process(false)
	title._process(0.9)
	await _save(title, "title-notice")
	title._enter_phase(TitlePresentation.Phase.STUDIO_LOGO)
	title._process(1.3)
	await _save(title, "title-studio")
	title._enter_phase(TitlePresentation.Phase.PRESS_START)
	title._process(0.8)
	await _save(title, "title-cover")
	title._enter_phase(TitlePresentation.Phase.MAIN_MENU)
	title._process(0.8)
	await _save(title, "main-menu")
	title.open_options()
	await _save(title.options_panel, "options")
	title._close_options()
	title.free()


func _caf() -> void:
	var fighter: CreateAFighter = CreateAFighter.new()
	fighter.profile = CafProfile.new()
	fighter.profile_path = AUDIT_FIGHTER
	root.add_child(fighter)
	await _save(fighter, "caf-index")
	for index: int in range(CafEditRows.CATEGORIES.size() - 1):
		fighter.open_category(index)
		await _save(fighter, "caf-category-%d" % index)
		fighter.back()
	fighter.open_category(0)
	fighter.open_keyboard()
	await _save(fighter, "caf-keyboard")
	fighter.free()
	var build: CreateAFighter = CreateAFighter.new()
	build.profile = CafProfile.new()
	build.build_setup = true
	root.add_child(build)
	await _save(build, "career-fighter-build")
	build.free()


func _career() -> void:
	var entry: CareerEntry = CareerEntry.new()
	entry.save_path = AUDIT_SAVE
	entry.profile_path = AUDIT_FIGHTER
	root.add_child(entry)
	await _save(entry, "career-entry")
	entry.show_origin()
	await _save(entry, "career-origin-gym")
	entry.free()
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = AUDIT_SAVE
	session.profile_path = AUDIT_FIGHTER
	session.state.cash = 10000
	var hub: CareerHub = CareerHub.create(session)
	root.add_child(hub)
	for index: int in range(CareerHeader.TABS.size()):
		hub.switch_tab(index)
		var id: String = "career-" + str(CareerHeader.TABS[index]).to_lower().replace(" ", "-")
		await _save(hub, id)
		var ranking: CareerRankingTab = hub.tabs[hub.active_tab] as CareerRankingTab
		if ranking != null:  # FloGrappling's nominees, the fourth table
			session.state.month = 12
			for board: int in range(CareerRankingTab.AWARD_BOARD, CareerRankingTab.BOARDS.size()):
				ranking.board = board
				ranking.refresh()
				await _save(hub, "career-nominees-%d" % (board - CareerRankingTab.AWARD_BOARD))
			session.state.month = 1
			ranking.board = 0
			ranking.refresh()
	await _office_article(hub)
	await _career_modals(hub)
	await _career_fight(hub)
	hub.free()


func _office_article(hub: CareerHub) -> void:
	## The messages: a conversation that waits for an answer, a magazine with a cover and news.
	var state: CareerState = hub.session.state
	state.post("flo_news", "Open Mat athlete takes gold at the Rio Open with three submissions in four bouts.", 140)
	CareerMedia.offer_cover(state, "IBJJF GRAND SLAM")
	CareerMedia.resolve_invite(state, str(state.invites[-1]["id"]), true)
	var renewal: Dictionary = CareerMedia.sponsor_offer(state, "kingz")
	renewal["id"] = "renewal_kingz_0"
	CareerMedia.add_invite(state, renewal)
	CareerMedia.add_invite(state, CareerMedia.seminar_invite(state))
	hub.switch_tab(CareerHeader.OFFICE_TAB)
	var office: CareerOfficeTab = hub.tabs[CareerHeader.OFFICE_TAB] as CareerOfficeTab
	await process_frame
	await _save(hub, "career-messages")
	office.open_sender = ""
	office._open(0, true)
	await _save(hub, "career-messages-typing")
	office.conversation.finish_typing()
	office._open(office._index_of("graciemag"), false)
	await _save(hub, "career-messages-cover")
	for cover: Dictionary in _sample_covers(state):
		await _modal(hub, CareerCoverModal.create(hub, cover), "career-cover-" + str(cover["outlet"]))


func _sample_covers(state: CareerState) -> Array[Dictionary]:
	var covers: Array[Dictionary] = []
	for outlet: String in CareerMedia.COVER_OUTLETS:
		covers.append(CareerMedia.cover_data(state, outlet, "IBJJF GRAND SLAM"))
	return covers

func _modal(hub: CareerHub, modal: CareerModal, id: String) -> void:
	hub.open_modal(modal)
	await _save(hub, id)
	hub.close_modal(modal)


func _career_modals(hub: CareerHub) -> void:
	var session: CareerSession = hub.session
	var event: CareerCalendar.CareerEvent = CareerCalendar.events_in(session.state.year, session.state.month)[0]
	hub.switch_tab(CareerHeader.TABS.find("CALENDAR"))
	await _modal(hub, CareerEntryModal.create(hub, event), "career-entry")
	hub.switch_tab(CareerHeader.TABS.find("TRAINING"))
	await _modal(hub, CareerActivityModal.create(hub, 0), "career-activity")
	await _modal(hub, CareerRatingsModal.create(hub), "career-ratings")
	await _modal(hub, CareerTraitsModal.create(hub), "career-traits")
	await _modal(hub, CareerGymModal.create(hub), "career-gym")
	hub.switch_tab(CareerHeader.OFFICE_TAB)
	await _modal(hub, CareerRecordModal.create(hub), "career-record-empty")
	session.state.bout_results = _sample_bouts()
	session.profile.wins = 9
	session.profile.losses = 3
	await _modal(hub, CareerRecordModal.create(hub), "career-record")
	session.state.bout_results = []
	session.profile.wins = 0
	session.profile.losses = 0
	await _modal(hub, CareerPartnersModal.create(hub), "career-partners-empty")
	CareerSponsorship.sign(session.state, CareerCatalog.sponsor("kingz"), 900)
	CareerSponsorship.sign(session.state, CareerCatalog.sponsor("gatorade"), 3000)
	session.state.active_contract = CareerMedia.FLO_OFFER.duplicate()
	hub.switch_tab(CareerHeader.OFFICE_TAB)
	await _modal(hub, CareerPartnersModal.create(hub), "career-partners")
	hub.switch_tab(CareerHeader.TABS.find("STORE"))
	await _modal(hub, CareerStoreModal.create(hub, CareerStore.items()[0]), "career-purchase")
	hub.switch_tab(CareerHeader.TABS.find("CENTRAL"))
	await _modal(hub, CareerMonthReport.create(hub, CareerWeek.month_forecast(session.state)), "career-month-report")
	await _modal(hub, CareerWeekSim.create(hub, CareerWeekSim.Snapshot.take(session), null), "career-week-sim")


func _sample_bouts() -> Array[Dictionary]:
	## A season of bouts for the fight record, newest first (sample data, only in this tool).
	var rows: Array = [
		["DEC 2026", "ADCC Open Miami", "ADCC", "Caio Brandt", true, "submission", 1, 9, 420, [2, 3, 1, 1, 4], [0, 1, 0, 0, 1]],
		["DEC 2026", "ADCC Open Miami", "ADCC", "Luke Farrow", true, "points", 0, 6, 0, [1, 2, 1, 0, 2], [1, 0, 1, 0, 1]],
		["NOV 2026", "Pan No-Gi", "IBJJF", "Tomas Reyes", false, "points", 2, 4, 180, [0, 1, 1, 0, 1], [2, 2, 0, 1, 2]],
		["NOV 2026", "Pan No-Gi", "IBJJF", "Ivo Marques", true, "submission", 0, 7, 0, [1, 1, 2, 1, 3], [0, 0, 1, 0, 0]],
		["NOV 2026", "Pan No-Gi", "IBJJF", "Dan Okafor", true, "decision", 0, 5, 0, [1, 0, 1, 0, 2], [1, 1, 0, 0, 1]],
		["OCT 2026", "UFC BJJ Opens Austin", "UFC BJJ", "Rafa Lins", false, "submission", 0, 2, -160, [0, 0, 0, 0, 1], [1, 2, 0, 1, 2]],
		["SEP 2026", "Rio Open", "IBJJF", "Kenji Sato", true, "submission", 1, 9, 300, [2, 2, 0, 1, 3], [0, 0, 0, 0, 0]],
		["SEP 2026", "Rio Open", "IBJJF", "Marco Bell", true, "points", 0, 6, 0, [1, 3, 1, 0, 1], [0, 1, 1, 0, 1]],
		["AUG 2026", "ADCC Open Dallas", "ADCC", "Sam Whit", true, "points", 3, 5, 90, [1, 1, 0, 0, 2], [1, 1, 1, 0, 1]],
		["AUG 2026", "ADCC Open Dallas", "ADCC", "Noah Pires", false, "decision", 0, 3, 0, [0, 1, 0, 0, 1], [1, 1, 1, 0, 2]],
		["JUL 2026", "Curitiba Open", "IBJJF", "Leo Antunes", true, "submission", 1, 8, 240, [1, 2, 1, 1, 2], [0, 0, 0, 0, 1]],
		["JUL 2026", "Curitiba Open", "IBJJF", "Hugo Faria", true, "submission", 0, 7, 0, [1, 1, 1, 1, 3], [0, 1, 0, 0, 0]],
	]
	var bouts: Array[Dictionary] = []
	for row: Array in rows:
		bouts.append({"date": row[0], "event": row[1], "org": row[2], "opponent": row[3], "won": row[4], "method": row[5],
			"placement": row[6], "sp": row[7], "cash": row[8], "actions": _tally(row[9]), "conceded": _tally(row[10])})
	return bouts


func _tally(counts: Array) -> Dictionary:
	var tally: Dictionary = {}
	for index: int in CareerRecordStats.ACTIONS.size():
		tally[CareerRecordStats.ACTIONS[index]] = counts[index]
	return tally




func _career_fight(hub: CareerHub) -> void:
	var session: CareerSession = hub.session
	session.state.week = 1
	var event: CareerCalendar.CareerEvent = CareerCalendar.events_in(session.state.year, session.state.month)[0]
	session.state.registrations[event.id] = CareerSession.ENTERED
	session.run_camp()
	hub.open_fight_day(false)
	await _save(hub, "career-bracket")
	var loading: CareerLoading = CareerLoading.create(session)
	hub.add_child(loading)
	await _save(loading, "career-fight-loading")
	loading.free()
	session.record_bout(true, "submission", 3)
	hub.open_fight_day(true)
	await _save(hub, "career-post-fight")
	while session.cup.next_opponent() != null and not session.last_summary.event_over:
		session.record_bout(true, "submission", 3)
	hub.open_fight_day(true)
	await _save(hub, "career-event-summary")


func _arena(ruleset: String) -> void:
	var arena: GrapplingArena = ARENA.instantiate()
	arena.ruleset = ruleset
	arena.opponent_ai = false
	root.add_child(arena)
	arena.set_physics_process(false)
	# The career's grade bar (PerformanceBar), with a few moves behind it.
	arena.performance_bar = PerformanceBar.new()
	arena.get_node("CanvasLayer").add_child(arena.performance_bar)
	for step: Array in [[RouteTags.TAKEDOWN, "GROUND_HALFGUARD"], [RouteTags.PASS, "GROUND_SIDECTRL"]]:
		arena.bout_stats.completed(0, step[0], "NEUTRAL")
		arena.bout_stats.settled(step[1], "A")
	arena.bout_stats.clock(84.0)
	ArenaHud.refresh(arena)
	for frame: int in 30:
		arena.performance_bar._process(1.0 / 60.0)
	# The worth of the gesture after the bout (GestureToast), as it is chosen.
	var toast: GestureToast = GestureToast.show_on(arena.get_node("CanvasLayer"), "rally", 100, -15, true)
	await create_timer(0.6).timeout
	await _save(arena, "hud-" + ruleset)
	toast.free()
	if ruleset == "ufc_bjj":
		await _ufc_states(arena)
	arena.bout.result = {"winner": 0, "kind": "submission", "round": 1, "time": 75.0}
	arena.bout.phase = BoutDirector.Phase.OVER
	arena.bout_finished = true
	arena.finish_method = "submission"
	ArenaHud.refresh(arena)
	await _save(arena, "hud-result-" + ruleset)
	arena.free()


func _ufc_states(arena: GrapplingArena) -> void:
	arena.intro.begin()
	for phase: int in [BoutIntro.Phase.RED_CORNER, BoutIntro.Phase.BLUE_CORNER, BoutIntro.Phase.TALE_OF_THE_TAPE]:
		arena.intro._enter(phase)
		arena.intro._physics_process(0.5)
		ArenaHud.refresh(arena)
		await _save(arena, "broadcast-intro-%d" % phase)
	arena.intro.finish()
	ArenaHud.refresh(arena)
	arena.submission_hud.refresh(true, true)
	await _save(arena, "hud-submission-attack")
	arena.submission_hud.refresh(true, false)
	await _save(arena, "hud-submission-defense")
	arena.submission_hud.refresh(false, true)
	arena.bout._end_round()
	await _save(arena.round_cut, "hud-end-round-cut")
	arena.round_cut.hide()
	arena.corner_advice_hud.refresh(arena.bout)
	await _save(arena, "hud-round-break")
	var pause: PauseMenu = arena.get_node("PauseMenu")
	pause.open()
	await _save(pause, "pause-menu")
	pause.choose(1)  # MOVES (the third row leaves the bout since 18/12/2026)
	for index: int in range(pause.moves_sheet.sections.size()):
		await _save(pause, "pause-moves-%d" % index)
		pause.moves_sheet.switch_tab(1)
	pause.close()
	ArenaHud.round_cut(arena, LocalText.message("ROUND %d") % 2)
	arena.round_cut.show()
	await _save(arena.round_cut, "hud-round-cut")
	arena.round_cut.hide()


func _save_practice(arena: GrapplingArena, id: String) -> void:
	## The lesson's black round cut would cover the coach UI in a still frame.
	await process_frame
	var cut: Node = arena.get_node_or_null("RoundCut")
	if cut != null:
		cut.set("visible", false)  # a CanvasLayer or a Control
	await _save(arena, id)


func _practice() -> void:
	var arena: GrapplingArena = ARENA.instantiate()
	arena.practice = true
	arena.opponent_ai = false
	root.add_child(arena)
	arena.set_physics_process(false)
	await _save_practice(arena, "practice-lesson")
	arena.coach.open_list()
	var picker: PracticeMenu = null
	for child: Node in arena.coach.find_children("*", "VBoxContainer", true, false):
		if child is PracticeMenu:
			picker = child
			break
	if picker != null:
		for index: int in range(PracticeLessons.GROUPS.size()):
			await _save_practice(arena, "practice-picker-%d" % index)
			picker.switch_group(1)
	else:
		await _save_practice(arena, "practice-picker")
	arena.free()
