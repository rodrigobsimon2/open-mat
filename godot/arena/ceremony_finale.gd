class_name CeremonyFinale
extends Node3D
## Camera light for the celebration.

const LIGHT_ENERGY: float = 1.6
const LIGHT_ANGLE_DEG: float = 38.0
const LIGHT_RANGE_M: float = 14.0
const LIGHT_COLOR: Color = Color("#fff1e0")

var light: SpotLight3D
var _camera: Camera3D


static func create(parent: Node) -> CeremonyFinale:
	var finale: CeremonyFinale = CeremonyFinale.new()
	finale.name = "CeremonyFinale"
	parent.add_child(finale)
	return finale


func _ready() -> void:
	light = SpotLight3D.new()
	light.name = "CameraLight"
	light.light_color = LIGHT_COLOR
	light.light_energy = LIGHT_ENERGY
	light.spot_angle = LIGHT_ANGLE_DEG
	light.spot_range = LIGHT_RANGE_M
	light.spot_angle_attenuation = 1.2
	light.shadow_enabled = false  # one more shadowed light does not fit the GPU budget
	light.light_specular = 0.6
	light.visible = false
	add_child(light)


func light_from(camera: Camera3D) -> void:
	## Light the scene from `camera` until light_off().
	_camera = camera
	light.visible = camera != null


func light_off() -> void:
	_camera = null
	light.visible = false


func _physics_process(_delta: float) -> void:
	if _camera != null and is_instance_valid(_camera):
		light.global_transform = _camera.global_transform
