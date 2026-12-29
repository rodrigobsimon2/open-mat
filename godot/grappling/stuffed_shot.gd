class_name StuffedShot
extends RefCounted
## A takedown attempt the other sprawled on, for as long as nobody leaves the front headlock. The
## fight for it goes on there: when the shooter turns it and comes on top he has his takedown
## (operator 29/12/2026: "quando eu entro na double leg ou qualquer tentativa de queda e o oponente
## defende fazendo o sprawl, se eu quedar ele depois disso são 2 pontos pra mim"). Every scoreboard
## asks it before a change of position and tells it after.
## Example: shot.lands("GROUND_SPRAWLNORMAL", "GROUND_SIDECTRL", 0, 0) -> true for the shooter

## Who shot and was sprawled on (0 blue, 1 red, -1 nobody).
var shooter: int = -1


func lands(previous: String, state: String, initiator: int, top: int) -> bool:
	## Whether going from `previous` to `state` is the shooter finishing his takedown after all.
	return (
		shooter >= 0
		and initiator == shooter
		and top == shooter
		and IbjjfScoring.is_front_headlock(previous)
		and state.begins_with("GROUND_")
		and not IbjjfScoring.is_front_headlock(state)
	)


func note(previous: String, state: String, initiator: int, top: int) -> void:
	## After every settled change of position.
	if not IbjjfScoring.is_front_headlock(state):
		shooter = -1
	elif previous.begins_with("GROUND_"):
		shooter = shooter if IbjjfScoring.is_front_headlock(previous) else -1
	elif not previous.begins_with("SUBMIT_"):  # a choke that failed leaves things as they were
		shooter = initiator if initiator != top else -1
