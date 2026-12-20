import math

PLASMA_SPEED = 1.8
PLASMA_WARP = 0.35
PLASMA_SCALE = 1.2
PLASMA_COLORS = [[0, 10, 60], [20, 70, 160], [110, 170, 230], [255, 255, 255]]


def _plasma_value(x, t):
	warp = PLASMA_WARP * math.sin(t * 0.31 + x * 0.5)
	v = 0
	v += math.sin(x + warp + t)
	v += math.sin(x * 1.7 - t * 0.8 + 2.1)
	v += math.sin(x * 0.46 + t * 1.6 + 4.0)
	v += math.sin((x + warp) * 2.3 - t * 1.1)
	return v * 0.25


def _plasma_gradient(t):
	clamped = max(0, min(1, t))
	segments = len(PLASMA_COLORS) - 1
	scaled = clamped * segments
	idx = min(segments - 1, math.floor(scaled))
	frac = scaled - idx
	a = PLASMA_COLORS[idx]
	b = PLASMA_COLORS[idx + 1]
	return [
		a[0] + (b[0] - a[0]) * frac,
		a[1] + (b[1] - a[1]) * frac,
		a[2] + (b[2] - a[2]) * frac,
	]


class Application:
	def __init__(self):
		self.time = 0
		self.delta = 0
		self.delay_time = 0
		self.phase = 0.0

	def init(self):
		self.time = 0
		self.delta = 0
		self.delay_time = 0
		self.phase = 0.0

	def loop(self):
		from kernal import kernal

		self.phase += self.delta * 0.000001 * PLASMA_SPEED
		two_pi = math.pi * 2
		for i in range(kernal.resolution):
			x = (i / kernal.resolution) * PLASMA_SCALE * two_pi
			v = _plasma_value(x, self.phase)
			r, g, b = _plasma_gradient((v + 1) * 0.5)
			pixel = kernal.pixels[i]
			pixel.r = round(r)
			pixel.g = round(g)
			pixel.b = round(b)


application = Application()
