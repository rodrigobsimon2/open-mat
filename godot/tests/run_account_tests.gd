extends SceneTree
## The account link and Face Scan screens against a fake server: manifest
## checks, cache, profile, pairing, preview and Apply (plan v4, sections 4, 7).

const ROOT: String = "user://test_faces"
const PROFILE: String = "user://test_account_profile.json"
const STATE: String = "user://test_account.json"
const SCAN: String = "6730021d-4f6f-44b8-9ed8-a0394d62dc23"

var _passed: int = 0
var _failed: int = 0


class FakeServer extends AccountTransport:
	var replies: Dictionary = {}
	var files: Dictionary = {}
	var sent: Array[Dictionary] = []

	func send(method: int, url: String, headers: PackedStringArray, body: String) -> Dictionary:
		sent.append({"method": method, "url": url, "headers": headers, "body": body})
		if files.has(url):
			return {"status": 200, "body": files[url]}
		for route: String in replies:
			if url.ends_with(route):
				var reply: Array = replies[route]
				return {"status": reply[0], "body": JSON.stringify(reply[1]).to_utf8_buffer()}
		return {"status": 404, "body": PackedByteArray()}


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	TranslationServer.set_locale("en")
	_clean()
	_test_manifest()
	_test_head_size()
	_test_cache_and_profile()
	_test_eyes()
	_test_residual()
	await _test_link()
	await _test_scan()
	await _test_restore()
	_test_progress()
	await _test_guided_link()
	_test_server_change()
	await _test_sync()
	_test_rows()
	_clean()
	print("Godot account tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _clean() -> void:
	FaceCache.remove_account("ana", ROOT)
	for path: String in [PROFILE, STATE]:
		DirAccess.remove_absolute(path)


func _webp() -> PackedByteArray:
	var image: Image = Image.create(8, 8, false, Image.FORMAT_RGB8)
	image.fill(Color(0.6, 0.4, 0.3))
	return image.save_webp_to_buffer()


func _hash(bytes: PackedByteArray) -> String:
	var context: HashingContext = HashingContext.new()
	context.start(HashingContext.HASH_SHA256)
	context.update(bytes)
	return context.finish().hex_encode()


func _manifest() -> Dictionary:
	var weights: Dictionary = {}
	for slider: String in FaceMesh.sliders():
		weights[slider] = 0.0
	weights["nose_width"] = 0.5
	return {"schema": 1, "scan_id": SCAN, "mesh_version": FaceMesh.version(), "weights": weights,
		"albedo": {"file": FaceManifest.ALBEDO, "sha256": _hash(_webp())},
		"preview": {"file": FaceManifest.PREVIEW, "sha256": _hash(_webp())}, "residual": null}


func _check(manifest: Dictionary) -> String:
	return FaceManifest.error(manifest, SCAN, FaceMesh.version(), FaceMesh.sliders())


func _test_manifest() -> void:
	_expect(FaceMesh.sliders().has("nose_width") and not FaceMesh.sliders().has("ear_size"), "face sliders without ears")
	_expect(_check(_manifest()) == "", "a whole manifest passes: " + _check(_manifest()))
	for broken: Array in [["mesh_version", "other"], ["scan_id", "x"], ["schema", 2], ["residual", {"file": "x.bin", "count": 1}],
			["weights", {"nose_width": 0.1}], ["albedo", {"file": "../x.webp"}]]:
		var manifest: Dictionary = _manifest()
		manifest[broken[0]] = broken[1]
		_expect(_check(manifest) != "", "refuses a wrong %s" % broken[0])
	var wild: Dictionary = _manifest()
	wild["weights"]["nose_width"] = 3.0
	_expect(_check(wild) != "", "refuses a weight out of range")
	_expect(FaceManifest.file_error(_manifest(), "albedo", _webp()) == "", "the file matches its hash")
	_expect(FaceManifest.file_error(_manifest(), "albedo", PackedByteArray([1])) != "", "a changed file is refused")


func _test_head_size() -> void:
	## Operator 15/12/2026: "o rosto escaneado ainda é desproporcional em relação ao corpo, é menor".
	for small: Array in [[-0.9, -0.9, -0.9], [-0.35, -0.27, 0.0]]:
		var scan: Dictionary = _manifest()
		scan["weights"].merge({"head_width": small[0], "head_height": small[1], "head_depth": small[2]}, true)
		var worn: Dictionary = FaceManifest.weights_of(scan)
		_expect(is_zero_approx(worn["head_width"] + worn["head_height"]) and worn["head_depth"] == 0.0, "a scan is worn on a head of the usual size")
		_expect(is_equal_approx(worn["head_width"] - worn["head_height"], small[0] - small[1]), "it keeps how wide the head is for its height")
		_expect(worn["nose_width"] == 0.5 and scan["weights"]["head_width"] == small[0], "the features and the stored scan stay as they came")


func _residual(surface: int, vertex: int, move: Vector3) -> PackedByteArray:
	var bytes: PackedByteArray = "OMF1".to_ascii_buffer()
	bytes.resize(28)
	bytes.encode_u32(4, 1)
	bytes.encode_u32(8, surface)
	bytes.encode_u32(12, vertex)
	for axis: int in 3:
		bytes.encode_float(16 + axis * 4, move[axis])
	return bytes


func _test_eyes() -> void:
	## The preview showed the red lining of the sockets (operator 15/12/2026).
	var eyes: Dictionary = FaceMesh.eyes()
	var points: PackedVector3Array = (eyes["eyes_positions.f32"] as PackedByteArray).to_vector3_array()
	var moves: PackedVector3Array = (eyes["eyes_deltas.f32"] as PackedByteArray).to_vector3_array()
	_expect(not points.is_empty() and moves.size() == points.size() * (FaceMesh.data()["morphs"] as PackedStringArray).size(), "the eyeballs carry the offsets of every face slider")
	var sides: Vector2i = Vector2i.ZERO
	for point: Vector3 in points:
		sides += Vector2i(int(point.x < -0.01), int(point.x > 0.01))
	_expect(sides.x > 100 and sides.y > 100, "both eyes are exported")
	_expect(not (FaceMesh.data()["blobs"] as Dictionary).has("eyes_positions.f32"), "the eyes stay out of the head's version")


func _test_residual() -> void:
	var head: Dictionary = FaceMesh.data()
	var good: PackedByteArray = _residual(head["surface"], 7, Vector3(0.0, 0.0, 0.002))
	_expect(FaceResidual.error(good, 1, head["surface"], head["vertices"]) == "", "a small correction passes")
	for bad: PackedByteArray in [_residual(head["surface"], head["vertices"], Vector3.ZERO),
			_residual(head["surface"] + 1, 7, Vector3.ZERO), _residual(head["surface"], 7, Vector3(0.01, 0.0, 0.0)), good.slice(0, 20)]:
		_expect(FaceResidual.error(bad, 1, head["surface"], head["vertices"]) != "", "a bad residual is refused")
	var manifest: Dictionary = _manifest()
	manifest["residual"] = {"file": FaceManifest.RESIDUAL, "sha256": _hash(good), "count": 1}
	_expect(FaceManifest.error(manifest, SCAN, FaceMesh.version(), FaceMesh.sliders()) == "", "a residual is accepted")
	var files: Dictionary = {FaceManifest.ALBEDO: _webp(), FaceManifest.PREVIEW: _webp(), FaceManifest.RESIDUAL: good}
	var folder: String = FaceCache.store("eva", SCAN, manifest, files, ROOT)
	var scan: Dictionary = FaceCache.read(folder, SCAN, FaceMesh.version(), FaceMesh.sliders())
	_expect(scan.get("residual", "") == folder.path_join(FaceManifest.RESIDUAL), "the cache keeps the residual")
	var part: HumanPart = HumanAssembler.part("body")
	var plain: ArrayMesh = HumanAssembler.mixed_mesh("body", ["head"], {})
	var fine: ArrayMesh = HumanAssembler.mixed_mesh("body", ["head"], {}, scan["residual"])
	var before: PackedVector3Array = plain.surface_get_arrays(0)[Mesh.ARRAY_VERTEX]
	var after: PackedVector3Array = fine.surface_get_arrays(0)[Mesh.ARRAY_VERTEX]
	_expect(part != null and before.size() == after.size(), "the residual keeps the vertices")
	_expect(before[7].distance_to(after[7]) > 0.0015 and before[8].is_equal_approx(after[8]), "only the named vertex moves")
	var look: HumanAppearance = HumanLooks.for_character("face_00", {"scan": scan, "face": {}})
	_expect(look.residual_file == scan["residual"], "the look carries the residual")
	FaceCache.remove_account("eva", ROOT)


func _test_cache_and_profile() -> void:
	var files: Dictionary = {FaceManifest.ALBEDO: _webp(), FaceManifest.PREVIEW: _webp()}
	var folder: String = FaceCache.store("ana", SCAN, _manifest(), files, ROOT)
	var scan: Dictionary = FaceCache.read(folder, SCAN, FaceMesh.version(), FaceMesh.sliders())
	_expect(not scan.is_empty() and is_equal_approx(scan["weights"]["nose_width"], 0.5), "the cache reads back")
	_expect(FaceCache.read(folder, SCAN, "other", FaceMesh.sliders()).is_empty(), "a scan of another head is ignored")
	var look: HumanAppearance = HumanLooks.for_character("face_00", {"scan": scan, "face": {"nose_width": 0.2}})
	_expect(is_equal_approx(look.face["nose_width"], 0.7), "the editor's sliders add to the scan")
	_expect(look.skin_file == scan["albedo"], "the scan replaces the preset's head")
	_expect(HumanMaterials.skin(look).albedo_texture.get_width() == 8, "the scanned skin is worn")
	var profile: CafProfile = CafProfile.new()
	var id: String = profile.ensure_fighter_id()
	profile.scan_id = SCAN
	var again: CafProfile = CafProfile.from_dict(profile.to_dict())
	_expect(again.fighter_id == id and again.scan_id == SCAN, "identity and scan are saved")
	_expect(CafProfile.from_dict({}).scan_id == "" and not CafProfile.new().appearance().has("scan"), "old saves have no scan")
	FaceCache.remove_account("ana", ROOT)
	_expect(not DirAccess.dir_exists_absolute(folder), "logout removes the copies")


func _client(server: FakeServer) -> AccountClient:
	return AccountClient.create("http://server", AccountState.load_from(STATE), server)


func _test_sync() -> void:
	var server: FakeServer = FakeServer.new()
	var client: AccountClient = _client(server)
	client.state.username = "ana"
	var profile: CafProfile = CafProfile.new()
	profile.ensure_fighter_id()
	_expect(not AppearanceSync.pending(profile, "ana"), "a fighter without a scan has nothing to send")
	profile.scan_id = SCAN
	profile.scan_account = "ana"
	_expect(AppearanceSync.pending(profile, "ana") and not AppearanceSync.pending(profile, "bia"),
		"an offline change stays pending for its own account")
	var route: String = "/fighters/%s/appearance" % profile.fighter_id
	server.replies = {route: [500, {}]}
	_expect((await AppearanceSync.push(client, profile))["state"] == "offline", "a failure keeps it pending")
	server.replies = {route: [409, {"current": {"scan_id": null, "edits": {"nose_width": 0.4}, "revision": 7}}]}
	var answer: Dictionary = await AppearanceSync.push(client, profile)
	_expect(answer["state"] == "conflict" and profile.sync_revision == 0, "another computer's change is not overwritten")
	_expect(await AppearanceSync.take(client, profile, answer["current"]) == "", "the account's look loads")
	_expect(profile.scan_id == "" and profile.sync_revision == 7 and is_equal_approx(profile.shape["nose_width"], 0.4),
		"with its sliders and revision")
	server.replies = {route: [200, {"revision": 8}]}
	profile.shape["nose_width"] = 0.1
	_expect(AppearanceSync.pending(profile, "ana"), "later edits are pending")
	await AppearanceSync.push(client, profile)
	_expect(profile.sync_revision == 8 and not AppearanceSync.pending(profile, "ana"), "until they are sent")


func _test_link() -> void:
	var server: FakeServer = FakeServer.new()
	var qr: String = Marshalls.raw_to_base64(Image.create(4, 4, false, Image.FORMAT_RGB8).save_png_to_buffer())
	server.replies = {"/devices/start": [201, {"session_id": "s1", "screen_id": "AB12", "code": "AAAA-BBBB", "qr_png": qr}],
		"/pairing/s1": [200, {"state": "linked", "device_id": "d1", "username": "ana"}]}
	var panel: AccountPanel = AccountPanel.new()
	panel.client = _client(server)
	root.add_child(panel)
	await panel.link_phone()
	_expect(panel.picture.texture != null and "AAAA-BBBB" in panel.code_label.text, "QR and code are shown")
	var asked: Dictionary = JSON.parse_string(server.sent[0]["body"])
	await panel.tick()
	_expect(panel.client.state.linked() and panel.client.state.username == "ana", "approval links the device")
	var secret: String = SecretVault.load_secret(panel.client.state.installation_id)
	_expect(secret.sha256_text() == asked["poll_hash"], "only the secret's hash was sent")
	_expect("ana" in panel.instruction.text, "the screen says who is linked")
	panel.free()


func _test_scan() -> void:
	var server: FakeServer = FakeServer.new()
	var manifest: Dictionary = _manifest()
	server.replies = {"/fighters": [200, {}], "/scan-sessions": [201, {"session_id": "s2", "screen_id": "CD34", "qr_png": ""}],
		"/pairing/s2": [200, {"state": "captured", "capture_id": SCAN}],
		"/captures/" + SCAN: [200, {"status": "uploading", "received": 7, "required": 21}],
		"/captures/%s/result" % SCAN: [200, {"manifest": manifest,
			"files": {FaceManifest.ALBEDO: "http://files/a", FaceManifest.PREVIEW: "http://files/p"}}],
		"/appearance": [200, {"revision": 1}]}
	server.files = {"http://files/a": _webp(), "http://files/p": _webp()}
	var profile: CafProfile = CafProfile.new()
	profile.shape = {"fat": 0.2, "nose_width": 0.4}
	var panel: FaceScanPanel = FaceScanPanel.new()
	panel.profile = profile
	panel.profile_path = PROFILE
	panel.cache_root = ROOT
	panel.client = _client(server)
	root.add_child(panel)
	await panel.start_scan()
	await panel.tick()
	_expect(panel.client.state.pending[profile.fighter_id] == SCAN, "the capture is followed across screens")
	await panel.tick()
	_expect(panel.progress.visible and panel.progress.stage == "uploading" and panel.progress.received == 7, "the wait counts the photos that arrived")
	_expect((panel.actions.get_child(-1) as Button).has_focus(), "Back has the focus, not Cancel scan")
	server.replies["/captures/" + SCAN] = [200, {"status": "processing"}]
	await panel.tick()
	var since: float = panel.progress.since
	panel.open()
	_expect(panel.progress.stage == "processing" and is_equal_approx(panel.progress.since, since), "opening the screen again keeps the stage and its clock")
	server.replies["/captures/" + SCAN] = [200, {"status": "ready"}]
	await panel.tick()
	_expect(panel.picture.texture != null and profile.scan_id == "", "a preview, nothing applied yet")
	_expect(not panel.progress.visible and not panel.head.visible, "the preview takes the place of the wait")
	await panel.apply()
	var saved: CafProfile = CafProfile.load_saved(PROFILE)
	_expect(saved.scan_id == SCAN and saved.sync_revision == 1, "Apply saves the scan and the revision")
	_expect(saved.shape == {"fat": 0.2}, "and drops the sliders set over the other head: %s" % saved.shape)
	_expect(panel.client.state.pending.is_empty() and panel.wrote, "the capture is done")
	server.replies["/captures/" + SCAN] = [401, {}]
	await panel.client.call_api(HTTPClient.METHOD_GET, "/captures/" + SCAN)
	_expect(not panel.client.state.linked(), "a refused credential unlinks")
	panel.free()


func _test_restore() -> void:
	## Operator 15/12/2026: "a nova face não havia sido aplicada": signing out takes the
	## files and the fighter silently went back to the preset's face.
	var server: FakeServer = FakeServer.new()
	server.replies = {"/captures/%s/result" % SCAN: [200, {"manifest": _manifest(),
		"files": {FaceManifest.ALBEDO: "http://files/a", FaceManifest.PREVIEW: "http://files/p"}}]}
	server.files = {"http://files/a": _webp(), "http://files/p": _webp()}
	var profile: CafProfile = CafProfile.new()
	profile.scan_id = SCAN
	profile.scan_account = "ana"
	_expect(FaceRestore.missing(profile) and CafEditRows.value(profile, "face_scan") == "NOT DOWNLOADED", "the editor says the face is not here")
	var client: AccountClient = _client(server)
	client.state.device_id = "d"
	client.state.username = "bia"
	root.add_child(client)
	_expect("ana" in await FaceRestore.run(client, profile) and FaceRestore.missing(profile), "another account cannot bring it")
	client.state.username = "ana"
	_expect(await FaceRestore.run(client, profile) == "" and not FaceRestore.missing(profile), "the face comes back from its account")
	_expect(CafEditRows.value(profile, "face_scan") == "APPLIED" and profile.appearance().has("scan"), "and the fighter wears it without opening the game again")
	client.free()
	FaceCache.remove_account("ana")
	_expect(FaceRestore.missing(profile) and not FaceRestore.missing(CafProfile.new()), "a sign-out is noticed at once")


func _test_progress() -> void:
	var clock: Array[float] = [1000.0]
	var progress: ScanProgress = ScanProgress.new()
	progress.now = func() -> float: return clock[0]
	progress.enter("uploading")
	progress.photos(21, 21)
	var sent: float = progress.target()
	progress.enter("processing")
	clock[0] += 25.0
	var halfway: float = progress.target()
	_expect(halfway > sent and halfway < 0.95 and progress.left_text() == "About 25 s left", "the bar follows the usual time (%.2f, %s)" % [halfway, progress.left_text()])
	clock[0] += 500.0
	_expect(progress.target() > halfway and progress.target() < 0.95 and progress.left_text() == "Taking longer than usual", "a slow scan never fills it")
	progress.enter("processing")
	_expect(is_equal_approx(progress.elapsed(), 525.0), "the same stage keeps its clock")
	_expect(ScanProgress.clock(75.0) == "1:15", "minutes and seconds")
	var points: PackedVector3Array = ScanHead.cloud()
	_expect(points.size() == ScanHead.COUNT and Array(points).all(func(p: Vector3) -> bool: return p.y > ScanHead.LOWEST - 0.02), "the head of points has no shoulders")
	progress.free()


func _test_guided_link() -> void:
	## Face Scan offers the link in place; the first screen is answered once.
	var server: FakeServer = FakeServer.new()
	var qr: String = Marshalls.raw_to_base64(Image.create(4, 4, false, Image.FORMAT_RGB8).save_png_to_buffer())
	server.replies = {"/devices/start": [201, {"session_id": "s1", "screen_id": "AB12", "qr_png": qr}],
		"/pairing/s1": [200, {"state": "linked", "device_id": "d1", "username": "ana"}]}
	var panel: FaceScanPanel = FaceScanPanel.new()
	panel.profile = CafProfile.new()
	panel.profile_path = PROFILE
	panel.client = _client(server)
	panel.client.state.forget()
	root.add_child(panel)
	await panel.link_phone()
	await panel.tick()
	var first: Button = panel.actions.get_child(0) as Button
	_expect(panel.client.state.linked() and first.text == LocalText.label("Scan with phone"), "linking leads straight to the scan")
	panel.free()
	var welcome: WelcomePanel = WelcomePanel.new()
	welcome.client = _client(FakeServer.new())
	welcome.client.state.forget()
	welcome.client.state.welcomed = false
	root.add_child(welcome)
	_expect(welcome.actions.get_child_count() == 3, "sign in, create account or play offline")
	_expect((welcome.actions.get_child(2) as Button).text == LocalText.label("Play offline"), "offline is the way out")
	welcome.close()
	_expect(AccountState.load_from(welcome.client.state.path).welcomed, "the answer is remembered")
	welcome.free()
	var local: String = "user://account_server_test.cfg"
	var file: ConfigFile = ConfigFile.new()
	file.set_value("account", "server", "http://127.0.0.1:8765/")
	file.save(local)
	OS.set_environment("OPENMAT_SERVER", "")
	_expect(AccountConfig.server(local) == "http://127.0.0.1:8765", "the setup's file gives the address")
	DirAccess.remove_absolute(local)


func _test_server_change() -> void:
	var saved: AccountState = _client(FakeServer.new()).state
	saved.device_id = "d1"
	saved.server = "http://server"
	var same: AccountClient = AccountClient.create("http://server", saved, FakeServer.new())
	_expect(same.state.linked(), "the link holds on the same service")
	var other: AccountClient = AccountClient.create("https://published", saved, FakeServer.new())
	_expect(not other.state.linked(), "another service drops it")
	same.free()
	other.free()


func _test_rows() -> void:
	OS.set_environment("OPENMAT_SERVER", "")
	_expect(not CafEditRows.rows("PHYSICAL APPEARANCE").has("face_scan") or AccountConfig.configured(), "no row without a server")
	OS.set_environment("OPENMAT_SERVER", "http://server")
	_expect(CafEditRows.rows("PHYSICAL APPEARANCE").has("face_scan"), "the row appears with a server")
	_expect(not CafEditRows.steps("face_scan"), "✕ opens it")
	OS.set_environment("OPENMAT_SERVER", "")
