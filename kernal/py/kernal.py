import math

from config import FPS, SAMPLERATE, RESOLUTION
from PhonMaster import phon_master
from Command import Command

SAMPLERATE_INTERVAL = 1000000 / SAMPLERATE
FPS_INTERVAL = 1000000 / FPS


class Kernal:
	class State:
		OFF = 0
		LAUNCHER = 1
		PROGRAM = 2

	class Theme:
		RETRO = 0
		MODERN = 1

	def __init__(self):
		self._tck = 0
		self._refresh = 0
		self.time = 0
		self.delta = 0
		self.uptime_seconds = 0
		self.uptime_microseconds = 0
		self.state = Kernal.State.OFF
		self.paused = False
		self.pixels = [0] * RESOLUTION
		self.resolution = RESOLUTION
		self.program = None
		self.theme = Kernal.Theme.MODERN
		self.bleeps = None
		self.blops = None

	def init(self):
		self._tck = GETTIME()
		self.time = self._tck
		self._refresh = self._tck
		self.uptime_seconds = 0
		self.uptime_microseconds = 0
		if self.program:
			if self.program.destroy:
				self.program.destroy()
			self.program.time = 0
			self.program.delta = 0
			self.program.delay_time = 0
			phon_master.clear()
			if self.program.create:
				self.program.create()
		self.state = Kernal.State.PROGRAM
		self.paused = False

	def loop(self):
		now = GETTIME()
		delta = (now - self._tck) & 0xFFFFFFFF
		self._tck = now
		if self.state != Kernal.State.OFF:
			self.uptime_microseconds += delta
			if self.uptime_microseconds >= 1000000:
				self.uptime_microseconds -= 1000000
				self.uptime_seconds += 1
		if (self._tck - self._refresh) & 0xFFFFFFFF >= FPS_INTERVAL:
			self._refresh = self._tck
			RENDER()
		running = self.state == Kernal.State.PROGRAM and not self.paused and self.program
		before = self.program.time if running else 0
		while True:
			microseconds = self.time % 1000000
			samplerate_step = math.floor(microseconds / SAMPLERATE_INTERVAL)
			while round(samplerate_step * SAMPLERATE_INTERVAL) <= microseconds:
				samplerate_step += 1
			samplerate_time = round(samplerate_step * SAMPLERATE_INTERVAL)
			gap = samplerate_time - microseconds
			if gap > ((self._tck - self.time) & 0xFFFFFFFF):
				break
			self.delta = gap
			self.time = (self.time + gap) & 0xFFFFFFFF
			if running:
				self.program.time = (self.program.time + gap) & 0xFFFFFFFF
				phon_master.render(self.program.time)
			else:
				phon_master.silence()
		if running:
			self.program.delta = (self.program.time - before) & 0xFFFFFFFF
			if self.program.delay_time > 0:
				if self.program.delta >= self.program.delay_time:
					self.program.delay_time = 0
				else:
					self.program.delay_time -= self.program.delta
			self.program.loop()

	def command(self, command):
		if command == Command.POWER_SHORT_PRESS:
			if self.state == Kernal.State.OFF:
				self.state = Kernal.State.PROGRAM
			elif self.state == Kernal.State.PROGRAM:
				self.state = Kernal.State.OFF
		elif command == Command.POWER_LONG_PRESS:
			self.init()
		elif command == Command.PLAY_PAUSE_PRESS:
			if self.state == Kernal.State.PROGRAM:
				self.paused = not self.paused
		elif command == Command.MENU_LONG_PRESS:
			if self.state == Kernal.State.PROGRAM and self.program:
				if self.program.destroy:
					self.program.destroy()
				self.program.time = 0
				self.program.delay_time = 0
				phon_master.clear()
				if self.program.create:
					self.program.create()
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
			if self.state == Kernal.State.PROGRAM and self.program:
				self.program.command(command)


kernal = Kernal()
