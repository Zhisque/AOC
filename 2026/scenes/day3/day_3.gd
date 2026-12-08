extends Node2D

var forest: Array
var h: int
var w: int
var n_squares: int = 0
var total_squares: int = 0

func _ready() -> void:
	var file = FileAccess.open("res://data/day3.data.txt", FileAccess.READ)
	var text = file.get_as_text().split('\n')
	for l in text:
		if len(l) == 0:
			break
		var lane = []
		for c in l:
			lane.append(c == '#')
		forest.append(lane)
	h = len(forest)
	w = len(forest[0])
	
	$Forest.scale *= 5./h
	for y in h:
		for x in w:
			if forest[x][y]:
				$Forest/TileMapLayer.set_cell(Vector2i(x, y), 0, Vector2i.ZERO)
	
	await $Timer.timeout
	for y in h-1:
		for x in w-1:
			if forest[x][y]:
				await search_squares(x, y)
				await search_squares_tilted(x, y)
	
	print("Result (part 1): ", n_squares)
	print("Result (part 2): ", total_squares)

func search_squares(x, y):
	for δ in range(1, min(w - x, h - y)):
		if forest[x + δ][y] and forest[x][y + δ] and forest[x + δ][y + δ]:
			n_squares += 1
			total_squares += 1
			$Label.text = str(n_squares)
			$Label2.text = str(total_squares)
			$"Forest/128px".visible = true
			$"Forest/128px/Square".scale = Vector2.ONE * δ
			$"Forest/128px/Square".rotation = 0
			$"Forest/128px/Square".position = Vector2(x, y)
			await $Timer.timeout

func search_squares_tilted(x, y):
	for δy in range(1, x+1):
		for δx in range(1, min(w - x, h - y - δy)):
			if forest[x + δx][y + δy] and forest[x - δy][y + δx] and forest[x + δx - δy][y + δx + δy]:
				total_squares += 1
				$Label2.text = str(total_squares)
				$"Forest/128px".visible = true
				$"Forest/128px/Square".scale = Vector2.ONE * sqrt(δx**2 + δy**2)
				$"Forest/128px/Square".rotation = atan(float(δy)/δx)
				$"Forest/128px/Square".position = Vector2(x, y)
				await $Timer.timeout
