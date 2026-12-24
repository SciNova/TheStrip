import math

from config import POLYPHONY
from Uroboros import Uroboros
from Phon import Phon


class PhonMaster:
	def __init__(self):
		self.program = [Phon() for i in range(POLYPHONY)]
		self.uroboros = Uroboros()

	def play_bleep(self, bleep, time):
		self._next(time).play_bleep(bleep, time)

	def play_blop(self, blop, time):
		self._next(time).play_blop(blop, time)

	def render(self, time):
		total = 0
		for phon in self.program:
			total += phon.render(time)
		self.uroboros.write(math.tanh(total))

	def silence(self):
		self.uroboros.write(0)

	def clear(self):
		for phon in self.program:
			phon.bleep = None
			phon.blop = None

	def _next(self, time):
		oldest = self.program[0]
		for phon in self.program:
			if not phon.bleep and not phon.blop:
				return phon
			if (time - phon.start) & 0xFFFFFFFF > (time - oldest.start) & 0xFFFFFFFF:
				oldest = phon
		return oldest


phon_master = PhonMaster()
