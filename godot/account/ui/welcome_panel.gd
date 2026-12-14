class_name WelcomePanel
extends AccountPanel
## The first screen with an account service (plan v4, section 1): sign in,
## create an account or play offline. Shown until the player answers once;
## OPTIONS -> Account stays available afterwards.


static func due(state: AccountState = null) -> bool:
	## True when there is a server, no link and no earlier answer.
	if not AccountConfig.configured():
		return false
	var saved: AccountState = state if state != null else AccountState.load_from()
	return not saved.linked() and not saved.welcomed


func open() -> void:
	if client.state.linked():
		back_label = "Continue"
		show_state("Account", LocalText.message("Linked as %s.") % client.state.username, [])
		return
	back_label = "Play offline"
	show_state("Account", LocalText.message("An account lets your phone scan your face into the game. You finish signing in on the phone."),
		[["Sign in", link_phone], ["Create account", link_phone]])


func close() -> void:
	client.state.welcomed = true
	client.state.save()
	super.close()
