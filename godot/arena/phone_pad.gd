class_name PhonePad
extends Node
## One opt-in LAN controller. The browser gets only the controller page. The
## random fragment in the QR is sent as the first WebSocket frame, never in HTTP.
signal linked

const DEVICE := 15
const FULL_CONTROLS := &"phone_full_controls"
const PAGE := "res://assets/phone/controller.html"
const BUTTONS := ["cross", "circle", "square", "triangle", "l1", "r1", "l2", "r2",
	"l3", "r3", "options", "dpad_up", "dpad_down", "dpad_left", "dpad_right"]
const TIMEOUT_MS := 1200
const MAX_PENDING := 4
const PAGE_PORT := 41357
static var left := Vector2.ZERO
static var right := Vector2.ZERO
static var mask := 0

var address := ""
var paired := false
var _key := ""
var pairing_code := ""
var _attempts := 0
var _http := TCPServer.new()
var _socket := TCPServer.new()
var _response := PackedByteArray()
var _requests: Array[Request] = []
var _clients: Array[Client] = []
var _player: Client
var _input_pending := false


class Request:
	var peer: StreamPeerTCP
	var received := PackedByteArray()
	var sent := 0
	var accepted := false
	var expires := Time.get_ticks_msec() + 4000


class Client:
	var ws := WebSocketPeer.new()
	var ack_due := 0
	var layout := ""
	var haptics := -1
	var expires := Time.get_ticks_msec() + 4000


func _ready() -> void:
	process_mode = Node.PROCESS_MODE_ALWAYS
	process_physics_priority = -90
	set_physics_process(false)


static func addresses() -> PackedStringArray:
	var result := PackedStringArray()
	for ip in IP.get_local_addresses():
		var parts := ip.split(".")
		if parts.size() != 4 or ":" in ip:
			continue
		if ip.begins_with("192.168."):
			result.insert(0, ip)
		elif parts[0] == "10" or (parts[0] == "172" and int(parts[1]) in range(16, 32)):
			result.append(ip)
	return result


func start(ip: String) -> bool:
	stop()
	if ip != "127.0.0.1" and ip not in addresses():
		return false
	# Home Screen bookmarks need a stable URL. Tests use ephemeral ports.
	var port := 0 if ip == "127.0.0.1" else PAGE_PORT
	if _http.listen(port, ip) != OK or _socket.listen(0, ip) != OK:
		stop()
		return false
	address = ip
	_key = Crypto.new().generate_random_bytes(16).hex_encode()
	var page := FileAccess.get_file_as_string(PAGE)
	if page.is_empty():
		stop()
		return false
	var logo := load("res://assets/presentation/open-mat-pause-logo.png") as Texture2D
	var png := logo.get_image().save_png_to_buffer()
	page = page.replace("__LOGO__", Marshalls.raw_to_base64(png))
	page = page.replace("__PORT__", str(_socket.get_local_port()))
	page = page.replace("__BUTTONS__", JSON.stringify(BUTTONS))
	page = page.replace("__LANG__", "pt-BR" if TranslationServer.get_locale().begins_with("pt") else "en")
	var body := page.to_utf8_buffer()
	var header := "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nConnection: close\r\n"
	header += "Cache-Control: no-store\r\nReferrer-Policy: no-referrer\r\nX-Frame-Options: DENY\r\n"
	header += "Content-Security-Policy: default-src 'none'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; img-src data:; connect-src ws://%s:%d; frame-ancestors 'none'\r\n" % [ip, _socket.get_local_port()]
	_response = (header + "Content-Length: %d\r\n\r\n" % body.size()).to_ascii_buffer()
	_response.append_array(body)
	set_physics_process(true)
	return true


func url() -> String:
	return "http://%s:%d/#%s" % [address, _http.get_local_port(), _key] if address != "" else ""


func show_code(visible: bool) -> void:
	# Only the pairing screen enables the short code. A Home Screen app
	# does not share Safari's session storage.
	pairing_code = ""
	_attempts = 0
	if visible and address != "" and not connected():
		var random := Crypto.new().generate_random_bytes(4).decode_u32(0)
		pairing_code = "%06d" % (random % 1000000)


func stop() -> void:
	set_physics_process(false)
	_http.stop()
	_socket.stop()
	_requests.clear()
	for client in _clients:
		client.ws.close(-1)
	_clients.clear()
	_player = null
	address = ""
	_key = ""
	show_code(false)
	paired = false
	_response.clear()
	apply(0, Vector2.ZERO, Vector2.ZERO)


func _exit_tree() -> void:
	stop()


func _physics_process(_delta: float) -> void:
	var now := Time.get_ticks_msec()
	if _requests.size() < MAX_PENDING and _http.is_connection_available():
		var request := Request.new()
		request.peer = _http.take_connection()
		_requests.append(request)
	for request in _requests.duplicate():
		if now > request.expires or _serve(request):
			_requests.erase(request)
	if _clients.size() < MAX_PENDING and _socket.is_connection_available():
		var stream := _socket.take_connection()
		stream.set_no_delay(true)
		var client := Client.new()
		client.ws.inbound_buffer_size = 4096
		client.ws.max_queued_packets = 32
		if client.ws.accept_stream(stream) == OK:
			_clients.append(client)
	for client in _clients.duplicate():
		if now > client.expires or not _poll(client, now):
			client.ws.close(-1)
			_clients.erase(client)
			if _player == client:
				_player = null
				apply(0, Vector2.ZERO, Vector2.ZERO)
	# Input.parse_input_event buffers trigger/button actions. Deliver them
	# before ArenaControls consumes this tick's right-stick gesture.
	if _input_pending:
		_input_pending = false
		Input.flush_buffered_events()
	if connected():
		_sync_controls(_player)


