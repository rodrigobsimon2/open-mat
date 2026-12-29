extends SceneTree
## The auto-updater (operator 15/12/2026): which build is loaded at start, what is fetched
## of a new pack, and the whole way against a server on this machine that answers ranges.

const BOOT: Script = preload("res://updates/update_boot.gd")
const FOLDER: String = "user://update_tests"
const MINE: String = FOLDER + "/mine.pck"
const THEIRS: String = FOLDER + "/theirs.pck"

var _passed: int = 0
var _failed: int = 0


## One connection after another; "/updates" is the question, anything else the pack.
class FakeServer extends RefCounted:
	var listener: TCPServer = TCPServer.new()
	var answer: Dictionary = {}
	var pack: PackedByteArray = []
	var key: String = ""
	var served: int = 0
	## Ranges refused with 403 before the first good one: a link that expired.
	var refusals: int = 0
	var running: bool = true
	var thread: Thread = Thread.new()

	func start() -> int:
		listener.listen(0, "127.0.0.1")
		thread.start(_serve)
		return listener.get_local_port()

	func stop() -> void:
		running = false
		thread.wait_to_finish()
		listener.stop()

	func _serve() -> void:
		var peers: Array[StreamPeerTCP] = []
		while running:
			if listener.is_connection_available():
				peers.append(listener.take_connection())
			for peer: StreamPeerTCP in peers:
				peer.poll()
				if peer.get_status() == StreamPeerTCP.STATUS_CONNECTED and peer.get_available_bytes() > 0:
					_answer(peer, peer.get_utf8_string(peer.get_available_bytes()))
			OS.delay_msec(1)

	func _answer(peer: StreamPeerTCP, request: String) -> void:
		var body: PackedByteArray = JSON.stringify(answer).to_utf8_buffer()
		var status: String = "200 OK"
		if request.begins_with("GET /updates"):
			status = status if ("X-OpenMat-Key: " + key) in request else "404 Not Found"
		elif refusals > 0:
			refusals -= 1
			status = "403 Forbidden"
		else:
			var range_text: String = request.get_slice("bytes=", 1).get_slice("\r\n", 0)
			body = pack.slice(int(range_text.get_slice("-", 0)), int(range_text.get_slice("-", 1)) + 1)
			served += body.size()
			status = "206 Partial Content"
		peer.put_data(("HTTP/1.1 %s\r\nContent-Length: %d\r\n\r\n" % [status, body.size()]).to_utf8_buffer() + body)


