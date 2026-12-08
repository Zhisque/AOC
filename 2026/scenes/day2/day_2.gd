extends Node2D

var letters
var godot
const let_to_num = {
	'r': 0, 'o': 1, 'y': 2, 'g': 3, 'b': 4, 'v': 5,
}
const Δ = 128
const γ = 220

func _ready() -> void:
	var file = FileAccess.open("res://data/day2.data.txt", FileAccess.READ)
	letters = file.get_as_text().remove_chars('\n')
	file.close()
	godot = load("res://icon.svg")
	var dest_sprites = []
	for c in [Color(1, 0, 0), Color(1, .5, 0), Color(1, 1, 0), Color(0, 1, .2), Color(0, 0, 1), Color(.6, 0, 1)]:
		var sprite = Sprite2D.new()
		sprite.texture = godot
		sprite.modulate = c
		sprite.position = $Destination.position
		sprite.visible = false
		add_child(sprite)
		dest_sprites.append(sprite)
	
	var path_sprites = []
	for p in range(24):
		var sprite = dest_sprites[p % 6].duplicate()
		sprite.visible = true
		sprite.position = Vector2(p * Δ, 0)
		$Path.add_child(sprite)
		path_sprites.append(sprite)
	
	var present_values = []
	var length = 0
	for i in len(letters):
		var nextnum = let_to_num[letters[i]]
		if nextnum not in present_values: present_values.append(nextnum)
		var dx = (nextnum - length % 6 + 5) % 6 + 1
		length += dx
		dest_sprites[nextnum].visible = true
		
		var tween = create_tween()
		tween.tween_property($Path, "position:x", -length * Δ + γ, .05 * dx)
		tween.tween_interval(.1)
		await tween.finished
		
		for s in path_sprites:
			if s.global_position.x < -50:
				s.global_position.x += 24 * Δ
		
		dest_sprites[nextnum].visible = false
		$ProgressBar.value = float(i)/len(letters)
	
	print("Result (part 1): ", length)
	$Label.text += str(length)
	var tween2 = create_tween()
	tween2.tween_property($Label, "modulate:a", 1, .5)
	
	print("Result (part 2): ", (len(letters) - len(present_values) + 1) * 6 + 5*3 + 4*1)
