extends Control

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	var dir = DirAccess.open("res://scenes")
	dir.list_dir_begin()
	for subdir: String in dir.get_directories():
		if subdir.substr(0, 3) == "day":
			var day = subdir[3]
			var button = Button.new()
			button.text = "Day " + day
			button.custom_minimum_size = Vector2(250, 40)
			button.connect("pressed", func(): get_tree().change_scene_to_file("res://scenes/day" + day + "/day_" + day + ".tscn"))
			$ScrollContainer/VBoxContainer.add_child(button)
