class_name FaceScanPanel
extends AccountPanel
## My Fighter -> Face scan (plan v4, section 7): QR, the capture's progress,
## the preview and Apply. The fighter changes only on Apply.

## A scan takes under a minute: a poll each 10 s would hide its end.
const SCAN_POLL_SEC: float = 4.0
const HEAD: Rect2 = Rect2(1120.0, 180.0, 640.0, 680.0)

var profile: CafProfile
var profile_path: String = CafProfile.SAVE_PATH
var cache_root: String = FaceCache.ROOT
var _capture_id: String = ""
var progress: ScanProgress
var head: ScanHead


## True once this visit wrote the fighter to disk.
var wrote: bool = false


static func open_over(editor: CreateAFighter) -> FaceScanPanel:
	## Opening the scan saves the fighter as shown; the editor learns it on close.
	editor.get_viewport().gui_release_focus()
	var panel: FaceScanPanel = FaceScanPanel.new()
	panel.profile = editor.profile
	panel.profile_path = editor.profile_path
	panel.closed.connect(editor.face_scan_closed.bind(panel))
	editor.add_child(panel)
	return panel


func persist() -> Error:
	var error: Error = profile.save(profile_path)
	wrote = wrote or error == OK
	return error


func _ready() -> void:
	progress = ScanProgress.new()
	head = ScanHead.new()
	super._ready()


func show_state(title: String, text: String, choices: Array) -> void:
	## Every state but the wait hides its progress.
	super.show_state(title, text, choices)
	_show_wait(false)


func _show_wait(waiting: bool) -> void:
	if progress.get_parent() == null:
		detail.add_child(progress)
		add_child(head)
		head.position = HEAD.position
		head.size = HEAD.size
	progress.visible = waiting
	code_label.visible = not waiting
	head.visible = waiting


func _process(delta: float) -> void:
	head.progress = progress.shown
	super._process(delta)


func slowest_poll() -> float:
	return SCAN_POLL_SEC if _session.has("capture") else super.slowest_poll()


func open() -> void:
	if not client.state.linked():
		show_state("Face scan", LocalText.message("Step 1 of 2: link your phone to your account. The scan comes right after."), [["Link phone", link_phone]])
		return
	if AppearanceSync.pending(profile, client.state.username) and await conflicted():
		return
	_capture_id = str(client.state.pending.get(profile.fighter_id, ""))
	if not _capture_id.is_empty():
		on_captured(_capture_id)
		return
	if FaceRestore.missing(profile) and profile.scan_account == client.state.username and await _restored():
		return
	var choices: Array = [["Scan with phone", start_scan]]
	if not profile.scan_id.is_empty():
		choices.append(["Remove scan", remove_scan])
	show_state("Face scan", LocalText.message("The name of %s goes to your account, and your phone takes the pictures.") % profile.display_name(), choices)


func _restored() -> bool:
	## The fighter's scan is in the account but not on this computer.
	show_state("Face scan", LocalText.message("Downloading the face of %s again.") % profile.display_name(), [])
	var wrong: String = await FaceRestore.run(client, profile, cache_root)
	if wrong.is_empty():
		show_state("Face scan", LocalText.message("The scanned face is back on this computer."), [["Scan with phone", start_scan], ["Remove scan", remove_scan]])
		return true
	show_state("Face scan", LocalText.message("The scanned face of %s could not be downloaded.") % profile.display_name(),
		[["Try again", open], ["Scan with phone", start_scan], ["Remove scan", remove_scan]])
	status_label.text = wrong
	return true


func start_scan() -> void:
	var fighter_id: String = profile.ensure_fighter_id()
	persist()
	var saved: Dictionary = await client.call_api(HTTPClient.METHOD_POST, "/fighters",
		{"id": fighter_id, "name": profile.display_name()})
	if not saved["ok"]:
		status_label.text = saved["message"]
		return
	var answer: Dictionary = await client.start_scan(fighter_id)
	if answer["ok"]:
		show_qr("Face scan", LocalText.message("Point the phone camera at the QR code. Keep a neutral face."), answer["data"], start_scan)
	else:
		status_label.text = answer["message"]


func on_captured(capture_id: String) -> void:
	_capture_id = capture_id
	client.state.pending[profile.fighter_id] = capture_id
	client.state.save()
	show_state("Face scan", LocalText.message("You can leave this screen. The scan continues."), [["Cancel scan", delete_capture]])
	progress.restart()
	_show_wait(true)
	# ✕ pressed once more must not throw the scan away.
	(actions.get_child(-1) as Button).grab_focus()
	# A scan followed from another screen goes on from the stage it was in.
	_enter(str(client.state.stages.get(capture_id, {}).get("stage", "uploading")))
	_session = {"capture": capture_id}
	_interval = POLL_SEC
	_wait = 0.0


