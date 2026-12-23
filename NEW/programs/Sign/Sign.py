import math

from Program import Program
from Command import Command
from Color import Color

SNAKE_CYCLE_DURATION = 0.5


class SignMode:
	LEFT = 0
	RIGHT = 1
	HAZARD = 2
	STOP = 3
	GO = 4


SIGN_MODE_COUNT = 5


class Sign(Program):
	def __init__(self):
		super().__init__()
		self.mode = SignMode.LEFT
		self.snake_phase = 0.0

	def set_mode(self, m):
		self.mode = m
		self.snake_phase = 0.0

	def play_click(self):
		pass

	def render_sweep_zone(self, start_index, width, near_edge_is_high):
		lit_count = math.floor(self.snake_phase * width)
		for i in range(width):
			dist_from_near = width - 1 - i if near_edge_is_high else i
			self.pixels[start_index + i] = Color.ORANGE if dist_from_near < lit_count else Color.BLACK

	def loop(self):
		animated = self.mode in (SignMode.LEFT, SignMode.RIGHT, SignMode.HAZARD)
		if animated:
			self.snake_phase += self.delta / SNAKE_CYCLE_DURATION / 1000000
			if self.snake_phase >= 1.0:
				self.snake_phase -= 1.0
				self.play_click()
		else:
			self.snake_phase = 0.0

		if self.mode == SignMode.LEFT:
			self.render_sweep_zone(0, self.resolution, True)
		elif self.mode == SignMode.RIGHT:
			self.render_sweep_zone(0, self.resolution, False)
		elif self.mode == SignMode.HAZARD:
			half = self.resolution // 2
			self.render_sweep_zone(0, half, True)
			self.render_sweep_zone(half, self.resolution - half, False)
		elif self.mode == SignMode.STOP:
			for i in range(self.resolution):
				self.pixels[i] = Color.RED
		elif self.mode == SignMode.GO:
			for i in range(self.resolution):
				self.pixels[i] = Color.GREEN

	def command(self, command):
		if command in (Command.RIGHT_PRESS, Command.DOWN_PRESS):
			if self.mode < SIGN_MODE_COUNT - 1:
				self.set_mode(self.mode + 1)
		elif command in (Command.LEFT_PRESS, Command.UP_PRESS):
			if self.mode > 0:
				self.set_mode(self.mode - 1)
