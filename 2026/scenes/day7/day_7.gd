extends Node2D

var locations: Dictionary
var dep_from: Dictionary
var dep_btwn: Dictionary

func set_loc(loc, coords):
	locations[loc] = coords
	if loc in dep_from:
		for next in dep_from[loc]:
			set_loc(next[0], locations[loc] + next[1])
		dep_from.erase(loc)
	if loc in dep_btwn:
		for next in dep_btwn[loc]:
			if next[1] not in dep_btwn:
				set_loc(next[0], (locations[loc] + locations[next[1]])/2)
		dep_btwn.erase(loc)

func save_dep_from(loc, delta, from):
	if dep_from.has(from):
		dep_from[from].append([loc, delta])
	else:
		dep_from[from] = [[loc, delta]]

func save_dep_between(loc, a, b):
	if a not in locations:
		if dep_btwn.has(a):
			dep_btwn[a].append([loc, b])
		else:
			dep_btwn[a] = [[loc, b]]
	if b not in locations:
		if dep_btwn.has(b):
			dep_btwn[b].append([loc, a])
		else:
			dep_btwn[b] = [[loc, a]]

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	var file = FileAccess.open("res://data/day7.data.txt", FileAccess.READ)
	var lines = file.get_as_text().split("\n")
	
	for line in lines:
		if line == "":
			continue
		var words = line.split(" ")
		match len(words):
			4: # At
				var coords = words[3].split(",")
				var cv = Vector2i(int(coords[0]), int(coords[1]))
				set_loc(words[0], cv)
			5: # From
				var coords = words[2].split(",")
				var cv = Vector2i(int(coords[0]), int(coords[1]))
				if words[4] in locations:
					set_loc(words[0], locations[words[4]] + cv)
				else:
					save_dep_from(words[0], cv, words[4])
			6: # Between
				if words[3] in locations and words[5] in locations:
					set_loc(words[0], (locations[words[3]] + locations[words[5]])/2)
				else:
					save_dep_between(words[0], words[3], words[5])
	
	print("Result (part 1): ", locations["SHOVEL"].x, ",", locations["SHOVEL"].y)
	print(dep_from)
