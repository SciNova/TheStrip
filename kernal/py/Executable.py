import math

from config import RESOLUTION
from kernal import kernal, Kernal
from PhonMaster import phon_master
from Bleep import Bleep


class Executable:
	def __init__(self):
		self.create = None
		self.destroy = None
		self.time = 0
		self.delta = 0
		self.delay_time = 0
		self.pixels = [0] * RESOLUTION
		self.resolution = RESOLUTION

	def loop(self):
		pass

	def command(self, command):
		pass

	def clear(self):
		for i in range(self.resolution):
			self.pixels[i] = 0

	def play(self, sound, blop=None):
		if isinstance(sound, int):
			if kernal.bleeps:
				self.play(kernal.bleeps[sound], kernal.blops[sound] if kernal.blops else None)
		elif isinstance(sound, Bleep):
			if kernal.theme == Kernal.Theme.MODERN and blop:
				self.play(blop)
			else:
				phon_master.play_bleep(sound, self.time)
		elif kernal.theme == Kernal.Theme.MODERN and sound:
			phon_master.play_blop(sound, self.time)

	def seed(self, x):
		SEED(x)

	def rnd(self):
		return RANDOM()

	def hsv_to_rgb(self, h, s, v):
		h = h * 6.0
		i = math.floor(h)
		f = h - i
		p = v * (1.0 - s)
		q = v * (1.0 - f * s)
		t = v * (1.0 - (1.0 - f) * s)
		r, g, b = ((v, t, p), (q, v, p), (p, v, t), (p, q, v), (t, p, v), (v, p, q))[i % 6]
		return (int(r * 255) << 16) | (int(g * 255) << 8) | int(b * 255)

	def abs(self, x):
		return abs(x)

	def floor(self, x):
		return math.floor(x)

	def ceil(self, x):
		return math.ceil(x)

	def trunc(self, x):
		return math.trunc(x)

	def round(self, x):
		whole = math.floor(x)
		return whole + 1 if x - whole >= 0.5 else whole

	def mod(self, x, y):
		return math.fmod(x, y)

	def min(self, x, y):
		return min(x, y)

	def max(self, x, y):
		return max(x, y)

	def hypot(self, x, y):
		return math.hypot(x, y)

	def sin(self, x):
		return math.sin(x)

	def cos(self, x):
		return math.cos(x)

	def tan(self, x):
		return math.tan(x)

	def asin(self, x):
		return math.asin(x)

	def acos(self, x):
		return math.acos(x)

	def atan(self, x):
		return math.atan(x)

	def atan2(self, y, x):
		return math.atan2(y, x)

	def sinh(self, x):
		return math.sinh(x)

	def cosh(self, x):
		return math.cosh(x)

	def tanh(self, x):
		return math.tanh(x)

	def asinh(self, x):
		return math.asinh(x)

	def acosh(self, x):
		return math.acosh(x)

	def atanh(self, x):
		return math.atanh(x)

	def exp(self, x):
		return math.exp(x)

	def log(self, x):
		return math.log(x)

	def log2(self, x):
		return math.log2(x)

	def log10(self, x):
		return math.log10(x)

	def pow(self, x, y):
		return math.pow(x, y)

	def sqrt(self, x):
		return math.sqrt(x)

	def cbrt(self, x):
		return math.copysign(abs(x) ** (1.0 / 3.0), x)
