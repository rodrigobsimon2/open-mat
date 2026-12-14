class_name AccountIds
extends RefCounted
## Random identifiers and secrets of the account link (plan v4, section 4).


static func uuid() -> String:
	## Example: AccountIds.uuid() -> "6730021d-4f6f-44b8-9ed8-a0394d62dc23"
	var raw: PackedByteArray = Crypto.new().generate_random_bytes(16)
	raw[6] = (raw[6] & 0x0f) | 0x40
	raw[8] = (raw[8] & 0x3f) | 0x80
	var hex: String = raw.hex_encode()
	return "%s-%s-%s-%s-%s" % [hex.substr(0, 8), hex.substr(8, 4), hex.substr(12, 4), hex.substr(16, 4), hex.substr(20)]


static func secret() -> String:
	## 32 random bytes, URL-safe. The server only ever keeps its SHA-256.
	var text: String = Marshalls.raw_to_base64(Crypto.new().generate_random_bytes(32))
	return text.replace("+", "-").replace("/", "_").replace("=", "")
