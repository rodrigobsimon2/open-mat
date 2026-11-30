class_name CareerOfficeTab
extends CareerTab
## OFFICE (spec v2 §3.4 / UX §2.4), 48% | 52%:
## - CONTRACTS & SPONSORS: current status, the contract offers with SIGN
##   (exclusivity spelled out), the active sponsors and instructional income;
## - PUSH PRESS BJJ · POST-EVENT INTERVIEW: the last interview and its hype;
## - INBOX & COACH NOTES: invites first (✕ opens the decision card), then the
##   MatFeed posts; ✕ on a post marks it read and updates the global counter.
##   Each post carries its own "read" flag (CareerState.post); posts saved
##   before it count as unread while they are among the newest unread_feed.
## Photos: contract-sign, cj-post-interview. Example: CareerOfficeTab.unread_count(state)

const INBOX_ROWS: int = 6

var offer_buttons: Array[Button] = []
var invite_buttons: Array[Button] = []
var post_buttons: Array[Button] = []


func build() -> void:
	pass


static func post_unread(state: CareerState, index: int) -> bool:
	var post: Dictionary = state.feed[index]
	return not bool(post["read"]) if post.has("read") else index < state.unread_feed


static func unread_count(state: CareerState) -> int:
	## Unread posts plus pending invites: the OFFICE badge and NOTIFICATIONS.
	var count: int = state.invites.size()
	for index: int in range(state.feed.size()):
		count += int(post_unread(state, index))
	return count


static func mark_read(state: CareerState, index: int) -> void:
	for older: int in range(state.feed.size()):
		if not state.feed[older].has("read"):
			state.feed[older]["read"] = not post_unread(state, older)
	state.feed[index]["read"] = true
	var left: int = 0
	for post: Dictionary in state.feed:
		left += int(not bool(post["read"]))
	state.unread_feed = left


func refresh() -> void:
	clear()
	offer_buttons.clear()
	invite_buttons.clear()
	post_buttons.clear()
	var columns: PackedFloat32Array = CareerFifa.split(size.x, [0.48, 0.52])
	var rows: PackedFloat32Array = CareerFifa.split(size.y, [0.52, 0.48])
	var right_x: float = columns[0] + CareerFifa.GAP
	_contracts(Rect2(0.0, 0.0, columns[0], size.y))
	_interview(Rect2(right_x, 0.0, columns[1], rows[0]))
	_inbox(Rect2(right_x, rows[0] + CareerFifa.GAP, columns[1], rows[1]))
	_link_focus()


func focus_default() -> void:
	var first: Array[Button] = invite_buttons + post_buttons + offer_buttons
	if not first.is_empty():
		first[0].grab_focus()


func prompts() -> String:
	return CareerHub.pad_prompts(hub.session.fight_event() != null, "✕ OPEN / SIGN")


func _contracts(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, CareerFifa.DARK)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.photo(tile, "contract-sign.jpg", Rect2(Vector2.ZERO, rect.size), Vector2(0.5, 0.5))
	var overlay: ColorRect = ColorRect.new()
	overlay.color = Color(0.05, 0.07, 0.12, 0.86)
	CareerFifa.place(tile, overlay, Vector2.ZERO, rect.size)
	CareerFifa.place(tile, CareerFifa.title("CONTRACTS & SPONSORS", 44, Color.WHITE), Vector2(24.0, 18.0))
	var status: Control = CareerFifa.panel(Vector2(rect.size.x - 48.0, 48.0), Color(1, 1, 1, 0.07))
	CareerFifa.place(tile, status, Vector2(24.0, 82.0))
	CareerFifa.place(status, CareerFifa.title("CURRENT STATUS:", 22, Color.WHITE, 700), Vector2(14.0, 10.0))
	var value: Label = CareerFifa.title(status_text(state), 22, CareerFifa.CYAN, 700)
	value.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(status, value, Vector2(14.0, 10.0), Vector2(rect.size.x - 76.0, 28.0))
	var y: float = 146.0
	var offers: Array[Dictionary] = CareerMedia.contract_offers(state, hub.session.career_wins())
	for offer: Dictionary in offers:
		offer_buttons.append(_offer(tile, offer, Rect2(24.0, y, rect.size.x - 48.0, 76.0)))
		y += 84.0
	if offers.is_empty() and state.is_free_agent():
		var hint: Label = CareerFifa.body("Contract offers arrive at %s hype with %d+ pro wins (now %s hype · %d wins)." % [CareerHeader._thousands(CareerMedia.CONTRACT_HYPE), CareerMedia.CONTRACT_WINS, CareerHeader._thousands(state.hype), hub.session.career_wins()], 15, CareerFifa.MUTED_LIGHT, 600)
		hint.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		CareerFifa.place(tile, hint, Vector2(24.0, y), Vector2(rect.size.x - 48.0, 0.0))
	_sponsors(tile, rect)


