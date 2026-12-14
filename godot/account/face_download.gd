class_name FaceDownload
extends RefCounted
## Fetches a ready capture, checks it and stores it in the cache. Nothing is
## applied here.


static func fetch(client: AccountClient, capture_id: String, root: String = FaceCache.ROOT) -> Dictionary:
	## {"folder": path, "preview": Image} or {"error": text}
	var answer: Dictionary = await client.call_api(HTTPClient.METHOD_GET, "/captures/%s/result" % capture_id)
	if not answer["ok"]:
		return {"error": answer["message"]}
	var manifest: Variant = answer["data"].get("manifest")
	var wrong: String = FaceManifest.error(manifest, capture_id, FaceMesh.version(), FaceMesh.sliders())
	if not wrong.is_empty():
		return {"error": wrong}
	var files: Dictionary = {}
	for key: String in FaceManifest.files_of(manifest):
		var name: String = manifest[key]["file"]
		var link: String = str(answer["data"].get("files", {}).get(name, ""))
		if link.begins_with("/"):
			link = client.server + link
		var reply: Dictionary = await client.transport.send(HTTPClient.METHOD_GET, link, PackedStringArray(), "")
		wrong = "%s: HTTP %d" % [name, reply["status"]] if reply["status"] != 200 else FaceManifest.file_error(manifest, key, reply["body"])
		if not wrong.is_empty():
			return {"error": wrong}
		files[name] = reply["body"]
	var preview: Image = Image.new()
	if preview.load_webp_from_buffer(files[FaceManifest.PREVIEW]) != OK:
		return {"error": "preview is not a WebP image"}
	var folder: String = FaceCache.store(client.state.username, capture_id, manifest, files, root)
	if folder.is_empty():
		return {"error": LocalText.message("Could not write the scan to disk.")}
	return {"folder": folder, "preview": preview}
