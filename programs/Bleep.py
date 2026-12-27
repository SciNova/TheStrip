from adsr import Envelope
from vco import WaveformType


class LFODestination:
	PITCH = 0
	VOLUME = 1
	CUTOFF = 2


class Filter:
	def __init__(self, cutoff=0, resonance=0):
		self.cutoff = cutoff # 0 = no filter
		self.resonance = resonance


class LFO:
	def __init__(self, waveform=WaveformType.NONE, frequency=0, destination=LFODestination.PITCH, amount=0):
		self.waveform = waveform
		self.frequency = frequency
		self.destination = destination
		self.amount = amount


class Bleep:
	def __init__(self, waveform, frequency, volume, envelope, filter=None, lfo=None):
		self.waveform = waveform
		self.frequency = frequency
		self.volume = volume
		self.envelope = Envelope()
		self.envelope.__dict__.update(envelope)
		self.filter = filter or Filter()
		self.lfo = lfo or LFO()
