class_name CareerMoves
extends RefCounted
## The athlete's moves in the career: the basic ones are his from the first day, the others are
## bought in the STORE with Mat Coins and ask for ratings (MoveCatalog; operator 28/12/2026:
## "deixar no store para comprar animações que pedem por um certo valor nos atributos"). The ratings
## are asked for once, on the day of the purchase. A career from before this has them all.
## Example: CareerMoves.buy(state, profile, "kani_basami")


static func loadout(state: CareerState) -> MoveLoadout:
	return MoveLoadout.of_career(state.moves_owned, state.moves_chosen)


static func owns(state: CareerState, id: String) -> bool:
	return id in state.moves_owned


static func missing(profile: CafProfile, row: Dictionary) -> Dictionary:
	## The ratings he still lacks: {"submission_offense": 75}.
	return MoveCatalog.missing(row, profile.ratings())


static func can_buy(state: CareerState, profile: CafProfile, row: Dictionary) -> bool:
	return (
		not row.is_empty()
		and not owns(state, str(row["id"]))
		and state.cash >= int(row["price"])
		and missing(profile, row).is_empty()
	)


static func buy(state: CareerState, profile: CafProfile, id: String) -> bool:
	## Pays for it and puts it on its command; false when he cannot.
	var row: Dictionary = MoveCatalog.item(id)
	if not can_buy(state, profile, row):
		return false
	state.cash -= int(row["price"])
	var moves: MoveLoadout = loadout(state)
	moves.buy(id)
	state.moves_owned = moves.owned
	return true


static func in_use(state: CareerState, row: Dictionary) -> bool:
	## Whether its command plays only this one.
	return (
		str(state.moves_chosen.get(MoveLoadout.key(row["state"], row["role"], row["input"]), ""))
		== str(row["id"])
	)


static func use(state: CareerState, id: String, on: bool = true) -> void:
	## Puts an owned move on every command it fits, or gives them back to all the ones he has there.
	loadout(state).put(id, on)
