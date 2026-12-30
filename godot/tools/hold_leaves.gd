class_name HoldLeaves
extends RefCounted
## The stage of a staged hold from which each clip that ends it is played (StagedHold.leaves_from):
## the nearest one where the pair is close to the clip's first pose and neither body has to turn over
## to get there. Part of tools/measure_ufc1_ground.gd.
## Example: HoldLeaves.new(rig, "UG_ARMBAR_GUARD", "A", 1).measure("SUBMIT_ARMBAR_GUARD")
## -> {"ATTEMPT_01": [0, 1, 1, 1, 1, 1], …, "LH060_00": [3, 3, 3, 3, 3, 3], "turned": ["LH060_00"]}

## Nearer than this one stage is as good as another. Calibration, as all below.
const NEAR_M: float = 0.25
## A body turns this far without being noticed, and each degree past it counts as this distance
## (30/12/2026: poses 0.3 m apart had hips 165 degrees apart).
const EASY_TURN_DEG: float = 40.0
const TURN_COST_M: float = 0.005
## What a second on the way to a better stage has to win.
const WALK_COST_M: float = 0.01
## A clip of the game is mirrored to leave a hold only where that wins this much.
const MIRROR_COST_M: float = 0.05
const PARTS: PackedStringArray = ["ATTEMPT_01", "BREAK", "WIN_1", "WIN_2"]
const TRUNK: Array[String] = ["Bip Pelvis", "Bip Spine1", "Bip Head"]

var _rig: FighterRig
var _hold: String
var _track: String
## The side the game's own hold is on, seen from the clips of this one.
var _game_side: int
var _stages: Array[Dictionary] = []


func _init(rig: FighterRig, hold: String, attacker_track: String, game_side: int) -> void:
	_rig = rig
	_hold = hold
	_track = attacker_track
	_game_side = game_side
	for stage: int in StagedHold.STAGES + 1:
		_stages.append(_look("%s_STAGE_%d" % [hold, stage], attacker_track, 1))


func measure(state: String) -> Dictionary:
	var found: Dictionary = {}
	for part: String in PARTS:
		var clip: String = "%s_%s" % [_hold, part]
		if _rig.has_clip(clip + "_A"):
			found[part] = _nearest(_costs(_look(clip, _track, 1)))
	var turned: Array[String] = []
	for way: Dictionary in _game_ways(state):
		var clip: String = str(way["clip"])
		var kept: PackedFloat32Array = _costs(_look(clip, str(way["attacker"]), _game_side * int(way["side"])))
		var other: PackedFloat32Array = _costs(_look(clip, str(way["attacker"]), -_game_side * int(way["side"])))
		if _least(other) < _least(kept) - MIRROR_COST_M:
			turned.append(clip)
		found[clip] = _nearest(other if clip in turned else kept)
	found["turned"] = turned
	return found


## The game's own trades (by the attacker) and escapes (by the defender) out of a hold.
func _game_ways(state: String) -> Array[Dictionary]:
	var ways: Array[Dictionary] = []
	var trades: Dictionary = GrapplingArena._routes_for_track(state, "A")
	for slot: String in trades:
		if slot.begins_with("sub"):
			ways.append(_way(trades[slot], str((trades[slot] as Dictionary).get("blue", "A"))))
	for route: Dictionary in OriginalRoutes.data()["routes"]:
		if route["state"] == state and route["role"] == "B" and route["kind"] == "D" and OriginalRoutes.playable(route):
			var entry: Dictionary = OriginalRoutes.to_entry(route)
			ways.append(_way(entry, GrapplingArena._other_track(str(entry.get("blue", "A")))))
	return ways


func _way(entry: Dictionary, attacker: String) -> Dictionary:
	return {"clip": str(entry["clip"]), "attacker": attacker, "side": int(entry.get("clip_side", 1))}


func _least(costs: PackedFloat32Array) -> float:
	return Array(costs).min()


## Stage -> what it costs to start a clip that begins as `start` from it.
func _costs(start: Dictionary) -> PackedFloat32Array:
	var costs: PackedFloat32Array = []
	for here: Dictionary in _stages:
		var turn: float = maxf(turn_deg(here, start) - EASY_TURN_DEG, 0.0)
		costs.append(maxf(PoseFit.distance(here["points"], start["points"]), NEAR_M) + turn * TURN_COST_M)
	return costs


## Stage the pair is in -> the one to go to, with the way there counted.
func _nearest(costs: PackedFloat32Array) -> Array[int]:
	var chosen: Array[int] = []
	for stage: int in costs.size():
		var best: int = stage
		for goal: int in costs.size():
			if costs[goal] + _walk_cost(stage, goal) < costs[best] + _walk_cost(stage, best) - 0.001:
				best = goal
		chosen.append(best)
	return chosen


func _walk_cost(from: int, to: int) -> float:
	var seconds: float = 0.0
	for crossed: int in range(mini(from, to) + 1, maxi(from, to) + 1):
		seconds += _rig.anim_player.get_animation("%s_ENTER_%d_A" % [_hold, crossed]).length
	return seconds * WALK_COST_M


## The pair in the first frame of a clip, attacker first: PoseFit's points, and of each body the
## trunk's three points and the line of the hips.
func _look(clip: String, attacker: String, side: int) -> Dictionary:
	var trunks: PackedVector3Array = []
	var axes: Array[Vector3] = []
	for track: String in [attacker, GrapplingArena._other_track(attacker)]:
		_rig.pose_clip_at("%s_%s" % [clip, track], false, 0.0)
		for bone: String in TRUNK:
			trunks.append(_rig.get_bone_world_position(bone) * Vector3(side, 1, 1))
		var hips: Vector3 = _rig.get_bone_world_position("Bip R Thigh") - _rig.get_bone_world_position("Bip L Thigh")
		axes.append((trunks[-1] - trunks[-3]).normalized())
		axes.append((hips * Vector3(1, side, side)).normalized())  # mirrored, left is right
	return {"points": PoseFit.pose(_rig, clip, attacker, 0.0, side < 0), "trunks": trunks, "axes": axes}


static func turn_deg(from: Dictionary, to: Dictionary) -> float:
	## How far the trunk or the hips of either body turn, the pairs laid over each other as the arena does.
	var over: Basis = PairedPoseAlignment.fit(to["trunks"], from["trunks"]).basis
	var most: float = 0.0
	for axis: int in (from["axes"] as Array).size():
		most = maxf(most, rad_to_deg((from["axes"][axis] as Vector3).angle_to(over * (to["axes"][axis] as Vector3))))
	return most