func _layout() -> String:
	var tree := get_tree()
	if tree.paused:
		return "menu"
	var pause := tree.get_first_node_in_group(KeyboardPad.GROUP_PLAY) as PauseMenu
	if pause != null and pause.arena != null:
		var arena := pause.arena
		if arena.bout_finished or arena.interval or (arena.intro != null and arena.intro.active()):
			return "menu"
		# Lessons also use the D-pad to pick drills.
		return "practice" if arena.practice else "fight"
	for screen in tree.get_nodes_in_group(FULL_CONTROLS):
		if screen.is_visible_in_tree():
			return "full"
	return "menu"


func _sync_controls(client: Client) -> void:
	var layout := _layout()
	if layout != client.layout and client.ws.send_text("layout:" + layout) == OK:
		client.layout = layout
	var enabled := int(GamePreferences.vibration)
	if enabled != client.haptics and client.ws.send_text("vibration:" + str(enabled)) == OK:
		client.haptics = enabled


func defense_feedback(reversal: bool) -> void:
	if connected():
		_player.ws.send_text("reversal" if reversal else "block")


func _serve(request: Request) -> bool:
	var peer := request.peer
	peer.poll()
	if peer.get_status() != StreamPeerTCP.STATUS_CONNECTED:
		return true
	if not request.accepted:
		var size := peer.get_available_bytes()
		if size + request.received.size() > 8192:
			return true
		if size == 0:
			return false
		var part := peer.get_partial_data(size)
		if part[0] != OK:
			return true
		request.received.append_array(part[1])
		var header := request.received.get_string_from_ascii()
		if not "\r\n\r\n" in header:
			return false
		if not header.begins_with("GET / HTTP/1.") or not ("\r\nhost: %s:%d\r\n" % [address, _http.get_local_port()]) in header.to_lower():
			return true
		request.accepted = true
	var output := peer.put_partial_data(_response.slice(request.sent))
	request.sent += int(output[1])
	return output[0] != OK or request.sent == _response.size()


func connected() -> bool:
	return _player != null


func _poll(client: Client, now: int) -> bool:
	var ws := client.ws
	ws.poll()
	if ws.get_ready_state() == WebSocketPeer.STATE_CONNECTING:
		return true
	if ws.get_ready_state() != WebSocketPeer.STATE_OPEN:
		return false
	while ws.get_available_packet_count() > 0:
		var packet := ws.get_packet()
		if _player != client:
			if _player != null or not ws.was_string_packet():
				return false
			if packet != _key.to_ascii_buffer():
				if pairing_code.is_empty() or packet.size() != 6:
					return false
				if packet != pairing_code.to_ascii_buffer():
					_attempts += 1
					if _attempts >= 5:
						show_code(true)
					return false
				ws.send_text("key:" + _key)
			show_code(false)
			_player = client
			paired = true
			ws.send_text("ready")
			linked.emit()
		elif not ws.was_string_packet() and packet.size() == 6:
			if now >= client.ack_due:
				ws.send_text("alive")
				client.ack_due = now + 250
			apply(packet.decode_u16(0) & 0x7fff, _stick(packet, 2), _stick(packet, 4))
		else:
			return false
		client.expires = now + TIMEOUT_MS
	return true


static func _stick(packet: PackedByteArray, offset: int) -> Vector2:
	return (Vector2(packet.decode_s8(offset), packet.decode_s8(offset + 1)) / 127.0).limit_length()


static func pressed(id: String) -> bool:
	var index := BUTTONS.find(id)
	return index >= 0 and (mask & (1 << index)) != 0


func apply(next: int, ls: Vector2, rs: Vector2) -> void:
	if next == mask and ls == left and rs == right:
		return
	_input_pending = true
	var changed := mask ^ next
	mask = next
	var axes := [ls.x, ls.y, rs.x, rs.y]
	var previous := [left.x, left.y, right.x, right.y]
	left = ls
	right = rs
	for axis in 4:
		if axes[axis] != previous[axis]:
			_axis(axis, axes[axis])
	for index in BUTTONS.size():
		if not (changed & (1 << index)):
			continue
		var down := (mask & (1 << index)) != 0
		var id: String = BUTTONS[index]
		if KeyboardPad.TRIGGERS.has(id):
			_axis(KeyboardPad.TRIGGERS[id], float(down))
		else:
			var event := InputEventJoypadButton.new()
			event.device = DEVICE
			event.button_index = KeyboardPad.BUTTONS[id]
			event.pressed = down
			event.pressure = float(down)
			Input.parse_input_event(event)


static func _axis(axis: int, value: float) -> void:
	var event := InputEventJoypadMotion.new()
	event.device = DEVICE
	event.axis = axis as JoyAxis
	event.axis_value = value
	Input.parse_input_event(event)
