class_name AccountClient
extends Node
## The game's side of the account API (plan v4, section 4). Every call answers
## {"ok": bool, "status": int, "data": Dictionary, "message": String}.

var server: String = ""
var state: AccountState
var transport: AccountTransport


static func create(url: String = AccountConfig.server(), saved: AccountState = null,
		wire: AccountTransport = null) -> AccountClient:
	var client: AccountClient = AccountClient.new()
	client.server = url
	client.state = saved if saved != null else AccountState.load_from()
	# A link made with another service (the test server, say) is worth nothing here.
	if client.state.linked() and client.state.server != url:
		client.state.forget()
	client.transport = wire if wire != null else AccountTransport.new()
	client.add_child(client.transport)
	return client


func start_link() -> Dictionary:
	## The account QR. data also carries "secret", kept until the phone approves.
	var secret: String = AccountIds.secret()
	var answer: Dictionary = await call_api(HTTPClient.METHOD_POST, "/devices/start",
		{"installation_id": state.installation_id, "action": "register", "poll_hash": secret.sha256_text()})
	answer["data"]["secret"] = secret
	return answer


func start_scan(fighter_id: String) -> Dictionary:
	var secret: String = AccountIds.secret()
	var answer: Dictionary = await call_api(HTTPClient.METHOD_POST, "/scan-sessions",
		{"fighter_id": fighter_id, "poll_hash": secret.sha256_text()})
	answer["data"]["secret"] = secret
	return answer


func poll(session_id: String, secret: String) -> Dictionary:
	return await call_api(HTTPClient.METHOD_GET, "/pairing/" + session_id, null, secret)


func cancel(session_id: String, secret: String) -> Dictionary:
	return await call_api(HTTPClient.METHOD_DELETE, "/pairing/" + session_id, null, secret)


func adopt(data: Dictionary, secret: String) -> void:
	## The phone approved: the pending secret becomes this device's credential.
	state.device_id = str(data.get("device_id", ""))
	state.username = str(data.get("username", ""))
	state.server = server
	state.save()
	SecretVault.store(state.installation_id, secret)


func unlink() -> void:
	## Sign out: the server forgets the device, this computer its copies.
	await call_api(HTTPClient.METHOD_POST, "/devices/%s/revoke" % state.device_id, {})
	FaceCache.remove_account(state.username)
	SecretVault.erase(state.installation_id)
	state.forget()


func renew() -> void:
	await call_api(HTTPClient.METHOD_POST, "/devices/%s/renew" % state.device_id, {})


func call_api(method: int, route: String, body: Variant = null, poll_secret: String = "") -> Dictionary:
	var headers: PackedStringArray = ["Content-Type: application/json", "Accept: application/json"]
	if state.linked():
		headers.append("Authorization: Device " + SecretVault.load_secret(state.installation_id))
		headers.append("X-Device-ID: " + state.device_id)
	if not poll_secret.is_empty():
		headers.append("X-Poll-Secret: " + poll_secret)
	var reply: Dictionary = await transport.send(method, server + route, headers,
		"" if body == null else JSON.stringify(body))
	var text: String = (reply["body"] as PackedByteArray).get_string_from_utf8()
	var parsed: Variant = JSON.parse_string(text) if text.begins_with("{") else null
	var data: Dictionary = parsed if parsed is Dictionary else {}
	var status: int = reply["status"]
	# A revoked or expired link: the game goes back to unlinked.
	if status == 401 and state.linked():
		SecretVault.erase(state.installation_id)
		state.forget()
	return {"ok": status >= 200 and status < 300, "status": status, "data": data,
		"message": failure(status, data)}


static func failure(status: int, data: Dictionary) -> String:
	## What to tell the player; the server writes in Portuguese.
	if status >= 200 and status < 300:
		return ""
	if status == 0:
		return LocalText.message("No connection to the account service.")
	if TranslationServer.get_locale() == GamePreferences.BRAZILIAN and data.has("message"):
		return str(data["message"])
	return LocalText.message("The request was refused (%d).") % status
