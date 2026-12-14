class_name AppearanceSync
extends RefCounted
## The fighter's look in the account (plan v4, sections 4 and 7): a change made
## offline stays pending for its own account, and a change made on another
## computer is never overwritten without the player choosing.
## Example: var answer: Dictionary = await AppearanceSync.push(client, profile)


static func key(profile: CafProfile) -> String:
	## What the account last saw, to compare with what the fighter wears now.
	return JSON.stringify([profile.scan_id, profile.shape])


static func pending(profile: CafProfile, username: String) -> bool:
	if profile.scan_account != username or (profile.scan_id.is_empty() and profile.sync_revision == 0):
		return false
	return key(profile) != profile.synced_appearance


static func push(client: AccountClient, profile: CafProfile) -> Dictionary:
	## {"state": "saved" | "conflict" | "offline", "message": text, "current": server's}
	var scan: Variant = null if profile.scan_id.is_empty() else profile.scan_id
	var body: Dictionary = {"scan_id": scan, "edits": profile.shape, "revision": profile.sync_revision}
	var answer: Dictionary = await client.call_api(HTTPClient.METHOD_PUT, _route(profile), body)
	if answer["status"] == 409:
		return {"state": "conflict", "message": answer["message"], "current": answer["data"].get("current", {})}
	if not answer["ok"]:
		return {"state": "offline", "message": answer["message"], "current": {}}
	profile.sync_revision = int(answer["data"].get("revision", 0))
	profile.synced_appearance = key(profile)
	return {"state": "saved", "message": "", "current": {}}


static func take(client: AccountClient, profile: CafProfile, current: Dictionary,
		cache_root: String = FaceCache.ROOT) -> String:
	## Wears what the account holds; "" or why it could not.
	var scan: String = str(current.get("scan_id")) if current.get("scan_id") != null else ""
	if not scan.is_empty():
		var found: Dictionary = await FaceDownload.fetch(client, scan, cache_root)
		if found.has("error"):
			return str(found["error"])
	profile.scan_id = scan
	profile.scan_account = client.state.username
	profile.shape = CafProfile.from_dict({"shape": current.get("edits", {})}).shape
	profile.sync_revision = int(current.get("revision", 0))
	profile.synced_appearance = key(profile)
	return ""


static func copy_path(profile_path: String) -> String:
	## Where the version of this computer is kept when the account's one is loaded.
	return "%s_copy.json" % profile_path.get_basename()


static func _route(profile: CafProfile) -> String:
	return "/fighters/%s/appearance" % profile.fighter_id
