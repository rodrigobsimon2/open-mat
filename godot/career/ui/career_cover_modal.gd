class_name CareerCoverModal
extends CareerModal
## A magazine cover of the athlete, large (✕ on its conversation in the OFFICE).
## Example: hub.open_modal(CareerCoverModal.create(hub, state.covers[-1]))

const COVER_HEIGHT: float = 800.0

var cover: Dictionary = {}
var page: MagazineCover


static func create(owner_hub: CareerHub, data: Dictionary) -> CareerCoverModal:
	var modal: CareerCoverModal = CareerCoverModal.new()
	modal.cover = data
	var outlet: String = str(CareerCatalog.OUTLETS.get(str(data.get("outlet", "")), {}).get("name", "COVER"))
	modal.setup(owner_hub, outlet, COVER_HEIGHT * MagazineCover.BASE.x / MagazineCover.BASE.y + 44.0)
	return modal


func build() -> void:
	page = MagazineCover.create(cover, hub.session.profile, COVER_HEIGHT)
	body.add_child(page)
	body.add_child(CareerFifa.pad_prompt(["○ BACK"], 17))
