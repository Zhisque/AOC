extends Node2D

var graph: Dictionary = {}
var grid: Array = []
const fixed: Dictionary = {1: Vector2(47, 30), 2: Vector2(29, 59), 3: Vector2(56, 35)}

func add_line(a, b):
	if graph.has(a):
		graph[a].append(b)
	else:
		graph[a] = [b]
	if graph.has(b):
		graph[b].append(a)
	else:
		graph[b] = [a]

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	var file = FileAccess.open("res://data/day6.data.txt", FileAccess.READ)
	var lines = file.get_as_text().split("\n")
	
	for line in lines:
		if line == "":
			continue
		var l = line.split("-")
		var a = l[0]
		for b in l[1].split(","):
			add_line(int(a), int(b))
	
	var size = int(sqrt(len(graph)))
	for i in size:
		grid.append([])
		for j in size:
			grid[i].append(0)
	
	for k in graph:
		if len(graph[k]) == 2:
			grid[0][0] = k
			grid[0][1] = graph[k][0]
			grid[1][0] = graph[k][1]
			break
	
	var done = [grid[0][0], grid[0][1], grid[1][0]]
	var coordinates = {1: null, 2: null, 3: null, 2026: null}
	for i in range(2, 2*size):
		if i < size+1:
			for k in graph[grid[0][i-1]]:
				if k in done: continue
				if len(graph[k]) < 4 and i < size:
					grid[0][i] = k
					if k in coordinates: coordinates[k] = Vector2(i, 0)
				else:
					grid[1][i-1] = k
					if k in coordinates: coordinates[k] = Vector2(i-1, 1)
				done.append(k)
		
		for j in range(max(1, i - size), min(i, size-1)):
			for k in graph[grid[j][i-j-1]]:
				if k in done: continue
				grid[j+1][i-j-1] = k
				if k in coordinates: coordinates[k] = Vector2(i-j-1, j+1)
				done.append(k)
				break
	
	@warning_ignore("integer_division")
	var center = size/2
	print("Result (part 1): ", grid[center][center])
	
	var mine_to_oc1 = Transform2D(coordinates[2] - coordinates[1], coordinates[3] - coordinates[1], coordinates[1]).affine_inverse()
	var oc1_to_aoc = Transform2D(fixed[2] - fixed[1], fixed[3] - fixed[1], fixed[1])
	var mine_to_aoc = oc1_to_aoc * mine_to_oc1
	var dest = Vector2i(mine_to_aoc * coordinates[2026])
	print("Result (part 2): ", dest.x, ",", dest.y)
