class_name ArenaInterview
extends CanvasLayer
## The Push Press BJJ interview where it happens, beside the podium (operator 13/12/2026:
## "essas entrevistas pro push press nas arenas precisam ter a hud semelhante ao nba2k", with
## the Mixamo Talking clips): the reporter asks (Talking), the answers open around a countdown
## dial (InterviewWheel) and the athlete answers (Talking 2). Three questions, one after the
## other (CareerInterviewScript; operator 13/12/2026: "aumente as frases, as perguntas, tá
## tudo muito pobre"), each with a humble and a provoking line and what that tone does
## written under it; when the time runs out the answer pointed at is given (the humble one,
## if he never moved). The tone he took most is the one the career hears
## (CareerMedia.answer_interview) once the last answer is given.
## Controls (DualSense only): LS or the D-pad ← → choose, ✕ answers and moves on.
## Example:
##   var talk: ArenaInterview = ArenaInterview.begin(ceremony, session, athlete, reporter)
##   talk.finished.connect(_open_summary)

signal finished

enum Phase { ASK, CHOOSE, REPLY, DONE }

const ASK_CLIP: String = "MX_TALK_1"
const ANSWER_CLIP: String = "MX_TALK_2"
const LISTEN_CLIP: String = "MX_IDLE"
const ASK_SECONDS: float = 3.0
const ANSWER_SECONDS: float = 8.0
const REPLY_SECONDS: float = 4.5
const BLEND_SEC: float = 0.35
const TURN_RAD_PER_SEC: float = 5.0
const CAPTION_WIDTH: float = 1100.0
const SCREEN: Vector2 = Vector2(1920.0, 1080.0)

var session: CareerSession
var athlete: FighterRig
var reporter: FighterRig
var phase: Phase = Phase.ASK
var humble: bool = true
var wheel: InterviewWheel
## The questions and both answers of each (CareerInterviewScript.rounds).
var rounds: Array[Dictionary] = []
var round_index: int = 0
## How many answers were the humble one.
var humble_answers: int = 0
var _caption: Label
var _prompt: RichTextLabel
var _clock: float = 0.0


static func begin(parent: Node, career: CareerSession, athlete_rig: FighterRig, reporter_rig: FighterRig) -> ArenaInterview:
	var talk: ArenaInterview = ArenaInterview.new()
	talk.name = "ArenaInterview"
	talk.layer = 10
	talk.session = career
	talk.athlete = athlete_rig
	talk.reporter = reporter_rig
	parent.add_child(talk)
	return talk


func _ready() -> void:
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(session.event_id)
	var relation := CareerRelations.standing(CareerRelations.of(session.state, session.last_summary.roster_id))
	rounds = CareerInterviewScript.rounds(session.last_summary, event.name if event != null else "", randi(), relation)
	_build_caption(str(rounds[0]["question"]))
	_build_wheel()
	_prompt = PadGlyphs.rich("", UiTokens.BODY, UiTokens.INK, UiTokens.body_font(700), HORIZONTAL_ALIGNMENT_CENTER)
	_prompt.position = Vector2((SCREEN.x - CAPTION_WIDTH) * 0.5, 1000.0)
	_prompt.size = Vector2(CAPTION_WIDTH, 48.0)
	add_child(_prompt)
	PadGlyphs.set_text(_prompt, "✕  CONTINUE")
	reporter.play_clip(ASK_CLIP, true, BLEND_SEC)
	athlete.play_clip(LISTEN_CLIP, true, BLEND_SEC)


func _build_caption(question: String) -> void:
	var plate: PanelContainer = UiTokens.surface(Color(UiTokens.PAPER, 0.92), UiTokens.SPACE_MD)
	plate.position = Vector2((SCREEN.x - CAPTION_WIDTH) * 0.5, 610.0)
	plate.custom_minimum_size = Vector2(CAPTION_WIDTH, 0.0)
	add_child(plate)
	var stack: VBoxContainer = VBoxContainer.new()
	plate.add_child(stack)
	stack.add_child(UiTokens.head(LocalText.label("PUSH PRESS BJJ"), UiTokens.CAPTION, UiTokens.MUTED))
	_caption = UiTokens.wrapped("\"%s\"" % question, UiTokens.LEAD, UiTokens.INK, CAPTION_WIDTH - 2.0 * UiTokens.SPACE_MD)
	stack.add_child(_caption)


