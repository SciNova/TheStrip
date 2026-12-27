from Bleep import Bleep, Filter, LFO, LFODestination
from vco import WaveformType

bleeps = [
	# SUCCESS
	Bleep(WaveformType.SQUARE, 660, 0.4, {'attack': 0, 'decay': 0, 'sustain': 1, 'release': 100000, 'duration': 400000}, None, LFO(WaveformType.SAWTOOTH, 2, LFODestination.PITCH, 0.5)),
	# FAILURE
	Bleep(WaveformType.SQUARE, 220, 0.4, {'attack': 0, 'decay': 0, 'sustain': 1, 'release': 150000, 'duration': 600000}, None, LFO(WaveformType.WASTOOTH, 1.3, LFODestination.PITCH, 0.5)),
	# HIT
	Bleep(WaveformType.SQUARE, 1200, 0.4, {'attack': 0, 'decay': 60000, 'sustain': 0, 'release': 0, 'duration': 60000}),
	# MISS
	Bleep(WaveformType.SQUARE, 160, 0.4, {'attack': 0, 'decay': 0, 'sustain': 1, 'release': 20000, 'duration': 120000}),
	# SPAWN
	Bleep(WaveformType.SINUS, 1800, 0.4, {'attack': 0, 'decay': 60000, 'sustain': 0, 'release': 20000, 'duration': 80000}, None, LFO(WaveformType.SAWTOOTH, 12, LFODestination.PITCH, 0.7)),
	# WARNING
	Bleep(WaveformType.SQUARE, 150, 0.3, {'attack': 0, 'decay': 50000, 'sustain': 0.8, 'release': 50000, 'duration': 400000}, None, LFO(WaveformType.SQUARE, 30, LFODestination.VOLUME, 0.8)),
	# SHOOT
	Bleep(WaveformType.SAWTOOTH, 1200, 0.4, {'attack': 0, 'decay': 50000, 'sustain': 0.3, 'release': 30000, 'duration': 100000}, None, LFO(WaveformType.WASTOOTH, 8, LFODestination.PITCH, 0.9)),
	# EXPLOSION
	Bleep(WaveformType.NOISE, 7000, 0.6, {'attack': 0, 'decay': 700000, 'sustain': 0, 'release': 150000, 'duration': 900000}, Filter(1200, 0.3), LFO(WaveformType.WASTOOTH, 1.1, LFODestination.CUTOFF, 1)),
	# TICK
	Bleep(WaveformType.NOISE, 7000, 0.4, {'attack': 0, 'decay': 10000, 'sustain': 0, 'release': 0, 'duration': 15000}),
	# CHECKPOINT
	Bleep(WaveformType.SINUS, 1700, 0.4, {'attack': 0, 'decay': 300000, 'sustain': 0, 'release': 20000, 'duration': 300000}),
]