static func status_text(state: CareerState) -> String:
	if state.is_free_agent():
		return "%s · NO CONTRACT (IBJJF OPEN)" % state.athlete_label().to_upper()
	return "%s EXCLUSIVE · %d FIGHTS LEFT" % [state.active_contract["org"], int(state.active_contract.get("fights_left", 0))]


func _offer(tile: Control, offer: Dictionary, rect: Rect2) -> Button:
	var button: Button = CareerFifa.tile(rect.size, Color(0.04, 0.05, 0.09, 0.9))
	CareerFifa.place(tile, button, rect.position, rect.size)
	var accent: ColorRect = ColorRect.new()
	accent.color = CareerFifa.RED
	CareerFifa.place(button, accent, Vector2.ZERO, Vector2(4.0, rect.size.y))
	CareerFifa.place(button, CareerFifa.title(str(offer["org"]), 28, Color.WHITE), Vector2(18.0, 8.0))
	var details: String = "Exclusive · %d Fights · %s / bout · %d months · IBJJF stays open" % [int(offer["fights_left"]), CareerStyle.money(int(offer["show"])), int(offer["months"])]
	CareerFifa.place(button, CareerFifa.body(details, 14, Color.WHITE, 600), Vector2(18.0, 44.0))
	var sign: PanelContainer = CareerFifa.tag("✕ SIGN", CareerFifa.RED, Color.WHITE, 20)
	CareerFifa.place(button, sign, Vector2(rect.size.x - 104.0, 20.0))
	button.pressed.connect(_sign.bind(offer))
	return button


func _sign(offer: Dictionary) -> void:
	CareerMedia.sign_contract(hub.session.state, offer)
	hub.session.save()
	hub.refresh_all()
	focus_default()


