from config import UROBOROS_SIZE


class Uroboros:
	def __init__(self):
		self.samples = [0] * UROBOROS_SIZE
		self.head = 0
		self.tail = 0

	def write(self, sample):
		self.samples[self.head] = int(sample * 32767)
		self.head = (self.head + 1) % UROBOROS_SIZE