func _build_wheel() -> void:
	wheel = InterviewWheel.new()
	wheel.options = [LocalText.label("HUMBLE / RESPECTFUL"), LocalText.label("CALLOUT / TRASH TALK")]
	_fill_notes()
	wheel.position = Vector2((SCREEN.x - InterviewWheel.WHEEL_SIZE.x) * 0.5, 760.0)
	wheel.seconds_left = ANSWER_SECONDS
	wheel.hide()
	add_child(wheel)


func _fill_notes() -> void:
	## Under each plate: the line he would say, then what that tone does.
	var lines: Dictionary = rounds[round_index]
	wheel.notes = [
		"\"%s\"\n%s" % [lines["humble"], "; ".join(CareerImage.consequences(session.state, true))],
		"\"%s\"\n%s" % [lines["callout"], "; ".join(CareerImage.consequences(session.state, false))],
	]


func _process(delta: float) -> void:
	_clock += delta
	_face_each_other(delta)
	match phase:
		Phase.ASK:
			if _clock >= ASK_SECONDS:
				open_wheel()
		Phase.CHOOSE:
			wheel.seconds_left = ANSWER_SECONDS - _clock
			wheel.share = wheel.seconds_left / ANSWER_SECONDS
			wheel.queue_redraw()
			if _clock >= ANSWER_SECONDS:
				answer()
		Phase.REPLY:
			if _clock >= REPLY_SECONDS:
				next_question()


func _face_each_other(delta: float) -> void:
	var gap: Vector3 = reporter.global_position - athlete.global_position
	if Vector2(gap.x, gap.z).length() < 0.1:
		return
	var yaw: float = rotate_toward(athlete.global_rotation.y, atan2(gap.x, gap.z), TURN_RAD_PER_SEC * delta)
	athlete.global_rotation = Vector3(0.0, yaw, 0.0)


func open_wheel() -> void:
	## The question was asked: the answers and the countdown.
	if phase != Phase.ASK:
		return
	phase = Phase.CHOOSE
	_clock = 0.0
	reporter.play_clip(LISTEN_CLIP, true, BLEND_SEC)
	wheel.show()
	wheel.seconds_left = ANSWER_SECONDS
	wheel.share = 1.0
	PadGlyphs.set_text(_prompt, "LS  CHOOSE   ✕  ANSWER")


func choose(humble_answer: bool) -> void:
	## Points the dial at an answer. Example: choose(false)  # the callout
	if phase != Phase.CHOOSE:
		return
	humble = humble_answer
	wheel.selected = 0 if humble else 1
	wheel.queue_redraw()


func answer() -> void:
	## Gives the answer pointed at: he says it. After the last one the interview is posted,
	## in the tone he took most.
	if phase != Phase.CHOOSE:
		return
	phase = Phase.REPLY
	_clock = 0.0
	humble_answers += 1 if humble else 0
	athlete.play_clip(ANSWER_CLIP, true, BLEND_SEC)
	wheel.hide()
	_caption.text = "\"%s\"" % rounds[round_index]["humble" if humble else "callout"]
	PadGlyphs.set_text(_prompt, "✕  CONTINUE")
	if round_index == rounds.size() - 1:
		_post()


func _post() -> void:
	var mostly_humble: bool = humble_answers * 2 > rounds.size()
	session.last_summary.interview_posted = CareerMedia.answer_interview(session.state, session.last_summary, mostly_humble)
	session.save()


func next_question() -> void:
	## After an answer: the reporter asks the next one, or the interview is over.
	if phase != Phase.REPLY:
		return
	if round_index == rounds.size() - 1:
		close()
		return
	round_index += 1
	phase = Phase.ASK
	_clock = 0.0
	humble = true
	wheel.selected = 0
	_fill_notes()
	_caption.text = "\"%s\"" % rounds[round_index]["question"]
	reporter.play_clip(ASK_CLIP, true, BLEND_SEC)
	athlete.play_clip(LISTEN_CLIP, true, BLEND_SEC)
	PadGlyphs.set_text(_prompt, "✕  CONTINUE")


func close() -> void:
	if phase == Phase.DONE:
		return
	phase = Phase.DONE
	finished.emit()


func _unhandled_input(event: InputEvent) -> void:
	if not (event is InputEventJoypadButton or event is InputEventJoypadMotion):
		return
	if event.is_action_pressed(&"ui_left"):
		choose(true)
	elif event.is_action_pressed(&"ui_right"):
		choose(false)
	elif event.is_action_pressed(&"ui_accept"):
		_advance()
	else:
		return
	get_viewport().set_input_as_handled()


func _advance() -> void:
	match phase:
		Phase.ASK:
			open_wheel()
		Phase.CHOOSE:
			answer()
		Phase.REPLY:
			next_question()
