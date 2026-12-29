class_name PracticeChecklist
extends RefCounted
## What is done and what is missing of a position's commands in the complete course of Learn to Play
## (PracticePositions). A command counts when its move arrives; a submission, when it is locked in
## (operator 29/12/2026: "ao encaixar").
## Example, each tick: var keys: String = checklist.follow(arena)  # "L1 + RS ↑" once it lands

var rows: Array[Dictionary] = []
var made: PackedStringArray = []
var _place: String = ""
var _serial: int = -1
var _doing: String = ""
var _going_to: String = ""


func _init(lesson: Dictionary, already: PackedStringArray, loadout: MoveLoadout = null) -> void:
	rows = PracticePositions.rows(lesson, loadout)
	_place = str(lesson["id"])
	for row: Dictionary in rows:
		if str(row["keys"]) in already:
			made.append(str(row["keys"]))


func next() -> Dictionary:
	## The first one missing, {} when there is none.
	for row: Dictionary in rows:
		if str(row["keys"]) not in made:
			return row
	return {}


func forget(arena: GrapplingArena) -> void:
	## The pair was put back: what was under way does not count.
	_serial = arena.transition_serial
	_doing = ""


func follow(arena: GrapplingArena) -> String:
	## The command whose move has just arrived, "" the rest of the time.
	if arena.is_transitioning:
		if arena.transition_serial != _serial:
			_serial = arena.transition_serial
			_doing = _command_of(arena)
		_going_to = arena.pending_state
		return ""
	var landed: String = _doing if arena.state_machine.current_state == _going_to else ""
	_doing = ""
	return landed


func _command_of(arena: GrapplingArena) -> String:
	var from: String = MoveTable.place(arena.pending_from, arena.actor_track(false))
	if arena.transition_by_red or from != _place:
		return ""
	for row: Dictionary in rows:
		if row["slot"] == arena.pending_slot:
			return str(row["keys"])
	return ""
