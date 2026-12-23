class Audible:
	CHEERING = 0
	BOOING = 1

	def __init__(self, data):
		self.size = len(data)
		self.data = data
