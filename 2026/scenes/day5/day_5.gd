extends Node2D

func octal(current):
	var remainder = current
	var power = 0
	var oct = 0
	while remainder > 0:
		oct += (remainder % 8) * (10 ** power)
		power += 1
		remainder /= 8
	return oct


func str_to_lambda(but):
	match len(but):
		3:
			return func(cur): return cur*10 + int(but[1])
		4:
			if but[1] == "*":
				return func(cur): return cur * int(but[2])
			elif but[1] == "/":
				return func(cur): return cur / int(but[2])
			else:
				print("Unknown button: ", but)
		5:
			return func(cur): return octal(cur)
		6:
			if but[2] == "-":
				return func(cur): return int(str(cur).replace(but[1], but[4]))
			elif but[1] == "b":
				return func(cur): return cur / 10
		_:
			print("Unknown button: ", but)

var button_funcs = []

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	var file = FileAccess.open("res://data/day5.data.txt", FileAccess.READ)
	var buttons = file.get_as_text().remove_char(10).split(" ")
	for button in buttons:
		button_funcs.append(str_to_lambda(button))
	
	var done = []
	var todo = [0]
	for _k in range(3):
		for i in len(todo):
			var n = todo.pop_front()
			done.append(n)
			for f in button_funcs:
				var res = f.call(n)
				if res not in done and res not in todo:
					todo.append(res)
	
	var sum = 0
	for num in done:
		sum += num
	for num in todo:
		sum += num
	print("Result (part 1): ", sum)
	
	while len(todo) > 0:
		var n = todo.pop_front()
		done.append(n)
		for f in button_funcs:
			var res = f.call(n)
			if res not in done and res not in todo and res < 10000:
				todo.append(res)
	var sum2 = 0
	for num in done:
		sum2 += num
	print("Result (part 2): ", sum2)
