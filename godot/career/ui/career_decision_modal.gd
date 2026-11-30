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
	var sponsor: bool = str(entry.get("kind", "")) == "sponsor"
	modal.setup(
		owner_hub,
		str(entry["title"]).to_upper(),
		820.0,
		CareerStyle.BLUE,
		SPONSOR_PHOTO if sponsor else PHONE_PHOTO,
		Vector2(0.5, 0.5) if sponsor else Vector2(0.5, 0.45)
	)
	return modal


func build() -> void:
	if str(invite["kind"]) == "sponsor":
		body.add_child(CareerStyle.sponsor_mark(str(invite["sponsor"]), Vector2(260.0, 96.0)))
	else:
		var outlet: Dictionary = CareerCatalog.OUTLETS.get(str(invite["outlet"]), {})
		if not outlet.is_empty():
			body.add_child(CareerStyle.logo(str(outlet["logo"]), Vector2(260.0, 80.0)))
	body.add_child(CareerFifa.wrap(str(invite["desc"]), 20, CareerStyle.TEXT, 780.0))
	body.add_child(CareerFifa.text("DEADLINE: %d WEEK(S)" % int(invite["weeks_left"]), 17, CareerStyle.AMBER, true))
	var row: HBoxContainer = CareerStyle.hbox(16)
	var first: Button = CareerFifa.option("✕  %s" % invite["a_label"], CareerStyle.BLUE, 380.0)
	first.pressed.connect(_answer.bind(true))
	row.add_child(first)
	var second: Button = CareerFifa.option("□  %s" % invite["b_label"], CareerStyle.FOCUS, 380.0)
	second.pressed.connect(_answer.bind(false))
	row.add_child(second)
	body.add_child(row)
	body.add_child(CareerFifa.pad_prompt(["✕ %s" % invite["a_label"], "□ %s" % invite["b_label"], "○ LATER"], 17))


func secondary() -> void:
	_answer(false)


func _answer(first: bool) -> void:
	var text: String = CareerMedia.resolve_invite(hub.session.state, str(invite["id"]), first)
	hub.session.save()
	if not text.is_empty():
		pass
	close()
