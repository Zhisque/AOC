extends Node2D

var barcodes
var count = 0

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	var file = FileAccess.open("res://data/day4.data.txt", FileAccess.READ)
	barcodes = file.get_as_text().split("\n")
	barcodes.erase("")
	for barcode in barcodes:
		for i in range(1, len(barcode)+1):
			if can_fold(barcode, i):
				count += i
				break
	print("Result (part 1): ", count)
	
	var barcode = file.get_as_text().remove_char(10)
	for i in range(1, len(barcode)+1):
		if can_fold(barcode, i):
			print("Result (part 2): ", i)
			break

func can_fold(barcode: String, l: int) -> bool:
	var folded = "?".repeat(l)
	for i in range(len(barcode)):
		var a = barcode[i]
		var b = folded[i%l]
		if a != b:
			if a != "?" and b != "?":
				return false
			elif a != "?":
				folded[i%l] = a
	return true
