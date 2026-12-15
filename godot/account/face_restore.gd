class_name FaceRestore
extends RefCounted
## Brings back an applied scan whose files left this computer (a sign-out, another
## machine, a broken download). Operator 15/12/2026: "a nova face não havia sido
## aplicada": without the files the fighter went back to the preset's face and
## nothing said why.
## Example: var wrong: String = await FaceRestore.run(client, profile)


static func missing(profile: CafProfile) -> bool:
	return profile != null and not profile.scan_id.is_empty() and profile.scanned_face().is_empty()


static func run(client: AccountClient, profile: CafProfile, cache_root: String = FaceCache.ROOT) -> String:
	## Downloads the scan again; "" when the face is on this computer, or why it is not.
	if not missing(profile):
		return ""
	if not client.state.linked() or client.state.username != profile.scan_account:
		return LocalText.message("The scanned face of this fighter is in the account %s. Link it to download the face.") % profile.scan_account
	var found: Dictionary = await FaceDownload.fetch(client, profile.scan_id, cache_root)
	return str(found.get("error", ""))


static func in_background(parent: Node, profile: CafProfile) -> void:
	## At the main menu, so the career also finds the face. Silent: MY FIGHTER tells.
	if not AccountConfig.configured() or not missing(profile):
		return
	var client: AccountClient = AccountClient.create()
	parent.add_child(client)
	await run(client, profile)
	if is_instance_valid(client):
		client.queue_free()
