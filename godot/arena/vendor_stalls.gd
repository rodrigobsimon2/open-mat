class_name VendorStalls
extends RefCounted
## What sells under a vendor canopy (operator, 10/12/2026: "tem de haver
## pessoas nessas tendas vendendo as coisas"): a Tripo sales table with
## folded gear at the front of the tent (inputs/arena_models/merch-table.fbx)
## and a seller standing behind it, facing the mats (+Z of the tent).
## Example: VendorStalls.build(props, [Transform3D(Basis(), Vector3(8.5, 0, -18.8))])

const TABLE_SIZE: Vector3 = Vector3(1.8, 0.94, 0.87)
const TABLE_FRONT_M: float = 0.9
const SELLER_BACK_M: float = 0.1
const SELLERS: PackedStringArray = ["coach_3", "coach_6", "coach_2", "coach_5"]
## Turn that puts the model's front on +Z.
const MODEL_HEADING: float = PI * 0.5

## What the sellers do behind the table, one after the other (Quaternius loops).
const SELLING: PackedStringArray = ["UA_INTERACT", "UA_TALK", "UA_IDLE"]

static func build(root: Node3D, tents: Array[Transform3D]) -> VenueStaff:
	## A table and a seller per tent floor spot; null without tents.
	if tents.is_empty():
		return null
	var tables: Array[Transform3D] = []
	var staff: VenueStaff = VenueStaff.create(root)
	staff.name = "TentVendors"
	for index: int in range(tents.size()):
		var tent: Transform3D = tents[index]
		tables.append(tent.translated_local(Vector3(0, 0, TABLE_FRONT_M)))
		var forward: Vector3 = tent.basis.z
		staff.post(SELLERS[index % SELLERS.size()], tent * Vector3(0, 0, -SELLER_BACK_M), Vector2(forward.x, forward.z), "", SELLING[index % SELLING.size()])
	TripoVenueModel.batch(root, "props/merch-table", "VendorTables", tables, TABLE_SIZE, MODEL_HEADING)
	return staff