class FakeUpdater extends Updater:
	var checks: int = 0
	var restarts: int = 0

	func _ready() -> void:
		stage = "none"

	func check() -> void:
		checks += 1

	func restart() -> void:
		restarts += 1


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_clean()
	_test_verdict()
	_test_wanted()
	_test_pack()
	_test_joined()
	_test_job()
	_test_damaged()
	await _test_settings()
	_test_reaches_1_0_15()
	_test_menu()
	_test_options()
	_clean()
	print("Godot update tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _clean() -> void:
	DirAccess.make_dir_recursive_absolute(FOLDER)
	for name: String in DirAccess.get_files_at(FOLDER):
		DirAccess.remove_absolute(FOLDER.path_join(name))


func _test_verdict() -> void:
	var state: Dictionary = {"build": 5, "size": 10, "tries": 0}
	_expect(BOOT.verdict(state, 4, 10) == "load", "a newer whole pack is loaded")
	_expect(BOOT.verdict(state, 5, 10) == "drop", "the installed game caught up")
	_expect(BOOT.verdict(state, 4, 9) == "drop" and BOOT.verdict(state, 4, -1) == "drop", "a cut or missing pack is dropped")
	state["tries"] = BOOT.TRIES
	_expect(BOOT.verdict(state, 4, 10) == "refuse", "a build that never reached the menu is refused")
	var started: PackedStringArray = BOOT.start_arguments("/x/build_5.pck")
	# Operator 17/12/2026: on the Mac the restart did not bring the game back.
	var mac: String = "/Applications/Open Mat.app/Contents/MacOS/Open Mat"
	_expect(BOOT.mac_reopen(mac, PackedStringArray()) == PackedStringArray(["-c", "sleep 1; open -n '/Applications/Open Mat.app'"]), "mac_reopen(): the bundle is opened again by the system once this process is gone (%s)" % BOOT.mac_reopen(mac, PackedStringArray()))
	var with_pack: String = BOOT.mac_reopen(mac, BOOT.start_arguments("/u/it's/build_5.pck"))[1]
	_expect(with_pack == "sleep 1; open -n '/Applications/Open Mat.app' --args '--main-pack' '/u/it'\\''s/build_5.pck' '--' '--open-mat-pack' 'build_5.pck'", "with the pack's arguments, each one quoted (%s)" % with_pack)
	_expect(BOOT.mac_reopen("/usr/bin/godot", PackedStringArray()).is_empty(), "a program outside a bundle starts the engine's way")
	_expect(started.slice(0, 2) == PackedStringArray(["--main-pack", "/x/build_5.pck"]), "a relaunch starts on the pack")
	_expect(BOOT.from_pack(started.slice(started.find("--") + 1), "build_5.pck") and not BOOT.from_pack([], "build_5.pck"), "and knows it: Godot hides --main-pack from the game")
	_expect(not FileAccess.file_exists("res://project.binary") and not Updater.enabled(), "updates are off in the project")


func _test_wanted() -> void:
	var answer: Dictionary = {"build": 6, "url": "https://a/b", "engine": "4.7.2"}
	_expect(UpdateJob.wanted(answer, 5, {}, "4.7.2") == "fetch", "a newer build is fetched")
	_expect(UpdateJob.wanted(answer, 6, {}, "4.7.2") == "none" and UpdateJob.wanted({}, 5, {}, "4.7.2") == "none", "the same build or no answer is not")
	_expect(UpdateJob.wanted(answer, 5, {"refused": [6.0]}, "4.7.2") == "engine", "a build that failed to start here is offered as a whole download")
	_expect(UpdateJob.wanted(answer, 5, {"build": 6.0}, "4.7.2") == "ready", "a build already here is not fetched twice")
	_expect(UpdateJob.wanted(answer, 5, {}, "4.8.0") == "engine", "a build of another Godot needs the whole download")


func _bytes(size: int, fill: int) -> PackedByteArray:
	var out: PackedByteArray = []
	out.resize(size)
	out.fill(fill)
	return out


func _packs() -> void:
	## Theirs keeps the big file, changes one, adds one and loses one.
	for pair: Array in [[MINE, {"big": _bytes(900000, 1), "old": _bytes(500, 2), "same": _bytes(700, 3)}],
			[THEIRS, {"new": _bytes(300, 4), "big": _bytes(900000, 1), "old": _bytes(650, 5), "same": _bytes(700, 3)}]]:
		var packer: PCKPacker = PCKPacker.new()
		packer.pck_start(pair[0])
		for name: String in pair[1]:
			var source: String = FOLDER.path_join(name + ".bin")
			var file: FileAccess = FileAccess.open(source, FileAccess.WRITE)
			file.store_buffer(pair[1][name])
			file.close()
			packer.add_file("res://" + name, source)
		packer.flush()


func _test_pack() -> void:
	_packs()
	var mine: Dictionary = UpdatePack.read_directory(MINE)
	var theirs: Dictionary = UpdatePack.read_directory(THEIRS)
	_expect(mine.size() == 3 and theirs.size() == 4 and int(theirs["big"][1]) == 900000, "the directory of a real pack is read (%d, %d)" % [mine.size(), theirs.size()])
	var pack: PackedByteArray = FileAccess.get_file_as_bytes(THEIRS)
	_expect(pack.slice(theirs["old"][0], theirs["old"][0] + 650) == _bytes(650, 5), "and points at the files")
	var steps: Dictionary = UpdatePack.plan(mine, theirs, UpdatePack.directory_at(pack))
	_expect((steps["copy"] as Array).size() == 2, "the files this computer has are copied")
	_expect(UpdatePack.read_directory(FOLDER.path_join("none.pck")).is_empty() and UpdatePack.directory_at(_bytes(200, 0)) == -1, "other files are not packs")


func _test_joined() -> void:
	var near: Array = UpdatePack.plan({}, {"a": [0, 10, "x"], "b": [100, 10, "y"]}, 200)["fetch"]
	_expect(near == [[0, 110]], "close files are one request: %s" % [near])
	var far: Array = UpdatePack.plan({}, {"a": [0, 10, "x"], "b": [UpdatePack.GAP * 2, 10, "y"]}, UpdatePack.GAP * 3)["fetch"]
	_expect(far.size() == 2, "distant ones are two")
	var large: Array = UpdatePack.plan({}, {"a": [0, UpdatePack.PIECE * 2 + 5, "x"]}, UpdatePack.PIECE * 3)["fetch"]
	_expect(large == [[0, UpdatePack.PIECE], [UpdatePack.PIECE, UpdatePack.PIECE], [UpdatePack.PIECE * 2, 5]], "a large file comes in pieces: %s" % [large])


func _job(server: FakeServer, port: int) -> UpdateJob:
	server.key = "k"
	server.pack = FileAccess.get_file_as_bytes(THEIRS)
	server.answer = {"version": "0.2.1", "build": 9, "engine": UpdateJob._engine(), "size": server.pack.size(),
		"sha256": UpdatePack.sha256(THEIRS), "url": "http://127.0.0.1:%d/pack" % port}
	var job: UpdateJob = UpdateJob.new()
	job.question = "http://127.0.0.1:%d/updates/macos" % port
	job.key = "k"
	job.my_pack = MINE
	job.installed = 8
	job.folder = FOLDER
	return job


func _test_job() -> void:
	_packs()
	var server: FakeServer = FakeServer.new()
	var job: UpdateJob = _job(server, server.start())
	server.refusals = 1
	job.run()
	var built: String = FOLDER.path_join("build_9.pck")
	_expect(job.result == "ready" and UpdatePack.sha256(built) == server.answer["sha256"], "the pack built here is theirs, byte for byte (%s)" % job.result)
	_expect(server.served < 10000, "without the 900 KB this computer had (%d bytes came)" % server.served)
	var state: Dictionary = BOOT.read_state(FOLDER.path_join("update.json"))
	_expect(int(state["build"]) == 9 and state["file"] == "build_9.pck" and int(state["size"]) == server.pack.size() and state["relaunch"] == false, "the next start knows it: %s" % state)
	_expect(BOOT.verdict(state, 8, server.pack.size()) == "load", "and will load it")
	var wrong: UpdateJob = _job(server, server.listener.get_local_port())
	wrong.key = "other"
	wrong.run()
	_expect(wrong.result == "offline", "a game without the key is told nothing")
	server.stop()


func _test_damaged() -> void:
	_clean()
	_packs()
	var server: FakeServer = FakeServer.new()
	var job: UpdateJob = _job(server, server.start())
	server.answer["sha256"] = "0".repeat(64)
	job.run()
	_expect(job.result == "failed" and not FileAccess.file_exists(FOLDER.path_join("build_9.pck")), "a pack that does not match its hash is thrown away")
	_expect(BOOT.read_state(FOLDER.path_join("update.json")).is_empty(), "and never loaded")
	server.stop()


func _test_menu() -> void:
	var title: TitlePresentation = TitlePresentation.new()
	title.skip_to_main_menu = true
	root.add_child(title)
	_expect(not title.toast.visible, "no notice without a newer version")
	title.toast.tell("fetching", "0.2.1", 0.25)
	_expect(title.toast.visible and title.toast.detail.text.ends_with("25%") and title.toast.number.text == "0.2.1", "the notice names the version and how far it is")
	_expect(not title.toast.prompt.visible, "□ waits for the build")
	title.toast.tell("ready", "0.2.1", 1.0)
	_expect(title.toast.visible and title.toast.prompt.visible, "then □ updates")
	_expect(title.toast.size.y <= UpdateToast.SIZE.y, "over nothing of the menu: %s" % title.toast.size)
	title.toast.tell("engine", "0.3.0", 0.0)
	_expect(title.toast.visible and not title.toast.prompt.visible, "another Godot needs the download page")
	for quiet: String in ["none", "offline", "failed", "asking"]:
		title.toast.tell(quiet, "", 0.0)
		_expect(not title.toast.visible, "nothing to say about %s" % quiet)
	title.free()


func _test_options() -> void:
	var bare: OptionsPanel = OptionsPanel.new()
	root.add_child(bare)
	_expect(bare.updates == null, "no row where the game does not update itself")
	bare.free()
	var asked: FakeUpdater = FakeUpdater.new()
	asked.name = Updater.NODE
	root.add_child(asked)
	var options: OptionsPanel = OptionsPanel.new()
	root.add_child(options)
	options._process(0.0)
	_expect(options.updates.text.ends_with(LocalText.label("Up to date")), "the row says where the game stands: %s" % options.updates.text)
	options.updates.pressed.emit()
	_expect(asked.checks == 1 and asked.restarts == 0, "✕ asks for a newer version")
	asked.stage = "ready"
	options.updates.pressed.emit()
	_expect(asked.checks == 1 and asked.restarts == 1, "and starts it once it is here")
	options.free()
	asked.free()


func _binary(values: Dictionary) -> PackedByteArray:
	## A project.binary with these settings.
	var out: PackedByteArray = "ECFG".to_ascii_buffer()
	out.resize(8)
	out.encode_u32(4, values.size())
	for key: String in values:
		for piece: PackedByteArray in [key.to_utf8_buffer(), var_to_bytes_with_objects(values[key])]:
			var length: PackedByteArray = [0, 0, 0, 0]
			length.encode_u32(0, piece.size())
			out.append_array(length + piece)
	return out


func _test_settings() -> void:
	## A build with a new autoload, setting and action, over an executable that never read them
	## (operator 29/12/2026).
	var press: InputEventJoypadButton = InputEventJoypadButton.new()
	press.button_index = JOY_BUTTON_X
	var theirs: Dictionary = UpdatePack.settings(_binary({
		"autoload/ProbeSounds": "*res://arena/ui_audio.gd", "autoload/MenuSounds": "*res://arena/ui_audio.gd",
		"open_mat/probe": 7, "input/probe_move": {"deadzone": 0.2, "events": [press]}, "open_mat/build": 99,
	}))
	_expect(not theirs.has("open_mat/build"), "the number of the build is UpdateBoot's")
	UpdateSettings.apply(theirs, root)
	await process_frame
	_expect(root.get_node_or_null(^"ProbeSounds") is UiAudio, "the autoload the installed build did not have is there")
	_expect(int(ProjectSettings.get_setting("open_mat/probe", 0)) == 7, "and so is the setting")
	_expect(InputMap.has_action(&"probe_move") and InputMap.event_is_action(press, &"probe_move"), "and the action with its button")
	var sounds: int = root.get_children().filter(func(node: Node) -> bool: return node.name.begins_with("MenuSounds")).size()
	_expect(sounds == 1, "an autoload that was there is not doubled (%d)" % sounds)
	root.get_node(^"ProbeSounds").free()
	ProjectSettings.set_setting("open_mat/probe", null)
	ProjectSettings.set_setting("input/probe_move", null)
	InputMap.erase_action(&"probe_move")


func _test_reaches_1_0_15() -> void:
	## The game up to 1.0.15 restarts with --main-pack when one of these two changes, and the
	## executable aborts on it: the build is lost. Until nobody plays those versions, a new
	## autoload is made by an old one (GamePreferences) and a new action by code.
	var lines: PackedStringArray = FileAccess.get_file_as_string("res://project.godot").split("\n")
	var kept: PackedStringArray = []
	for line: String in lines:
		if not line.begins_with("config/version="):
			kept.append(line)
	_expect("\n".join(kept).sha256_text() == "b00cdccfc5b22d1afcbf8fe04deed2fa30cd3ebaf15155bb4b1d5d774d5c1ce1", "project.godot is the one of 1.0.12 to 1.0.15 but for the version")
	_expect(FileAccess.get_file_as_string("res://updates/update_boot.gd").sha256_text() == "715553dc56d91c5429b97966f814e2ddb107d11bf758b4bddaa208fdb6e51adc", "update_boot.gd is the one they have")
