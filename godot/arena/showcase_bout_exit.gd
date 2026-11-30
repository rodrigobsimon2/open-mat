class_name ShowcaseBoutExit
extends Node
## EVENTS SHOWCASE bout: once the bout is over and the post-fight scene has
## finished (BoutCeremony DONE), go straight back to the title's main menu.
## Operator 30/11/2026: the arena sat waiting for START after a showcase bout.
## The career keeps its own exit (CareerBoutExit, results go to the hub).
## Example: ShowcaseBoutExit.install(arena)

const TITLE_SCENE_PATH: String = "res://arena/title_presentation.tscn"
## The winner's celebration and the walk-off still play after DONE.
const AFTER_CEREMONY_SECONDS: float = 4.0
## Safety net if the ceremony never reaches DONE.
const MAX_OVER_SECONDS: float = 45.0

var arena: GrapplingArena
var _ceremony_done_time: float = 0.0
var _over_time: float = 0.0
var _done: bool = false


static func install(owner_arena: GrapplingArena) -> ShowcaseBoutExit:
	var exit: ShowcaseBoutExit = ShowcaseBoutExit.new()
	exit.name = "ShowcaseBoutExit"
	exit.arena = owner_arena
	owner_arena.add_child(exit)
	return exit


func bout_over() -> bool:
	return arena != null and arena.bout != null and arena.bout.phase == BoutDirector.Phase.OVER


func ceremony_done() -> bool:
	return arena.ceremony == null or arena.ceremony.phase == BoutCeremony.Phase.DONE


func _process(delta: float) -> void:
	advance(delta)


func advance(delta: float) -> void:
	## Count time after the bell; leave once the ceremony is over and settled.
	if _done or not bout_over():
		return
	_over_time += delta
	if ceremony_done():
		_ceremony_done_time += delta
	if _ceremony_done_time >= AFTER_CEREMONY_SECONDS or _over_time >= MAX_OVER_SECONDS:
		back_to_main_menu()


func back_to_main_menu() -> TitlePresentation:
	if _done:
		return null
	_done = true
	var title: TitlePresentation = (load(TITLE_SCENE_PATH) as PackedScene).instantiate() as TitlePresentation
	title.skip_to_main_menu = true
	var tree: SceneTree = get_tree()
	if tree != null:
		tree.paused = false
		tree.root.add_child(title)
		tree.current_scene = title
	arena.queue_free()
	return title
