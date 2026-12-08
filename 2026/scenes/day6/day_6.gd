extends Node2D


# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	var file = FileAccess.open("res://data/day6.data.txt", FileAccess.READ)
	var lines = file.get_as_text().split("\n")
	
	var graph: GraphEdit
