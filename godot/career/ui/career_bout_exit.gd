class_name CareerBoutExit
extends CanvasLayer
## Career bout in the arena: once the bout is over and the post-bout scene has
## played a while, a broadcast bar offers "✕ CONTINUE"; ✕ (or OPTIONS) records
## the result in the career first. A medal opens the event's podium before
## the post-fight summary. The Start menu's quit also lands here.
## Example: CareerBoutExit.install(arena, session)

const PROMPT_DELAY_SECONDS: float = 5.0
## The prompt waits for the handshake that closes the bout (operator 13/12/2026: he was taken
## away "ao invés de levantar, apertar a mão"), or this long if the ceremony never gets there.
const CEREMONY_TIMEOUT_SECONDS: float = 30.0
const PROMPT_PX: float = 760.0
const SHAKE_PROMPT: String = "□  SHAKE HANDS"

var arena: GrapplingArena
var session: CareerSession
var prompt: BroadcastPanel
## "□  SHAKE HANDS" beside the prompt, while the handshake can still be asked for.
var shake_caption: RichTextLabel
var caption: RichTextLabel
var _over_time: float = -1.0
var _done: bool = false


static func install(owner_arena: GrapplingArena, career: CareerSession) -> CareerBoutExit:
	var exit: CareerBoutExit = CareerBoutExit.new()
	exit.name = "CareerBoutExit"
	exit.arena = owner_arena
	exit.session = career
	exit.layer = 20
	owner_arena.add_child(exit)
	return exit


func _ready() -> void:
	PauseMenu.ensure_pad_buttons()
	prompt = BroadcastPanel.new()
	prompt.stripe = BroadcastStyle.RED
	prompt.position = Vector2((1920.0 - PROMPT_PX) * 0.5, 120.0)
	prompt.size = Vector2(PROMPT_PX, 52.0)
	caption = PadGlyphs.rich("✕  CONTINUE", 22, UiTokens.INK, BroadcastStyle.font(true), HORIZONTAL_ALIGNMENT_CENTER)
	caption.fit_content = false
	caption.size = Vector2(PROMPT_PX * 0.5, 52.0)
	shake_caption = PadGlyphs.rich(SHAKE_PROMPT, 22, UiTokens.INK, BroadcastStyle.font(true), HORIZONTAL_ALIGNMENT_CENTER)
	shake_caption.fit_content = false
	shake_caption.size = caption.size
	shake_caption.position = Vector2(PROMPT_PX * 0.5, 0.0)
	prompt.add_child(shake_caption)
	prompt.add_child(caption)
	prompt.visible = false
	add_child(prompt)
	var menu: PauseMenu = arena.get_node_or_null("PauseMenu") as PauseMenu
	if menu != null:
		menu.set_leave("LEAVE FIGHT", forfeit, "FORFEIT? CONFIRM")


func forfeit() -> CareerHub:
	## LEAVE FIGHT on the pause menu (operator 18/12/2026: "leave fight (o que faz o cara
	## perder por desistência)"): a loss by forfeit, and the event is over for him. With
	## the bout already decided it is the same as ✕ CONTINUE.
	if _done:
		return null
	if bout_over():
		return finish()
	_done = true
	session.profile.losses += 1  # the arena only counts a bout that ended (CafProfile.award_bout)
	session.forfeit_rest()
	return _to_hub()


func bout_over() -> bool:
	return arena != null and arena.bout != null and arena.bout.phase == BoutDirector.Phase.OVER


func _process(delta: float) -> void:
	if not bout_over():
		return
	_over_time = maxf(_over_time, 0.0) + delta
	prompt.visible = _over_time >= PROMPT_DELAY_SECONDS and (ceremony_closed() or _over_time >= CEREMONY_TIMEOUT_SECONDS)
	shake_caption.visible = can_shake()
	caption.size.x = PROMPT_PX * (0.5 if shake_caption.visible else 1.0)  # alone, in the middle


func ceremony_closed() -> bool:
	## The fighters stood up, celebrated and the arm was raised (and any handshake ended).
	var ceremony: BoutCeremony = arena.ceremony
	if ceremony == null:
		return true
	return ceremony.closed()


func can_shake() -> bool:
	return arena.ceremony != null and arena.ceremony.can_shake()


func _unhandled_input(event: InputEvent) -> void:
	if prompt.visible and can_shake() and event is InputEventJoypadButton and event.pressed and event.button_index == JOY_BUTTON_X:
		get_viewport().set_input_as_handled()
		arena.ceremony.shake_hands()  # the prompt comes back when the two let go
		return
	if prompt.visible and event.is_action_pressed(&"ui_accept"):
		get_viewport().set_input_as_handled()
		finish()


func result() -> Dictionary:
	## {"won", "method"} for the blue (career) fighter.
	var verdict: Dictionary = arena.bout.result
	var method: String = str(verdict.get("kind", "decision"))
	if method != "submission":
		method = "decision" if method in ["unanimous", "split", "majority", "championship"] else method
	return {"won": int(verdict.get("winner", -1)) == 0, "method": method}


func finish() -> CareerHub:
	if _done:
		return null
	_done = true
	var outcome: Dictionary = result()
	var summary: CareerResults.Summary = session.record_bout(
		bool(outcome["won"]), str(outcome["method"]), maxi(0, arena.caf_points_awarded), arena.bout_stats
	)
	var podium: String = AwardsPodium.skin(arena.event_rules())
	if summary.event_over and summary.placement > 0 and not podium.is_empty():
		CareerPodiumCeremony.start(arena, session, podium)
		return null
	if CareerWarmupLobby.due(session, summary):
		# Operator 13/12/2026: straight to the warm-up area, in this arena, with no career screen in between.
		CareerWarmupLobby.start(session, self, arena)
		return null
	return _to_hub()


func _to_hub() -> CareerHub:
	var hub: CareerHub = CareerHub.create(session, true)
	var tree: SceneTree = get_tree()
	tree.paused = false
	tree.root.add_child(hub)
	tree.current_scene = hub
	arena.queue_free()
	return hub
