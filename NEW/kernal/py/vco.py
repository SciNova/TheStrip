import math

from config import SAMPLERATE
from kernal import kernal

PI = math.pi
FREQUENCY_RANGE = 1.0


class WaveformType:
	NONE = 0
	SINUS = 1
	SQUARE = 2
	SAWTOOTH = 3
	NOISE = 4
	WASTOOTH = 5
	NISUS = 6
	SUARQE = 7


class VCO:
	def __init__(self):
		self.frequency = 0
		self.waveform = WaveformType.NONE
		self.control = 0
		self.amount = 0
		self.audio_out = 0
		self._phase = 0
		self._noise = 0

	def render(self):
		freq = self.frequency * (2 ** (self.control * self.amount * FREQUENCY_RANGE))
		self._phase += (freq * 2 * PI) / SAMPLERATE
		if self._phase >= 2 * PI:
			self._phase -= 2 * PI
			if self.waveform == WaveformType.NOISE:
				self._noise = RANDOM() * 2 - 1
		fraction = self._phase / (2 * PI)
		if self.waveform == WaveformType.NONE:
			self.audio_out = 0
		elif self.waveform == WaveformType.SINUS:
			self.audio_out = math.sin(2 * PI * fraction)
		elif self.waveform == WaveformType.SQUARE:
			self.audio_out = 1 if fraction < 0.5 else -1
		elif self.waveform == WaveformType.SAWTOOTH:
			self.audio_out = 2 * fraction - 1
		elif self.waveform == WaveformType.NOISE:
			self.audio_out = self._noise
		elif self.waveform == WaveformType.WASTOOTH:
			self.audio_out = 1 - 2 * fraction
		elif self.waveform == WaveformType.NISUS:
			self.audio_out = -math.sin(2 * PI * fraction)
		elif self.waveform == WaveformType.SUARQE:
			self.audio_out = -1 if fraction < 0.5 else 1
