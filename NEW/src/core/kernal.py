import math
import random

from common import FPS, SAMPLERATE
from application import application
from command import Command

SAMPLERATE_INTERVAL = 1000000 / SAMPLERATE
FPS_INTERVAL = 1000000 / FPS

RESOLUTION = 120


class Pixel:
	def __init__(self):
		self.dummy = 0
		self.r = 0
		self.g = 0
		self.b = 0


class SystemState:
	OFF = 0
	MENU = 1
	APP = 2


class Kernal:
	def __init__(self):
		self._tck = 0
		self._refresh = 0
		self.time = 0
		self.delta = 0
		self.uptime_seconds = 0
		self.uptime_microseconds = 0
		self.state = SystemState.OFF
		self.paused = False
		self.pixels = [Pixel() for _ in range(RESOLUTION)]
		self.resolution = RESOLUTION
		self.seed = 0

	def init(self, seed):
		self._tck = GETTIME()
		self.time = self._tck
		self._refresh = self._tck
		self.uptime_seconds = 0
		self.uptime_microseconds = 0
		self.seed = seed if seed else self._tck
		random.seed(self.seed)
		application.init()
		self.state = SystemState.APP
		self.paused = False

	def rnd(self):
		return random.random()

	def loop(self):
		now = GETTIME()
		delta = (now - self._tck) & 0xFFFFFFFF
		self._tck = now
		if self.state != SystemState.OFF:
			self.uptime_microseconds += delta
			if self.uptime_microseconds >= 1000000:
				self.uptime_microseconds -= 1000000
				self.uptime_seconds += 1
		if (self._tck - self._refresh) & 0xFFFFFFFF >= FPS_INTERVAL:
			self._refresh = self._tck
			# render_pixels()
		if self.state == SystemState.APP and not self.paused:
			application.delta = delta
			application.time = (application.time + delta) & 0xFFFFFFFF
			if application.delay_time > 0:
				if delta >= application.delay_time:
					application.delay_time = 0
				else:
					application.delay_time -= delta
			application.loop()
		while True:
			microseconds = self.time % 1000000
			samplerate_step = math.floor(microseconds / SAMPLERATE_INTERVAL)
			while round(samplerate_step * SAMPLERATE_INTERVAL) <= microseconds:
				samplerate_step += 1
			samplerate_time = round(samplerate_step * SAMPLERATE_INTERVAL)
			gap = samplerate_time - microseconds
			if gap > ((self._tck - self.time) & 0xFFFFFFFF):
				return
			self.delta = gap
			self.time = (self.time + gap) & 0xFFFFFFFF
			# render_audio()

	def command(self, command):
		if command == Command.POWER_RELEASE:
			if self.state == SystemState.OFF:
				self.state = SystemState.APP
			elif self.state == SystemState.APP:
				self.state = SystemState.OFF
		elif command == Command.POWER_HOLD:
			self.init(self.seed)
		elif command == Command.PAUSE_PRESS:
			if self.state == SystemState.APP:
				self.paused = not self.paused
		elif command == Command.MENU_HOLD:
			if self.state == SystemState.APP:
				application.init()


kernal = Kernal()
