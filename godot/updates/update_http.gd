class_name UpdateHttp
extends RefCounted
## Blocking GETs for the updater's thread: one connection kept per host, the body handed
## over in pieces as it arrives.
## Example: UpdateHttp.new().read("https://host/file", ["Range: bytes=0-9"], write) -> 206

const WAIT_MSEC: int = 4
const SILENCE_MSEC: int = 20000
const PIECE: int = 256 * 1024

## Set from the main thread to leave at the next piece.
var stopped: bool = false
var _client: HTTPClient = HTTPClient.new()
var _host: String = ""


func read(url: String, headers: PackedStringArray, sink: Callable) -> int:
	## The HTTP status, 0 when the answer did not come whole. Only 2xx bodies reach `sink`.
	var parts: PackedStringArray = split(url)
	if parts.is_empty() or not _connected(parts[0]):
		return 0
	if _client.request(HTTPClient.METHOD_GET, parts[1], headers) != OK or not _until([HTTPClient.STATUS_REQUESTING]):
		_host = ""
		return 0
	var status: int = _client.get_response_code()
	var whole: bool = _body(sink if status >= 200 and status < 300 else Callable())
	if not whole:
		_host = ""
	return status if whole else 0


func json(url: String, headers: PackedStringArray) -> Dictionary:
	## {} unless the answer is a 200 with a JSON object.
	var bytes: PackedByteArray = []
	var status: int = read(url, headers, func(piece: PackedByteArray) -> void: bytes.append_array(piece))
	var found: Variant = JSON.parse_string(bytes.get_string_from_utf8()) if status == 200 else null
	return found if found is Dictionary else {}


static func split(url: String) -> PackedStringArray:
	## [origin, path]. Example: split("https://a.b/c?d") -> ["https://a.b", "/c?d"]
	var at: int = url.find("/", url.find("://") + 3)
	if not (url.begins_with("https://") or url.begins_with("http://")):
		return []
	return [url, "/"] if at < 0 else [url.left(at), url.substr(at)]


func _connected(origin: String) -> bool:
	if _host == origin and _client.get_status() == HTTPClient.STATUS_CONNECTED:
		return true
	_client.close()
	_host = origin
	var name: String = origin.get_slice("://", 1)
	var port: int = int(name.get_slice(":", 1)) if ":" in name else -1
	var tls: TLSOptions = TLSOptions.client() if origin.begins_with("https://") else null
	if _client.connect_to_host(name.get_slice(":", 0), port, tls) != OK:
		return false
	return _until([HTTPClient.STATUS_RESOLVING, HTTPClient.STATUS_CONNECTING]) and _client.get_status() == HTTPClient.STATUS_CONNECTED


func _until(busy: Array) -> bool:
	var limit: int = Time.get_ticks_msec() + SILENCE_MSEC
	while _client.get_status() in busy:
		if stopped or Time.get_ticks_msec() > limit:
			return false
		_client.poll()
		OS.delay_msec(WAIT_MSEC)
	return _client.get_status() in [HTTPClient.STATUS_CONNECTED, HTTPClient.STATUS_BODY]


func _body(sink: Callable) -> bool:
	var expected: int = _client.get_response_body_length()
	var got: int = 0
	var limit: int = Time.get_ticks_msec() + SILENCE_MSEC
	_client.read_chunk_size = PIECE
	while _client.get_status() == HTTPClient.STATUS_BODY:
		_client.poll()
		var piece: PackedByteArray = _client.read_response_body_chunk()
		if stopped or Time.get_ticks_msec() > limit:
			return false
		if piece.is_empty():
			OS.delay_msec(WAIT_MSEC)
			continue
		limit = Time.get_ticks_msec() + SILENCE_MSEC
		got += piece.size()
		if sink.is_valid():
			sink.call(piece)
	return expected < 0 or got == expected
