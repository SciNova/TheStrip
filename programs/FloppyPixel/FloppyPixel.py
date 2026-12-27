import math

from Game import Game
from Command import Command
from Color import Color


class Bird:
	def __init__(self):
		self.position = 0.0
		self.speed = 0.0

	def boost(self):
		self.speed = 20.0

	def update(self, game):
		self.speed -= 20.0 * game.delta / 1000000
		self.position += self.speed * game.delta / 1000000
		if self.position < 0.0:
			self.position = 0.0
		if self.position > game.resolution - 1.0:
			self.position = game.resolution - 1.0


class Terrain:
	def __init__(self):
		self.height = 0.0
		self.base_height = 0.0
		self.fluctuation = 0.0
		self.speed = 0.0

	def update(self, game):
		self.height += (game.rnd() * 2.0 - 1.0) * self.speed * game.resolution * game.delta / 1000000

		min_h = self.base_height - self.fluctuation * game.resolution
		max_h = self.base_height + self.fluctuation * game.resolution
		if self.height < min_h:
			self.height = min_h
		if self.height > max_h:
			self.height = max_h


class FloppyPixel(Game):
	def __init__(self):
		super().__init__()
		self.bird = Bird()
		self.top_terrain = Terrain()
		self.bottom_terrain = Terrain()

		self.gap = 0.5
		self.gap_position = 0.5
		self.fluctuation = 0.1

		self.bird.position = self.resolution / 2.0

	def loop(self):
		t = self.time / 60000000.0
		if t > 1.0:
			t = 1.0

		self.gap = 0.5 - (0.5 - 0.2) * t
		self.fluctuation = 0.0 + (0.3 - 0.0) * t

		self.top_terrain.fluctuation = 0.0 + (0.15 - 0.0) * t
		self.bottom_terrain.fluctuation = self.top_terrain.fluctuation

		self.top_terrain.speed = 0.1 + (1.0 - 0.1) * t
		self.bottom_terrain.speed = self.top_terrain.speed

		gap_center = self.gap_position * self.resolution
		gap_size = self.gap * self.resolution

		self.top_terrain.base_height = self.resolution - (gap_center + gap_size / 2.0)
		self.bottom_terrain.base_height = gap_center - gap_size / 2.0

		self.top_terrain.update(self)
		self.bottom_terrain.update(self)
		self.bird.update(self)

		for i in range(self.resolution):
			self.pixels[i] = 0x00007F

		top_height = math.floor(self.top_terrain.height + 0.5)
		for i in range(top_height):
			self.pixels[self.resolution - 1 - i] = Color.RED

		bottom_height = math.floor(self.bottom_terrain.height + 0.5)
		for i in range(bottom_height):
			self.pixels[i] = Color.RED

		bird_idx = math.floor(self.bird.position + 0.5)
		if 0 <= bird_idx < self.resolution:
			self.pixels[bird_idx] = Color.YELLOW

	def command(self, command):
		if command in (
			Command.A_PRESS, Command.B_PRESS, Command.C_PRESS, Command.D_PRESS,
			Command.X_PRESS, Command.Y_PRESS, Command.Z_PRESS, Command.W_PRESS,
			Command.FIRE_PRESS, Command.FIRE2_PRESS,
			Command.UP_PRESS, Command.DOWN_PRESS, Command.LEFT_PRESS, Command.RIGHT_PRESS,
		):
			self.bird.boost()