func _enter(stage: String) -> void:
	## The stage's start is kept with the link: leaving the screen does not restart its clock.
	var seen: Dictionary = client.state.stages.get(_capture_id, {})
	if seen.get("stage", "") != stage:
		seen = {"stage": stage, "at": Time.get_unix_time_from_system()}
		client.state.stages = {_capture_id: seen}
		client.state.save()
	progress.enter(stage, float(seen["at"]))


func tick() -> void:
	if not _session.has("capture"):
		await super.tick()
		return
	var session: Dictionary = _session
	var answer: Dictionary = await client.call_api(HTTPClient.METHOD_GET, "/captures/" + _capture_id)
	if session != _session:
		return
	if answer["status"] == 404:
		forget_capture()
		open()
		return
	if not answer["ok"]:
		status_label.text = answer["message"]
		return
	match str(answer["data"].get("status", "")):
		"uploading", "queued", "processing":
			status_label.text = ""
			_enter(str(answer["data"]["status"]))
			if answer["data"].has("received"):
				progress.photos(int(answer["data"]["received"]), int(answer["data"].get("required", 21)))
		"ready":
			_session = {}
			await show_preview()
		"failed", "deleting":
			_session = {}
			forget_capture()
			show_state("Face scan", failure_text(str(answer["data"].get("error_code", ""))), [["Scan again", start_scan]])


static func failure_text(code: String) -> String:
	match code:
		"INVALID_POSE":
			return LocalText.message("The pictures did not show the face well enough. Try again in even light.")
		"LOW_COVERAGE":
			return LocalText.message("Too little of the face was photographed. Turn your head the whole way.")
	return LocalText.message("The scan could not be processed. Try again.")


func show_preview() -> void:
	_show_wait(true)
	_enter("downloading")
	var found: Dictionary = await FaceDownload.fetch(client, _capture_id, cache_root)
	if found.has("error"):
		show_state("Face scan", str(found["error"]), [["Try again", show_preview], ["Discard", discard]])
		return
	show_state("Your face", LocalText.message("Apply puts this face on %s and returns the face sliders to the middle.") % profile.display_name(),
		[["Apply", apply], ["Discard", discard]])
	picture.texture = ImageTexture.create_from_image(found["preview"])


func apply() -> void:
	profile.scan_id = _capture_id
	# Set over the preset's head, they would bend the scanned one.
	profile.shape = CafShapeRows.without_face(profile.shape)
	profile.scan_account = client.state.username
	if persist() != OK:
		status_label.text = LocalText.message("COULD NOT SAVE THE FIGHTER.")
		return
	forget_capture()
	await sync_and_show("The new face is on your fighter.")


func remove_scan() -> void:
	var old: String = profile.scan_id
	profile.scan_id = ""
	profile.scan_account = client.state.username
	persist()
	FaceCache.remove_scan(profile.scan_account, old, cache_root)
	await sync_and_show("The scan was removed.")


func sync_and_show(done: String) -> void:
	var answer: Dictionary = await AppearanceSync.push(client, profile)
	persist()
	if answer["state"] == "conflict":
		show_conflict(answer["current"])
		return
	var text: String = LocalText.message(done)
	if answer["state"] == "offline":
		text = LocalText.message("Saved on this computer only: %s") % answer["message"]
	show_state("Face scan", text, [])


func conflicted() -> bool:
	## Sends a change made offline; true when the player has to choose first.
	var answer: Dictionary = await AppearanceSync.push(client, profile)
	persist()
	if answer["state"] == "conflict":
		show_conflict(answer["current"])
	return answer["state"] == "conflict"


func show_conflict(current: Dictionary) -> void:
	show_state("Face scan", LocalText.message("The look of this fighter changed on another computer."),
		[["Load the account's", load_account.bind(current)], ["Keep a copy and load", copy_and_load.bind(current)]])


func load_account(current: Dictionary) -> void:
	status_label.text = LocalText.message("Downloading")
	var wrong: String = await AppearanceSync.take(client, profile, current, cache_root)
	if not wrong.is_empty():
		status_label.text = wrong
		return
	persist()
	open()


func copy_and_load(current: Dictionary) -> void:
	if profile.save(AppearanceSync.copy_path(profile_path)) != OK:
		status_label.text = LocalText.message("COULD NOT SAVE THE FIGHTER.")
		return
	await load_account(current)


func discard() -> void:
	FaceCache.remove_scan(client.state.username, _capture_id, cache_root)
	forget_capture()
	open()


func delete_capture() -> void:
	_session = {}
	await client.call_api(HTTPClient.METHOD_DELETE, "/captures/" + _capture_id)
	forget_capture()
	open()


func forget_capture() -> void:
	client.state.pending.erase(profile.fighter_id)
	client.state.save()
	_capture_id = ""
