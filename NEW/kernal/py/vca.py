VOLUME_RANGE = 1.0


class VCA:
	def __init__(self):
		self.audio_in = 0
		self.control = 0
		self.amount = 0
		self.audio_out = 0

	def render(self):
		gain = 1 + self.control * self.amount * VOLUME_RANGE
		self.audio_out = self.audio_in * gain
