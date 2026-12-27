import math

from config import SAMPLERATE
from vco import FREQUENCY_RANGE

PI = math.pi
RESONANCE_RANGE = 0.98


class VCF:
	def __init__(self):
		self.audio_in = 0
		self.cutoff = 0
		self.resonance = 0
		self.control = 0
		self.amount = 0
		self.audio_out = 0
		self._lp = 0
		self._bp = 0

	def render(self):
		cutoff = self.cutoff * (2 ** (self.control * self.amount * FREQUENCY_RANGE))
		if cutoff < 20:
			cutoff = 20
		if cutoff > SAMPLERATE * 0.22:
			cutoff = SAMPLERATE * 0.22
		resonance = self.resonance * RESONANCE_RANGE
		q = 1 - resonance
		f = (2 * PI * cutoff) / SAMPLERATE
		if f > 1:
			f = 1
		for _ in range(2):
			hp = self.audio_in - self._lp - q * self._bp
			self._bp += f * 0.5 * hp
			self._lp += f * 0.5 * self._bp
		self.audio_out = self._lp
