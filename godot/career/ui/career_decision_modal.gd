class_name CareerDecisionModal
extends CareerModal
## Quick decision card of an invite (spec "composicao" §3.5): outlet logo,
## title, description, deadline and two answers — ✕ the first (HUMBLE /
## ACCEPT / SIGN), □ the second (TRASH TALK / DECLINE).
## Sponsor offers show a handshake (operator, 30/11/2026); the other invites
## keep the phone.
## Example: hub.open_modal(CareerDecisionModal.create(hub, invite))

const PHONE_PHOTO: String = "modal-phone.jpg"
const SPONSOR_PHOTO: String = "sponsor-handshake.jpg"

var invite: Dictionary


static func create(owner_hub: CareerHub, entry: Dictionary) -> CareerDecisionModal:
	var modal: CareerDecisionModal = CareerDecisionModal.new()
	modal.invite = entry
	var sponsor: bool = entry.has("sponsor")
	modal.setup(
		owner_hub,
		str(entry["title"]),
		820.0,
		CareerStyle.BLUE,
		SPONSOR_PHOTO if sponsor else ("podcast-studio.webp" if entry.get("kind") == "podcast" else PHONE_PHOTO),
		Vector2(0.5, 0.5) if sponsor else Vector2(0.5, 0.45)
	)
	return modal


func build() -> void:
	var mark: Control = CareerStyle.invite_mark(invite, Vector2(260, 96))
	if mark != null:
		body.add_child(mark)
	if str(invite["kind"]) == "sponsor":
		_sponsor_terms()
	else:
		body.add_child(CareerFifa.wrap(str(invite["desc"]), 20, CareerStyle.TEXT, 780.0))
	if invite["kind"] == "podcast":
		_talk_terms()
	if invite["kind"] == "sponsor_call":
		_commitment_terms()
	body.add_child(CareerFifa.text(LocalText.message("DEADLINE: %d WEEK(S)") % int(invite["weeks_left"]), 17, CareerStyle.AMBER, true))
	var first_label: String = LocalText.message(str(invite["a_label"]))
	var second_label: String = LocalText.message(str(invite["b_label"]))
	var row: HBoxContainer = CareerStyle.hbox(16)
	var first: Button = CareerFifa.option("✕  %s" % first_label, CareerStyle.BLUE, 380.0)
	first.pressed.connect(_answer.bind(true))
	row.add_child(first)
	var second: Button = CareerFifa.option("□  %s" % second_label, CareerStyle.FOCUS, 380.0)
	second.pressed.connect(_answer.bind(false))
	row.add_child(second)
	body.add_child(row)
	body.add_child(CareerFifa.pad_prompt(["✕ %s" % first_label, "□ %s" % second_label, "○ LATER"], 17))


func _talk_terms() -> void:
	## What each way of talking does to the image, the sponsors and the next bout.
	for humble: bool in [true, false]:
		var line: String = "%s: %s" % [LocalText.label("Humble" if humble else "Trash talk"), "; ".join(CareerImage.consequences(hub.session.state, humble))]
		body.add_child(CareerFifa.wrap(line, 18, CareerStyle.MUTED, 780.0))


func _commitment_terms() -> void:
	var kind: String = str(invite["call"])
	var call: Dictionary = hub.session.state.sponsor_commitments.get(invite["id"], {})
	if not call.is_empty():
		var weekday: String = CareerCalendarTab.WEEKDAYS[(int(call["day"]) - 1) % 7]
		var date: String = LocalText.message("%s %d · WEEK %d") % [LocalText.message(weekday), int(call["day"]), int(call["week"])]
		body.add_child(CareerFifa.text(date, 18, CareerStyle.TEXT, true))
		body.add_child(CareerFifa.text(LocalText.message("TAKES %s") % LocalText.message(CareerState.SLOT_TITLES[CareerSponsorAgenda.block_of(call)]), 18, CareerStyle.TEXT, true))
	body.add_child(CareerFifa.text(CareerSponsorship.reward_text(kind), 20, CareerStyle.TEXT, true))
	body.add_child(CareerFifa.text(CareerSponsorship.cost_text(kind), 18, CareerStyle.MUTED, true))


func _sponsor_terms() -> void:
	## Sponsor offers: what the deal pays and what it asks, one line each.
	var entry: Dictionary = CareerCatalog.sponsor(str(invite["sponsor"]))
	for line: PackedStringArray in CareerSponsorship.offer_rows(entry, int(invite.get("monthly", 0))):
		var row: HBoxContainer = CareerStyle.hbox(12)
		var caption: Label = CareerFifa.text(line[0], 17, CareerStyle.MUTED, true)
		caption.custom_minimum_size = Vector2(110.0, 0.0)
		row.add_child(caption)
		row.add_child(CareerFifa.wrap(line[1], 19, CareerStyle.TEXT, 660.0))
		body.add_child(row)
	for rival: String in CareerSponsorship.conflicts(hub.session.state, entry):
		var old: String = str(CareerCatalog.sponsor(rival)["name"])
		var shared: String = " / ".join(CareerSponsorship.niches(entry))
		body.add_child(CareerFifa.text(LocalText.message("CONFLICT: SIGNING ENDS YOUR %s DEAL (%s)") % [old, shared], 17, CareerStyle.AMBER, true))


func secondary() -> void:
	_answer(false)


func _answer(first: bool) -> void:
	var text: String = CareerMedia.resolve_invite(hub.session.state, str(invite["id"]), first)
	hub.session.save()
	if not text.is_empty():
		pass
	close()
