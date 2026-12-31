class_name CareerTitleBoutModal
extends CareerModal
## The call for a UFC BJJ title bout: its poster and what taking it costs (operator
## 30/12/2026). Opens in the CALENDAR when the next fight night is for the belt.
## Example: hub.open_modal(CareerTitleBoutModal.create(hub, event))

const POSTER_HEIGHT: float = 760.0

var event: CareerCalendar.CareerEvent
var poster: TitlePoster
var confirm_button: Button


static func create(owner_hub: CareerHub, target: CareerCalendar.CareerEvent) -> CareerTitleBoutModal:
	var modal: CareerTitleBoutModal = CareerTitleBoutModal.new()
	modal.event = target
	modal.setup(owner_hub, "FOR THE BELT", POSTER_HEIGHT * TitlePoster.BASE.x / TitlePoster.BASE.y + 44.0)
	return modal


static func calls(session: CareerSession, event: CareerCalendar.CareerEvent) -> bool:
	## The event is a fight night with the belt on the line.
	return event.invite_only and CareerUfcBjj.title_bout(session.state, session.profile.weight_lbs * CafProfile.LBS_TO_KG)


func build() -> void:
	poster = TitlePoster.create(TitlePoster.facts(hub.session, event), hub.session.profile, POSTER_HEIGHT)
	body.add_child(poster)
	body.add_child(CareerFifa.text(CareerEntryModal.wear_line(), 18, CareerStyle.MUTED, true))
	var hurt: String = CareerInjuryModal.warning(hub.session.state)
	if not hurt.is_empty():
		body.add_child(CareerFifa.wrap(hurt, 18, CareerStyle.ALERT, poster.size.x))
	confirm_button = CareerFifa.option("✕  TAKE THE TITLE BOUT", CareerFifa.CYAN, poster.size.x)
	confirm_button.pressed.connect(_confirm)
	body.add_child(confirm_button)
	body.add_child(CareerFifa.pad_prompt(["✕ SELECT", "○ CANCEL"], 17))


func focus_default() -> void:
	confirm_button.grab_focus()


func _confirm() -> void:
	if hub.session.register(event):
		close()
