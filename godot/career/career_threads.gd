class_name CareerThreads
extends RefCounted
## The athlete's messages as conversations (operator 16/12/2026: "tipo uma rede
## social/mensagens de compromisso com digitação de quem contacta (...) + respostas
## pré prontas nossas"). Nothing new is saved: a thread is every post of one sender
## in CareerState.feed plus the invite of that sender still waiting for an answer
## (CareerState.invites). Who a sender is comes from CareerCatalog.sender.
## Example: CareerThreads.all(state)[0]["sender"] -> "kingz"


static func all(state: CareerState) -> Array[Dictionary]:
	## One entry per sender, the ones waiting for an answer first, then by the newest
	## message: {"sender", "messages" (oldest first), "invite" ({} = none), "unread", "stamp"}.
	var by_sender: Dictionary = {}
	for index: int in range(state.feed.size() - 1, -1, -1):
		var post: Dictionary = state.feed[index]
		var thread: Dictionary = _thread(by_sender, str(post.get("outlet", CareerCatalog.GENERAL_NEWS)))
		(thread["messages"] as Array).append(post)
		thread["unread"] = int(thread["unread"]) + int(post_unread(state, index))
		thread["stamp"] = maxi(int(thread["stamp"]), int(post.get("stamp", 0)))
	for invite: Dictionary in state.invites:
		var thread: Dictionary = _thread(by_sender, str(invite.get("outlet", "")))
		if (thread["invite"] as Dictionary).is_empty():
			thread["invite"] = invite
		thread["unread"] = int(thread["unread"]) + 1
	var out: Array[Dictionary] = []
	out.assign(by_sender.values())
	out.sort_custom(_before)
	return out


static func _thread(by_sender: Dictionary, sender: String) -> Dictionary:
	if not by_sender.has(sender):
		by_sender[sender] = {"sender": sender, "messages": [], "invite": {}, "unread": 0, "stamp": 0}
	return by_sender[sender]


static func _before(a: Dictionary, b: Dictionary) -> bool:
	var a_waits: bool = not (a["invite"] as Dictionary).is_empty()
	var b_waits: bool = not (b["invite"] as Dictionary).is_empty()
	if a_waits != b_waits:
		return a_waits
	if int(a["stamp"]) != int(b["stamp"]):
		return int(a["stamp"]) > int(b["stamp"])
	return str(a["sender"]) < str(b["sender"])


static func post_unread(state: CareerState, index: int) -> bool:
	## Posts saved before the "read" flag count as unread while among the newest
	## `unread_feed`.
	var post: Dictionary = state.feed[index]
	return not bool(post["read"]) if post.has("read") else index < state.unread_feed


static func unread_count(state: CareerState) -> int:
	## Unread posts plus messages waiting for an answer: the OFFICE badge.
	var count: int = state.invites.size()
	for index: int in range(state.feed.size()):
		count += int(post_unread(state, index))
	return count


static func waiting_count(state: CareerState) -> int:
	return state.invites.size()


static func mark_read(state: CareerState, sender: String) -> void:
	## Every post of the sender is read (opening the conversation).
	var left: int = 0
	for index: int in range(state.feed.size()):
		var post: Dictionary = state.feed[index]
		var unread: bool = post_unread(state, index) and str(post.get("outlet", "")) != sender
		post["read"] = not unread
		left += int(unread)
	state.unread_feed = left


static func preview(thread: Dictionary) -> String:
	## The line under the sender's name in the list: what waits, or the last message.
	var invite: Dictionary = thread["invite"]
	if not invite.is_empty():
		return str(invite.get("title", ""))
	var messages: Array = thread["messages"]
	return str((messages[-1] as Dictionary).get("text", "")) if not messages.is_empty() else ""


static func stamp_text(stamp: int) -> String:
	## A post's stamp (CareerState.stamp, weeks since the career started) as
	## its date. Example: stamp_text(5) -> "WEEK 2 · FEB 2026"
	var month: int = (stamp / 4) % 12 + 1
	return LocalText.message("WEEK %d · %s %d") % [stamp % 4 + 1, LocalText.message(CareerCalendar.month_name(month)), CareerState.START_YEAR + stamp / 48]
