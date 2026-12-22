import math

from config import FPS, SAMPLERATE, RESOLUTION
from application import application
from command import Command

SAMPLERATE_INTERVAL = 1000000 / SAMPLERATE
FPS_INTERVAL = 1000000 / FPS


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
		self.pixels = [0] * RESOLUTION
		self.resolution = RESOLUTION

	def init(self):
		self._tck = GETTIME()
		self.time = self._tck
		self._refresh = self._tck
		self.uptime_seconds = 0
		self.uptime_microseconds = 0
		application.time = 0
		application.delta = 0
		application.delay_time = 0
		if application.init:
			application.init()
		self.state = SystemState.APP
		self.paused = False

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
			RENDER()
		if self.state == SystemState.APP and not self.paused:
			application.delta = delta
			application.time = (application.time + delta) & 0xFFFFFFFF
			if application.delay_time > 0:
				if delta >= application.delay_time:
					application.delay_time = 0
				else:
					application.delay_time -= delta
			if application.loop:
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
		if command == Command.POWER_SHORT_PRESS:
			if self.state == SystemState.OFF:
				self.state = SystemState.APP
			elif self.state == SystemState.APP:
				self.state = SystemState.OFF
		elif command == Command.POWER_LONG_PRESS:
			self.init()
		elif command == Command.PLAY_PAUSE_PRESS:
			if self.state == SystemState.APP:
				self.paused = not self.paused
		elif command == Command.MENU_LONG_PRESS:
			if self.state == SystemState.APP and application.init:
				application.init()
		elif command in (
			Command.A_PRESS, Command.A_RELEASE,
			Command.B_PRESS, Command.B_RELEASE,
			Command.C_PRESS, Command.C_RELEASE,
			Command.D_PRESS, Command.D_RELEASE,
			Command.X_PRESS, Command.X_RELEASE,
			Command.Y_PRESS, Command.Y_RELEASE,
			Command.Z_PRESS, Command.Z_RELEASE,
			Command.W_PRESS, Command.W_RELEASE,
			Command.FIRE_PRESS, Command.FIRE_RELEASE,
			Command.FIRE2_PRESS, Command.FIRE2_RELEASE,
			Command.UP_PRESS, Command.UP_RELEASE,
			Command.DOWN_PRESS, Command.DOWN_RELEASE,
			Command.LEFT_PRESS, Command.LEFT_RELEASE,
			Command.RIGHT_PRESS, Command.RIGHT_RELEASE,
			Command.PREV_SHORT_PRESS, Command.PREV_LONG_PRESS,
			Command.NEXT_SHORT_PRESS, Command.NEXT_LONG_PRESS,
		):
			if self.state == SystemState.APP and application.command:
				application.command(command)


kernal = Kernal()
