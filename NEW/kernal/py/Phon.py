import math

from config import SAMPLERATE
from adsr import ADSR, Envelope
from vca import VCA
from vcf import VCF
from vco import VCO
from Bleep import LFODestination


class Phon:
	def __init__(self):
		self.start = 0
		self.bleep = None
		self.blop = None

		self.vco = None
		self.lfo = None
		self.vcf = None
		self.vca = None
		self.adsr = None

	def play_bleep(self, bleep, time):
		self.start = time
		self.bleep = bleep
		self.blop = None

		self.vco = VCO()
		self.lfo = VCO()
		self.vcf = VCF()
		self.vca = VCA()
		self.adsr = ADSR()

		self.vco.waveform = bleep.waveform
		self.vco.frequency = bleep.frequency
		self.lfo.waveform = bleep.lfo.waveform
		self.lfo.frequency = bleep.lfo.frequency
		self.vcf.cutoff = bleep.filter.cutoff
		self.vcf.resonance = bleep.filter.resonance
		self.adsr.envelope = Envelope()
		self.adsr.envelope.__dict__.update(bleep.envelope.__dict__)

		if bleep.lfo.destination == LFODestination.PITCH:
			self.vco.amount = bleep.lfo.amount
		elif bleep.lfo.destination == LFODestination.VOLUME:
			self.vca.amount = bleep.lfo.amount
		elif bleep.lfo.destination == LFODestination.CUTOFF:
			self.vcf.amount = bleep.lfo.amount

	def play_blop(self, blop, time):
		self.start = time
		self.bleep = None
		self.blop = blop

	def render(self, time):
		if self.bleep:
			return self._render_bleep((time - self.start) & 0xFFFFFFFF)
		if self.blop:
			return self._render_blop((time - self.start) & 0xFFFFFFFF)
		return 0

	def _render_bleep(self, time):
		envelope = self.adsr.envelope
		if envelope.duration != 0 and time >= envelope.duration + envelope.release:
			self.bleep = None
			return 0

		if self.bleep.lfo.amount != 0:
			self.lfo.render()
		self.vco.control = self.lfo.audio_out
		self.vcf.control = self.lfo.audio_out
		self.vca.control = self.lfo.audio_out

		self.vco.render()
		sample = self.vco.audio_out
		if self.vcf.cutoff != 0:
			self.vcf.audio_in = sample
			self.vcf.render()
			sample = self.vcf.audio_out
		self.adsr.audio_in = sample
		self.adsr.render(time)
		self.vca.audio_in = self.adsr.audio_out
		self.vca.render()
		return self.vca.audio_out * self.bleep.volume

	def _render_blop(self, time):
		position = math.floor(time * SAMPLERATE / 1000000 + 0.5)
		if position >= self.blop.size:
			self.blop = None
			return 0
		value = self.blop.data[position]
		return (value - 65536 if value > 32767 else value) / 32768
