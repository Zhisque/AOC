extends Node2D

var pseed: String
var pstart: int
var plen: int

func step_of_kth(k):
	return 1 + max(-1, int(.5 * (-1 + sqrt(1 + 8 * (k - 1 - len(pseed))))))
func step_len(i):
	return len(pseed) + int(.5 * i * (i + 1))

func get_pwd():
	var pwd = ""
	for k in range(pstart, pstart + plen):
		var rem = k
		while true:
			print(rem)
			var i = step_of_kth(rem)
			if i < 1: break
			rem = step_len(i) - rem + i
		pwd += pseed[rem - 1]
	return pwd

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	var file = FileAccess.open("res://data/day8.data.txt", FileAccess.READ)
	var lines = file.get_as_text().split("\n")
	pseed = lines[0].split(" ")[1]
	pstart = int(lines[1].split(" ")[2])
	plen = int(lines[2].split(" ")[2])
	
	print("Result (part 1): ", get_pwd())
	pstart += 100_000_000_000_000
	print("Result (part 2): ", get_pwd())
