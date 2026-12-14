class_name AccountTransport
extends Node
## One HTTP exchange. Tests replace it with a fake.

const TIMEOUT_SEC: float = 20.0


func send(method: int, url: String, headers: PackedStringArray, body: String) -> Dictionary:
	## {"status": int (0 = no answer), "body": PackedByteArray}
	var request: HTTPRequest = HTTPRequest.new()
	request.timeout = TIMEOUT_SEC
	add_child(request)
	if request.request(url, headers, method, body) != OK:
		request.queue_free()
		return {"status": 0, "body": PackedByteArray()}
	var done: Array = await request.request_completed
	request.queue_free()
	var reached: bool = done[0] == HTTPRequest.RESULT_SUCCESS
	return {"status": int(done[1]) if reached else 0, "body": done[3]}
