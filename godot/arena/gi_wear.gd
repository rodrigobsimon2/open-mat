class_name GiWear
extends RefCounted
## Who wears which gi (operator 27/12/2026: "um kimono (wagi e calça) preto, um azul e um
## branco acompanhado de uma faixa preta"). At a gi event both athletes wear one, the
## player's the colour he chose with the entry (CareerState.gi_colour) and the rival's
## drawn from his name among the other two, so the pair always reads apart.
## Example: GiWear.rival_colour("Caio Duarte", "white") -> "blue"

const COLOURS: PackedStringArray = ["black", "blue", "white"]
const NAMES: Dictionary[String, String] = {"black": "BLACK", "blue": "BLUE", "white": "WHITE"}


static func valid(colour: String) -> String:
	## A colour there is, the first one for anything else. Example: valid("") -> "black"
	return colour if colour in COLOURS else COLOURS[0]


static func next_colour(colour: String) -> String:
	## Example: next_colour("white") -> "black"
	return COLOURS[(COLOURS.find(valid(colour)) + 1) % COLOURS.size()]


static func rival_colour(rival: String, taken: String) -> String:
	## The rival's gi: always the same one against the same colour of the player's.
	var free: Array = Array(COLOURS).filter(func(colour: String) -> bool: return colour != valid(taken))
	return str(free[absi(hash("%s/gi" % rival)) % free.size()])
