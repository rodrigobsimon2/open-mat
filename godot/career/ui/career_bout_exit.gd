class_name CareerBoutExit
extends CanvasLayer
## Career bout in the arena: once the bout is over and the post-bout scene has
## played a while, a broadcast bar offers "✕ CONTINUE"; ✕ (or OPTIONS) records
## the result in the career first. A medal opens the event's podium before
## the post-fight summary. The Start menu's quit also lands here.
## Example: CareerBoutExit.install(arena, session)

const PROMPT_DELAY_SECONDS: float = 5.0
## The prompt waits for the scenes that close the bout, about 30 s or 40 with the belt (operator
## 13/12/2026: he was taken away "ao invés de levantar, apertar a mão"), or this long if the ceremony never gets there.
const CEREMONY_TIMEOUT_SECONDS: float = 75.0
const PROMPT_PX: float = 1120.0
const SHAKE_PROMPT: String = "□  SHAKE HANDS"

var arena: GrapplingArena
var session: CareerSession
var prompt: BroadcastPanel
## "□  SHAKE HANDS" beside the prompt, while the handshake can still be asked for.
var shake_caption: RichTextLabel
var clap_caption: RichTextLabel
var rally_caption: RichTextLabel
var caption: RichTextLabel
## What the chosen gesture was worth, fading under the prompt.
var toast: GestureToast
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
	caption = _command("✕  CONTINUE")
	shake_caption = _command(SHAKE_PROMPT)
	clap_caption = _command("△  CLAP")
	rally_caption = _command("○  RALLY THE CROWD")
	prompt.visible = false
	add_child(prompt)
	# The game installs this before the arena is in the tree, and the arena only makes its
	# pause menu in its own _ready, after this one: asked here alone, the menu was not
	# there yet and kept QUIT TO MAIN MENU (operator 25/12/2026: "a opção é leave this event
	# ou forfeit fight [...] estamos indo direto pro main menu").
	_claim_pause()
	_claim_pause.call_deferred()


func _claim_pause() -> void:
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
	var ceremony := arena.ceremony
	var optional := ceremony != null and (not ceremony.reaction.is_empty() or (ceremony.handshake != null and ceremony.handshake.shaking))
	var timeout := _over_time >= CEREMONY_TIMEOUT_SECONDS and not optional
	prompt.visible = _over_time >= PROMPT_DELAY_SECONDS and (ceremony_closed() or timeout)
	if prompt.visible:
		_layout_commands()


func ceremony_closed() -> bool:
	## The fighters stood up, celebrated and the arm was raised (and any handshake ended).
	var ceremony: BoutCeremony = arena.ceremony
	if ceremony == null:
		return true
	return ceremony.closed()


func can_shake() -> bool:
	return arena.ceremony != null and arena.ceremony.can_shake()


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
	var highlight: SubmissionHighlight
	if SubmissionHighlight.eligible(outcome.won, outcome.method) and arena.ceremony != null:
		# Leaving by the pause menu can precede the cut after the tap.
		highlight = arena.ceremony.highlight
		highlight.seal(arena)
	var summary: CareerResults.Summary = session.record_bout(
		bool(outcome["won"]), str(outcome["method"]), maxi(0, arena.caf_points_awarded), arena.bout_stats,
		arena.ceremony.gesture if arena.ceremony != null else "", highlight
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


func _command(text: String) -> RichTextLabel:
	var label := PadGlyphs.rich(text, 22, UiTokens.INK, BroadcastStyle.font(true), HORIZONTAL_ALIGNMENT_CENTER)
	label.fit_content = false
	prompt.add_child(label)
	return label


func _layout_commands() -> void:
	shake_caption.visible = can_shake()
	clap_caption.visible = arena.ceremony != null and arena.ceremony.can_react()
	rally_caption.visible = clap_caption.visible
	var count := 1 + int(shake_caption.visible) + 2 * int(clap_caption.visible)
	var width := PROMPT_PX / count
	var x := 0.0
	for label: RichTextLabel in [caption, shake_caption, clap_caption, rally_caption]:
		if label.visible:
			label.position = Vector2(x, 0.0)
			label.size = Vector2(width, 52.0)
			x += width


func _unhandled_input(event: InputEvent) -> void:
	if not prompt.visible:
		return
	if event.is_action_pressed(&"ui_accept"):
		get_viewport().set_input_as_handled()
		finish()
		return
	if not event is InputEventJoypadButton or not event.pressed:
		return
	if can_shake() and event.button_index == JOY_BUTTON_X:
		arena.ceremony.shake_hands()
	elif arena.ceremony != null and arena.ceremony.can_react() and BoutCeremony.REACTIONS.has(event.button_index):
		arena.ceremony.react(event.button_index)
	else:
		return
	say_gesture()
	prompt.hide()
	get_viewport().set_input_as_handled()


func say_gesture() -> void:
	## The gesture's worth, the moment it is chosen (it was a line left in the warm-up).
	var rival: CareerTournament.Entrant = session.cup.next_opponent() if session.cup != null else null
	var gesture: String = arena.ceremony.gesture
	# ponytail: the rapport before the clamp at ±100 and before the bout itself moves it.
	var worth: Vector2i = CareerRelations.gesture_worth(gesture, bool(result()["won"]))
	toast = GestureToast.show_on(self, gesture, worth.x, worth.y, rival != null and not rival.roster_id.is_empty())