func _sponsors(tile: Control, rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var strip: HBoxContainer = CareerFifa.row(8)
	strip.add_child(CareerFifa.title("ACTIVE SPONSORS:", 20, Color.WHITE, 700))
	if state.sponsors.is_empty():
		strip.add_child(CareerFifa.tag("NONE YET · OFFERS ARRIVE IN THE INBOX", CareerFifa.GRAPHITE, CareerFifa.MUTED_LIGHT, 17))
	for slot: String in state.sponsors:
		var sponsor_id: String = str(state.sponsors[slot]["id"])
		var entry: Dictionary = CareerCatalog.sponsor(sponsor_id)
		var deal: String = "%s/MO" % CareerStyle.money(int(entry["monthly"])) if int(entry["monthly"]) > 0 else str(entry.get("perk", "BARTER"))
		strip.add_child(CareerStyle.sponsor_mark(sponsor_id, Vector2(56.0, 28.0)))
		strip.add_child(CareerFifa.tag("%s (%s)" % [str(entry["name"]).to_upper(), deal.to_upper()], CareerFifa.GRAPHITE, Color.WHITE, 17))
	CareerFifa.place(tile, strip, Vector2(24.0, rect.size.y - 92.0), Vector2(rect.size.x - 48.0, 32.0))
	var royalties: int = 0
	for course: Dictionary in state.instructionals_owned:
		royalties += int(course["monthly"])
	var line: String = "INSTRUCTIONALS (BJJ FANATICS): %d · +%s/MO" % [state.instructionals_owned.size(), CareerStyle.money(royalties)]
	CareerFifa.place(tile, CareerFifa.title(line, 18, CareerFifa.MUTED_LIGHT, 700), Vector2(24.0, rect.size.y - 48.0))


static func last_interview(state: CareerState) -> Dictionary:
	for post: Dictionary in state.feed:
		if str(post.get("outlet", "")) == "push_press":
			return post
	return {}


func _interview(rect: Rect2) -> void:
	var tile: Control = CareerFifa.panel(rect.size, Color("#0B0F17"))
	CareerFifa.place(self, tile, rect.position)
	var photo_width: float = rect.size.x * 0.78
	CareerFifa.photo(tile, "cj-post-interview.jpg", Rect2(rect.size.x - photo_width, 0.0, photo_width, rect.size.y), Vector2(0.54, 0.16))
	CareerFifa.gradient(tile, Rect2(0.0, 0.0, rect.size.x * 0.75, rect.size.y), Color("#0B0F17"), Color(0.04, 0.06, 0.09, 0.0), 90.0)
	var post: Dictionary = last_interview(hub.session.state)
	var bottom: VBoxContainer = CareerFifa.column(6)
	bottom.add_child(CareerFifa.title("PUSH PRESS BJJ · POST-EVENT INTERVIEW", 20, CareerFifa.CYAN, 700))
	var width: float = rect.size.x * 0.56
	var headline: Label = CareerFifa.title('"%s"' % str(post["text"]) if not post.is_empty() else "NO INTERVIEW YET", 34, Color.WHITE)
	headline.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	headline.custom_minimum_size = Vector2(width, 0.0)
	headline.max_lines_visible = 3
	bottom.add_child(headline)
	var sub: String = "Reach an event podium to sit down with Push Press BJJ."
	if not post.is_empty():
		sub = "Repercussion on the MatFeed (%s Hype)." % CareerStyle.signed(int(post.get("hype", 0)))
	var sub_label: Label = CareerFifa.title(sub, 24, Color.WHITE, 600, false)
	sub_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	sub_label.custom_minimum_size = Vector2(width, 0.0)
	bottom.add_child(sub_label)
	CareerFifa.place(tile, bottom, Vector2(24.0, rect.size.y * 0.42), Vector2(width, 0.0))


func _inbox(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, CareerFifa.LIGHT)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.place(tile, CareerFifa.title("INBOX & COACH NOTES", 40, CareerFifa.CRIMSON), Vector2(24.0, 14.0))
	var hint: Label = CareerFifa.title("SELECT MESSAGE", 18, CareerFifa.MUTED_DARK, 700)
	hint.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(tile, hint, Vector2(24.0, 26.0), Vector2(rect.size.x - 48.0, 24.0))
	var row_height: float = minf(52.0, (rect.size.y - 84.0) / INBOX_ROWS - 6.0)
	var y: float = 72.0
	var shown: int = 0
	for invite: Dictionary in state.invites:
		if shown >= INBOX_ROWS:
			break
		var title: String = "%s · %d WK LEFT" % [str(invite["title"]), int(invite["weeks_left"])]
		var mark: Control = (
			CareerStyle.sponsor_mark(str(invite["sponsor"]), Vector2(64.0, row_height - 10.0))
			if str(invite.get("kind", "")) == "sponsor"
			else CareerStyle.logo(str(CareerCatalog.OUTLETS.get(str(invite.get("outlet", "")), {}).get("logo", "")), Vector2(64.0, row_height - 10.0))
		)
		invite_buttons.append(_message(tile, Rect2(24.0, y, rect.size.x - 48.0, row_height), title, str(invite.get("desc", "")), true, mark))
		invite_buttons[-1].pressed.connect(_open_invite.bind(invite))
		y += row_height + 6.0
		shown += 1
	for index: int in range(state.feed.size()):
		if shown >= INBOX_ROWS:
			break
		var post: Dictionary = state.feed[index]
		var outlet_entry: Dictionary = CareerCatalog.OUTLETS.get(str(post["outlet"]), {"name": "FEED"})
		var outlet: String = str(outlet_entry["name"])
		var post_mark: Control = CareerStyle.logo(str(outlet_entry.get("logo", "")), Vector2(64.0, row_height - 10.0)) if outlet_entry.has("logo") else null
		post_buttons.append(_message(tile, Rect2(24.0, y, rect.size.x - 48.0, row_height), outlet, str(post["text"]), post_unread(state, index), post_mark))
		post_buttons[-1].pressed.connect(_read.bind(index))
		y += row_height + 6.0
		shown += 1


func _message(tile: Control, rect: Rect2, head: String, text: String, unread: bool, mark: Control = null) -> Button:
	var button: Button = CareerFifa.tile(rect.size, Color.WHITE)
	CareerFifa.place(tile, button, rect.position, rect.size)
	if unread:
		var accent: ColorRect = ColorRect.new()
		accent.color = CareerFifa.CRIMSON
		CareerFifa.place(button, accent, Vector2.ZERO, Vector2(4.0, rect.size.y))
	var inset: float = 16.0
	if mark != null:
		CareerFifa.place(button, mark, Vector2(12.0, 5.0), Vector2(64.0, rect.size.y - 10.0))
		inset = 86.0
	CareerFifa.place(button, CareerFifa.title(head, 17, CareerFifa.CRIMSON if unread else CareerFifa.MUTED_DARK, 700), Vector2(inset, 4.0), Vector2(rect.size.x - inset - 16.0, 20.0))
	var body: Label = CareerFifa.body(text, 14, CareerFifa.GRAPHITE, 600 if unread else 500)
	body.clip_text = true
	body.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	CareerFifa.place(button, body, Vector2(inset, 24.0), Vector2(rect.size.x - inset - 16.0, 20.0))
	return button


func _open_invite(invite: Dictionary) -> void:
	hub.open_modal(CareerDecisionModal.create(hub, invite))


func _read(index: int) -> void:
	mark_read(hub.session.state, index)
	hub.session.save()
	hub.refresh_all()
	if index < post_buttons.size():
		post_buttons[index].grab_focus()


func _link_focus() -> void:
	var inbox: Array[Button] = invite_buttons + post_buttons
	for index: int in range(inbox.size()):
		var up: Control = inbox[index - 1] if index > 0 else inbox[index]
		var down: Control = inbox[index + 1] if index < inbox.size() - 1 else inbox[index]
		CareerCentralTab._neighbours(inbox[index], up, down, offer_buttons[0] if not offer_buttons.is_empty() else null, null)
	for index: int in range(offer_buttons.size()):
		var up: Control = offer_buttons[index - 1] if index > 0 else offer_buttons[index]
		var down: Control = offer_buttons[index + 1] if index < offer_buttons.size() - 1 else offer_buttons[index]
		CareerCentralTab._neighbours(offer_buttons[index], up, down, null, inbox[0] if not inbox.is_empty() else null)
