import math

from config import RESOLUTION


class App:
	def __init__(self):
		self.time = 0
		self.delta = 0
		self.pixels = [0] * RESOLUTION
		self.resolution = RESOLUTION

	def loop(self):
		pass

	def command(self, command):
		pass

	def clear(self):
		for i in range(self.resolution):
			self.pixels[i] = 0

	def seed(self, x):
		pass

	def rnd(self):
		pass

	def abs(self, x):
		return abs(x)

	def floor(self, x):
		return math.floor(x)

	def ceil(self, x):
		return math.ceil(x)

	def trunc(self, x):
		return math.trunc(x)

	def round(self, x):
		return round(x)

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
