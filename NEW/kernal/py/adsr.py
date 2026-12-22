from kernal import kernal


class Envelope:
	def __init__(self):
		self.attack = 0
		self.decay = 0
		self.sustain = 0
		self.release = 0
		self.duration = 0


class ADSR:
	def __init__(self):
		self.audio_in = 0
		self.start = 0
		self.envelope = Envelope()
		self.audio_out = 0

	def _envelope_value(self, t):
		envelope = self.envelope
		if envelope.attack != 0 and t < envelope.attack:
			return t / envelope.attack
		if envelope.decay != 0 and t < envelope.attack + envelope.decay:
			return 1 - ((t - envelope.attack) / envelope.decay) * (1 - envelope.sustain)
		return envelope.sustain

	def render(self):
		time = (kernal.time - self.start) & 0xFFFFFFFF
		envelope = self.envelope
		if envelope.duration != 0 and time >= envelope.duration:
			release_time = time - envelope.duration
			start_value = self._envelope_value(envelope.duration)
			if envelope.release != 0 and release_time < envelope.release:
				level = start_value * (1 - release_time / envelope.release)
			else:
				level = 0
		else:
			level = self._envelope_value(time)
		self.audio_out = self.audio_in * level

	def release(self):
		self.envelope.duration = (kernal.time - self.start) & 0xFFFFFFFF
