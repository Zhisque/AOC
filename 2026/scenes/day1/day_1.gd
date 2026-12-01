extends Node2D

var bins: Array
var numbers: PackedStringArray
var num_i: int = 0
var godot: Texture2D

const pixel_diff = 10
const kp_line = 114
const kp_col = 13
const down_off = 70

var step = 0

func _ready() -> void:
	var file = FileAccess.open("res://data/day1.data.txt", FileAccess.READ)
	numbers = file.get_as_text().split("\n")
	numbers.erase("")
	file.close()
	godot = load("res://icon.svg")

func _process(_delta: float) -> void:
	if num_i < numbers.size():
		match step:
			0: spawn_godot()
			1: sort.call_deferred(); step += 1
			3: hide_n_mul.call_deferred(); step += 1
	elif $WaitTimer.is_stopped():
		$WaitTimer.start()
		await $WaitTimer.timeout
		num_i = 0
		step += 1

func spawn_godot() -> void:
	var num = int(numbers[num_i])
	num_i += 1
	
	var sprite = Sprite2D.new()
	sprite.texture = godot
	sprite.scale = pixel_diff / 120. * Vector2.ONE
	
	@warning_ignore("integer_division")
	sprite.modulate = Color((num/100)%10/10., (num/10)%10/10., num%10/10., 1.)
	
	var i = bins.find_custom(func(bin): return bin[0] == num)
	if i == -1:
		var inode = Node2D.new()
		inode.name = str(num)
		add_child(inode)
		bins.append([num, 1, inode])
		i = bins.size() - 1
		inode.position = get_destination([i, 0])
	else:
		bins[i][1] += 1
	var coords = [i, bins[i][1] - 1]
	var destination = get_destination(coords)
	bins[i][2].add_child(sprite)
	
	var tween = create_tween()
	tween.tween_property(sprite, "global_position", destination, .2)

func get_destination(coords):
	var line = coords[0]/kp_line
	return Vector2(coords[0] + 1 - kp_line*line, coords[1] + 1 + kp_col*line) * pixel_diff

func find_destination(num):
	var i = bins.find_custom(func(bin): return bin[0] == num)
	return get_destination([i, 0])

func sort():
	var moved = true
	var last_moved = bins.size()
	while moved:
		moved = false
		var ibefore = 0
		var to_advance = [bins[0]]
		for i in range(last_moved - 1):
			var current = bins[i]
			var next = bins[i+1]
			if current[1] < next[1]:
				bins.remove_at(i+1)
				bins.insert(ibefore, next)
				moved = true
				last_moved = i+1
				ibefore += 1
				
				var down_pos = next[2].position + Vector2(0, down_off)
				var big_pos = find_destination(next[0])
				var tween = create_tween()
				tween.tween_property(next[2], "position", down_pos, .02)
				tween.tween_property(next[2], "position", big_pos + Vector2(0, down_off), .05)
				for group in to_advance:
					var small_pos = find_destination(group[0])
					tween.parallel().tween_property(group[2], "position", small_pos, .05)
				tween.tween_property(next[2], "position", big_pos, .02)
				await tween.finished
			elif current[1] > next[1]:
				ibefore = i+1
				to_advance = [next]
			else:
				to_advance.append(next)
	step += 1

func hide_n_mul() -> void:
	var tween = create_tween()
	for i in range(3, bins.size() - 3):
		tween.parallel().tween_property(bins[i][2], "modulate:a", 0, 1)
	
	tween.tween_property(bins[0][2], "position", $Pos1.position - Vector2(0, bins[0][1]/2. * pixel_diff), .5)
	tween.parallel().tween_property(bins[1][2], "position", $Pos2.position - Vector2(0, bins[1][1]/2. * pixel_diff), .5)
	tween.parallel().tween_property(bins[2][2], "position", $Pos3.position - Vector2(0, bins[2][1]/2. * pixel_diff), .5)
	tween.parallel().tween_property(bins[-1][2], "position", $Pos4.position - Vector2(0, bins[-1][1]/2. * pixel_diff), .5)
	tween.parallel().tween_property(bins[-2][2], "position", $Pos5.position - Vector2(0, bins[-2][1]/2. * pixel_diff), .5)
	tween.parallel().tween_property(bins[-3][2], "position", $Pos6.position - Vector2(0, bins[-3][1]/2. * pixel_diff), .5)
	
	var res1 = bins[0][0] * bins[1][0] * bins[2][0]
	print("Result (part 1): ", res1)
	$Label.text += str(res1)
	tween.tween_property($Label, "modulate:a", 1., .5)
	
	var res2 = bins[-1][0] * bins[-2][0] * bins[-3][0]
	print("Result (part 2): ", res2)
	$Label2.text += str(res2)
	tween.tween_property($Label2, "modulate:a", 1., .5)
