import math

from Game import Game
from Command import Command


class Player:
	LOW_SIZE = 3
	HIGH_SIZE = 15
	GRAVITY = 4.0
	JUMP_SPEED = 2.828

	def __init__(self):
		self.height = 0.0
		self.speed = 0.0
		self.is_jumping = False

	def jump(self):
		if not self.is_jumping:
			self.is_jumping = True
			self.speed = Player.JUMP_SPEED

	def update(self, game):
		if not self.is_jumping:
			return
		self.speed -= Player.GRAVITY * game.delta / 1000000
		self.height += self.speed * game.delta / 1000000
		if self.height <= 0.0:
			self.height = 0.0
			self.speed = 0.0
			self.is_jumping = False

	def render(self, game):
		size = Player.LOW_SIZE + math.floor(self.height * (Player.HIGH_SIZE - Player.LOW_SIZE))
		if size % 2 == 0:
			size += 1
		color = math.floor(0x99 + (0xFF - 0x99) * self.height) << 8

		start = math.floor(game.resolution * 0.3) - size // 2
		for i in range(start, start + size):
			if 0 <= i < game.resolution:
				game.pixels[i] = color


class Obstacle:
	LOW_SIZE = 1
	HIGH_SIZE = 15

	def __init__(self):
		self.height = 0.0 # 0 = no obstacle

	def render(self, game, position):
		size = Obstacle.LOW_SIZE + math.floor(self.height * (Obstacle.HIGH_SIZE - Obstacle.LOW_SIZE))
		if size % 2 == 0:
			size += 1
		color = math.floor(0x99 + (0xCC - 0x99) * self.height) * 0x010101

		start = position - size // 2
		for i in range(start, start + size):
			if 0 <= i < game.resolution:
				game.pixels[i] = color

		center = game.resolution // 2
		shadow_size = math.floor(abs(position - center) * size / center)
		shadow_start = start + size if position < center else start - shadow_size
		for i in range(shadow_start, shadow_start + shadow_size):
			if 0 <= i < game.resolution:
				game.pixels[i] = 0x333333


class Brontosaurus(Game):
	MIN_GAP = 50
	MAX_GAP = 70
	MIN_HEIGHT = 0.1
	MAX_HEIGHT = 0.5
	SPEED = 30.0

	def __init__(self):
		super().__init__()
		self.player = Player()
		self.obstacles = [Obstacle() for i in range(self.resolution)]
		self.gap = 0
		self.position_remainder = 0.0

	def loop(self):
		self.player.update(self)

		self.position_remainder += Brontosaurus.SPEED * self.delta / 1000000
		while self.position_remainder >= 1.0:
			self.position_remainder -= 1.0

			for i in range(self.resolution - 1):
				self.obstacles[i].height = self.obstacles[i + 1].height
			self.obstacles[self.resolution - 1].height = 0.0

			self.gap -= 1
			if self.gap <= 0:
				self.obstacles[self.resolution - 1].height = Brontosaurus.MIN_HEIGHT + self.rnd() * (Brontosaurus.MAX_HEIGHT - Brontosaurus.MIN_HEIGHT)
				self.gap = Brontosaurus.MIN_GAP + math.floor(self.rnd() * (Brontosaurus.MAX_GAP - Brontosaurus.MIN_GAP + 1))

		self.clear()
		for i in range(self.resolution):
			if self.obstacles[i].height > 0.0:
				self.obstacles[i].render(self, i)
		self.player.render(self)

	def command(self, command):
		if command in (
			Command.A_PRESS, Command.B_PRESS, Command.C_PRESS, Command.D_PRESS,
			Command.X_PRESS, Command.Y_PRESS, Command.Z_PRESS, Command.W_PRESS,
			Command.FIRE_PRESS, Command.FIRE2_PRESS,
			Command.UP_PRESS, Command.DOWN_PRESS, Command.LEFT_PRESS, Command.RIGHT_PRESS,
		):
			self.player.jump()
