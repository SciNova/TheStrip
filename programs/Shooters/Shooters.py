import math

from Game import Game
from Command import Command
from Color import Color


class PlayerState:
	IDLE = 0
	AIM_LEFT = 1
	AIM_RIGHT = 2


class ShotState:
	SHOT = 0
	HIT = 1
	DONE = 2


class TargetState:
	ACTIVE = 0
	HIT = 1
	GONE = 2


class FrogState:
	RESTING = 0
	JUMPING = 1


class CatState:
	RESTING = 0
	MOVING = 1


class RatState:
	RESTING = 0
	MOVING = 1


class MonkeyState:
	RESTING = 0
	MOVING = 1


class CrowState:
	RESTING = 0
	FLYING = 1


class Spark:
	def __init__(self, location, velocity):
		self.location = location
		self.velocity = velocity

	def update(self, game, gravity):
		if self.velocity > 0:
			self.velocity = max(0, self.velocity - gravity * game.delta / 1000000)
		elif self.velocity < 0:
			self.velocity = min(0, self.velocity + gravity * game.delta / 1000000)
		self.location += self.velocity * game.delta / 1000000


class Shot:
	SHOT_DURATION = 300000 # microseconds
	SPARK_DURATION = 800000 # microseconds
	SPARK_COUNT = 10
	COLOR = Color.RED

	def __init__(self, game, location):
		self.game = game
		self.location = location
		self.timestamp = game.time
		self.state = ShotState.SHOT
		self.RADIUS = (1.0 / 5.0) * game.resolution
		self.gravity = self.RADIUS / (Shot.SPARK_DURATION / 1000000)
		self.sparks = []

	def _explode(self):
		for i in range(Shot.SPARK_COUNT):
			direction = -1 if self.game.rnd() < 0.5 else 1
			velocity = direction * self.RADIUS / (Shot.SPARK_DURATION / 1000000) * (0.6 + self.game.rnd() * 0.8)
			self.sparks.append(Spark(self.location, velocity))

	def update(self):
		elapsed = (self.game.time - self.timestamp) & 0xFFFFFFFF

		if self.state == ShotState.SHOT and elapsed >= Shot.SHOT_DURATION:
			self.state = ShotState.HIT
			self._explode()

		if self.state == ShotState.HIT:
			for spark in self.sparks:
				spark.update(self.game, self.gravity)
			if elapsed >= Shot.SHOT_DURATION + Shot.SPARK_DURATION:
				self.state = ShotState.DONE

		self.render()

	def render(self):
		if self.state != ShotState.HIT:
			return

		hit_elapsed = ((self.game.time - self.timestamp) & 0xFFFFFFFF) - Shot.SHOT_DURATION
		alpha = max(0, 1.0 - (hit_elapsed / Shot.SPARK_DURATION) ** 2)
		r = math.floor(((Shot.COLOR >> 16) & 0xFF) * alpha)
		g = math.floor(((Shot.COLOR >> 8) & 0xFF) * alpha)
		b = math.floor((Shot.COLOR & 0xFF) * alpha)
		color = (r << 16) | (g << 8) | b

		for spark in self.sparks:
			self.game.blend_max(math.floor(spark.location + 0.5), color)


class Target:
	FADE_DURATION = 1000000 # microseconds

	def __init__(self, game, location, color, size):
		self.game = game
		self.location = location
		self.color = color
		self.size = size
		self.state = TargetState.ACTIVE
		self.visibility = 0.0
		self.fade_direction = 0
		self.fade_start_time = 0.0

	def hit(self):
		self.state = TargetState.HIT

	def show(self):
		self.fade_direction = 1
		self.fade_start_time = self.game.time

	def hide(self):
		self.fade_direction = -1
		self.fade_start_time = self.game.time

	def update(self):
		self.render()

	def _span(self):
		half_size = (self.size * self.visibility) / 2.0
		start = math.floor(self.location - half_size + 0.5)
		end = math.floor(self.location + half_size + 0.5)
		return start, end

	def _put(self, i, color):
		if i < 0 or i >= self.game.resolution:
			return
		self.game.pixels[i] = color

	def render(self):
		start, end = self._span()
		color = self.game.scale_color(self.color, self.visibility)
		for i in range(start, end):
			self._put(i, color)


class Duck(Target):
	SPEED_MIN = 0.05
	SPEED_MAX = 0.15

	def __init__(self, game, location, direction=1):
		size = game.resolution * 0.08
		super().__init__(game, location, Color.GOLD, size)
		self.speed = direction * game.random_range(Duck.SPEED_MIN, Duck.SPEED_MAX) * game.resolution

	def update(self):
		self.location += self.speed * self.game.delta / 1000000
		self.render()

	def render(self):
		start, end = self._span()
		width = end - start
		beak_start = start + width // 3
		beak_end = start + 2 * width // 3
		body = self.game.scale_color(Color.GOLD, self.visibility)
		beak = self.game.scale_color(Color.CHOCOLATE, self.visibility)
		for i in range(start, end):
			self._put(i, beak if beak_start <= i < beak_end else body)


class Crow(Target):
	COLOR = Color.DARK_SLATE_GRAY
	REST_MIN = 0.4
	REST_MAX = 1.5
	DISTANCE_MIN = 0.1
	DISTANCE_MAX = 0.5
	SPEED_MIN = 0.2
	SPEED_MAX = 0.5
	WING_RATE = 0.3

	def __init__(self, game, location):
		size = game.resolution * 0.08
		super().__init__(game, location, Crow.COLOR, size)
		self.action_state = CrowState.RESTING
		self.timestamp = game.time
		self.patience = game.random_range(Crow.REST_MIN, Crow.REST_MAX) * 1000000
		self.move_start = location
		self.move_end = location
		self.speed = 0.0

	def update(self):
		elapsed = (self.game.time - self.timestamp) & 0xFFFFFFFF

		if self.action_state == CrowState.RESTING and elapsed >= self.patience:
			self.action_state = CrowState.FLYING
			self.timestamp = self.game.time
			self.move_start = self.location
			distance = self.game.random_range(Crow.DISTANCE_MIN, Crow.DISTANCE_MAX) * self.game.resolution
			self.move_end = self.location + (-distance if self.game.rnd() < 0.5 else distance)
			self.speed = self.game.random_range(Crow.SPEED_MIN, Crow.SPEED_MAX) * self.game.resolution
		elif self.action_state == CrowState.FLYING:
			direction = (self.move_end > self.move_start) - (self.move_end < self.move_start)
			self.location += direction * self.speed * self.game.delta / 1000000
			if (direction > 0 and self.location >= self.move_end) or (direction < 0 and self.location <= self.move_end):
				self.location = self.move_end
				self.action_state = CrowState.RESTING
				self.timestamp = self.game.time
				self.patience = self.game.random_range(Crow.REST_MIN, Crow.REST_MAX) * 1000000

		self.render()

	def render(self):
		start, end = self._span()
		body = self.game.scale_color(Crow.COLOR, self.visibility)
		eye = self.game.scale_color(Color.WHITE, self.visibility)

		if self.action_state == CrowState.FLYING:
			direction = -1 if self.move_end < self.move_start else 1
			sweep = (1 + math.sin(self.game.time / 1000000 * Crow.WING_RATE * abs(self.speed))) / 2
			tail_extension = sweep * (end - start)
			tail_start = math.floor(start - tail_extension + 0.5) if direction > 0 else end
			tail_end = start if direction > 0 else math.floor(end + tail_extension + 0.5)
			for i in range(tail_start, tail_end):
				self._put(i, body)
			eye_index = math.floor(self.location + 0.5) + direction
			for i in range(start, end):
				self._put(i, eye if i == eye_index else body)
		else:
			eye_a = math.floor(self.location)
			eye_b = eye_a + 1
			for i in range(start, end):
				self._put(i, eye if i == eye_a or i == eye_b else body)


class Cat(Target):
	ORANGE = Color.CHOCOLATE
	BROWN = Color.PERU
	REST_MIN = 0.5
	REST_MAX = 2.5
	DISTANCE_MIN = 0.05
	DISTANCE_MAX = 0.4
	SPEED_MIN = 0.1
	SPEED_MAX = 0.3

	def __init__(self, game, location):
		size = game.resolution * 0.12
		super().__init__(game, location, Cat.ORANGE, size)
		self.action_state = CatState.RESTING
		self.timestamp = game.time
		self.patience = game.random_range(Cat.REST_MIN, Cat.REST_MAX) * 1000000
		self.move_start = location
		self.move_end = location
		self.speed = 0.0

	def update(self):
		elapsed = (self.game.time - self.timestamp) & 0xFFFFFFFF

		if self.action_state == CatState.RESTING and elapsed >= self.patience:
			self.action_state = CatState.MOVING
			self.timestamp = self.game.time
			self.move_start = self.location
			distance = self.game.random_range(Cat.DISTANCE_MIN, Cat.DISTANCE_MAX) * self.game.resolution
			self.move_end = self.location + (-distance if self.game.rnd() < 0.5 else distance)
			self.speed = self.game.random_range(Cat.SPEED_MIN, Cat.SPEED_MAX) * self.game.resolution
		elif self.action_state == CatState.MOVING:
			direction = (self.move_end > self.move_start) - (self.move_end < self.move_start)
			self.location += direction * self.speed * self.game.delta / 1000000
			if (direction > 0 and self.location >= self.move_end) or (direction < 0 and self.location <= self.move_end):
				self.location = self.move_end
				self.action_state = CatState.RESTING
				self.timestamp = self.game.time
				self.patience = self.game.random_range(Cat.REST_MIN, Cat.REST_MAX) * 1000000

		self.render()

	def render(self):
		start, end = self._span()
		width = end - start
		orange = self.game.scale_color(Cat.ORANGE, self.visibility)
		brown = self.game.scale_color(Cat.BROWN, self.visibility)
		for i in range(start, end):
			segment = min(4, math.floor((i - start) / width * 5))
			self._put(i, orange if segment % 2 == 0 else brown)


class Rat(Target):
	REST_MIN = 0.2
	REST_MAX = 0.8
	DISTANCE_MIN = 0.1
	DISTANCE_MAX = 0.6
	SPEED_MIN = 0.4
	SPEED_MAX = 0.8

	def __init__(self, game, location):
		size = game.resolution * 0.05
		super().__init__(game, location, Color.GRAY, size)
		self.action_state = RatState.RESTING
		self.timestamp = game.time
		self.patience = game.random_range(Rat.REST_MIN, Rat.REST_MAX) * 1000000
		self.move_start = location
		self.move_end = location
		self.speed = 0.0

	def update(self):
		elapsed = (self.game.time - self.timestamp) & 0xFFFFFFFF

		if self.action_state == RatState.RESTING and elapsed >= self.patience:
			self.action_state = RatState.MOVING
			self.timestamp = self.game.time
			self.move_start = self.location
			distance = self.game.random_range(Rat.DISTANCE_MIN, Rat.DISTANCE_MAX) * self.game.resolution
			self.move_end = self.location + (-distance if self.game.rnd() < 0.5 else distance)
			self.speed = self.game.random_range(Rat.SPEED_MIN, Rat.SPEED_MAX) * self.game.resolution
		elif self.action_state == RatState.MOVING:
			direction = (self.move_end > self.move_start) - (self.move_end < self.move_start)
			self.location += direction * self.speed * self.game.delta / 1000000
			if (direction > 0 and self.location >= self.move_end) or (direction < 0 and self.location <= self.move_end):
				self.location = self.move_end
				self.action_state = RatState.RESTING
				self.timestamp = self.game.time
				self.patience = self.game.random_range(Rat.REST_MIN, Rat.REST_MAX) * 1000000

		self.render()

	def render(self):
		start, end = self._span()
		body = self.game.scale_color(Color.GRAY, self.visibility)
		eye = self.game.scale_color(Color.WHITE, self.visibility)
		eye_a = math.floor(self.location)
		eye_b = eye_a + 1
		for i in range(start, end):
			self._put(i, eye if i == eye_a or i == eye_b else body)


class Pot(Target):
	COLOR = Color.DARK_GRAY
	SPEED_MIN = 0.1
	SPEED_MAX = 0.25

	def __init__(self, game, location, direction=1):
		size = game.resolution * 0.15
		super().__init__(game, location, Pot.COLOR, size)
		self.speed = direction * game.random_range(Pot.SPEED_MIN, Pot.SPEED_MAX) * game.resolution

	def update(self):
		self.location += self.speed * self.game.delta / 1000000
		self.render()

	def render(self):
		start, end = self._span()
		color = self.game.scale_color(Pot.COLOR, self.visibility)
		for i in range(start, end):
			self._put(i, color)


class Fly(Target):
	ACCEL = 0.6
	MAX_SPEED = 0.25

	def __init__(self, game, location):
		size = game.resolution * 0.03
		super().__init__(game, location, Color.YELLOW, size)
		self.speed = 0.0

	def update(self):
		max_speed = Fly.MAX_SPEED * self.game.resolution
		accel = Fly.ACCEL * self.game.resolution

		self.speed += self.game.random_range(-accel, accel) * self.game.delta / 1000000
		self.speed = max(-max_speed, min(max_speed, self.speed))
		self.location += self.speed * self.game.delta / 1000000

		if self.location <= 0:
			self.location = 0
			self.speed = abs(self.speed)
		elif self.location >= self.game.resolution - 1:
			self.location = self.game.resolution - 1
			self.speed = -abs(self.speed)

		self.render()

	def render(self):
		self._put(math.floor(self.location + 0.5), self.game.scale_color(Color.YELLOW, self.visibility))


class Monkey(Target):
	BODY_COLOR = Color.SADDLE_BROWN
	FACE_COLOR = Color.TAN
	REST_MIN = 0.1
	REST_MAX = 0.5
	DISTANCE_MIN = 0.1
	DISTANCE_MAX = 0.4
	SPEED_MIN = 0.3
	SPEED_MAX = 0.5

	def __init__(self, game, location):
		size = game.resolution * 0.18
		super().__init__(game, location, Monkey.BODY_COLOR, size)
		self.action_state = MonkeyState.RESTING
		self.timestamp = game.time
		self.patience = game.random_range(Monkey.REST_MIN, Monkey.REST_MAX) * 1000000
		self.move_start = location
		self.move_end = location
		self.speed = 0.0

	def update(self):
		elapsed = (self.game.time - self.timestamp) & 0xFFFFFFFF

		if self.action_state == MonkeyState.RESTING and elapsed >= self.patience:
			self.action_state = MonkeyState.MOVING
			self.timestamp = self.game.time
			self.move_start = self.location
			distance = self.game.random_range(Monkey.DISTANCE_MIN, Monkey.DISTANCE_MAX) * self.game.resolution
			self.move_end = self.location + (-distance if self.game.rnd() < 0.5 else distance)
			self.speed = self.game.random_range(Monkey.SPEED_MIN, Monkey.SPEED_MAX) * self.game.resolution
		elif self.action_state == MonkeyState.MOVING:
			direction = (self.move_end > self.move_start) - (self.move_end < self.move_start)
			self.location += direction * self.speed * self.game.delta / 1000000
			if (direction > 0 and self.location >= self.move_end) or (direction < 0 and self.location <= self.move_end):
				self.location = self.move_end
				self.action_state = MonkeyState.RESTING
				self.timestamp = self.game.time
				self.patience = self.game.random_range(Monkey.REST_MIN, Monkey.REST_MAX) * 1000000

		self.render()

	def render(self):
		start, end = self._span()
		width = end - start
		face_start = start + width // 4
		face_end = start + 3 * width // 4
		body = self.game.scale_color(Monkey.BODY_COLOR, self.visibility)
		face = self.game.scale_color(Monkey.FACE_COLOR, self.visibility)
		eye = body
		eye_a = math.floor(self.location)
		eye_b = eye_a + 1
		for i in range(start, end):
			if i == eye_a or i == eye_b:
				self._put(i, eye)
			elif face_start <= i < face_end:
				self._put(i, face)
			else:
				self._put(i, body)


class Frog(Target):
	EYE_COLOR = Color.YELLOW_GREEN
	REST_MIN = 0.5
	REST_MAX = 2.0
	JUMP_DISTANCE_MIN = 0.1
	JUMP_DISTANCE_MAX = 0.2
	JUMP_DURATION = 250000 # microseconds

	def __init__(self, game, location):
		size = game.resolution * 0.06
		super().__init__(game, location, Color.GREEN, size)
		self.action_state = FrogState.RESTING
		self.timestamp = game.time
		self.patience = game.random_range(Frog.REST_MIN, Frog.REST_MAX) * 1000000
		self.jump_start = location
		self.jump_end = location

	def update(self):
		elapsed = (self.game.time - self.timestamp) & 0xFFFFFFFF

		if self.action_state == FrogState.RESTING and elapsed >= self.patience:
			self.action_state = FrogState.JUMPING
			self.timestamp = self.game.time
			self.jump_start = self.location
			self.jump_end = self.location + self.game.random_range(Frog.JUMP_DISTANCE_MIN, Frog.JUMP_DISTANCE_MAX) * self.game.resolution
		elif self.action_state == FrogState.JUMPING:
			t = min(1, elapsed / Frog.JUMP_DURATION)
			self.location = self.jump_start + (self.jump_end - self.jump_start) * self.game.ease_out(t)
			if t >= 1:
				self.action_state = FrogState.RESTING
				self.timestamp = self.game.time
				self.patience = self.game.random_range(Frog.REST_MIN, Frog.REST_MAX) * 1000000
				self.game.play_croak(math.floor(self.game.rnd() * 3))

		self.render()

	def render(self):
		start, end = self._span()
		body = self.game.scale_color(Color.GREEN, self.visibility)
		eye = self.game.scale_color(Frog.EYE_COLOR, self.visibility)
		eye_a = math.floor(self.location)
		eye_b = eye_a + 1
		for i in range(start, end):
			self._put(i, eye if i == eye_a or i == eye_b else body)


class Balloon(Target):
	COLOR = Color.ROYAL_BLUE
	ACCEL = 0.3
	MAX_SPEED = 0.15

	def __init__(self, game, location, color=COLOR, size=None):
		super().__init__(game, location, color, size if size is not None else game.resolution * 0.3)
		self.velocity = 0.0

	def update(self):
		max_speed = Balloon.MAX_SPEED * self.game.resolution
		accel = Balloon.ACCEL * self.game.resolution

		self.velocity += self.game.random_range(-accel, accel) * self.game.delta / 1000000
		self.velocity = max(-max_speed, min(max_speed, self.velocity))
		self.location += self.velocity * self.game.delta / 1000000

		if self.location <= 0:
			self.location = 0
			self.velocity = abs(self.velocity)
		elif self.location >= self.game.resolution - 1:
			self.location = self.game.resolution - 1
			self.velocity = -abs(self.velocity)

		self.render()


class Obstacle:
	def __init__(self, game, location, color, size):
		self.game = game
		self.location = location
		self.color = color
		self.size = size


class Player:
	def __init__(self, game):
		self.game = game
		self.location = game.resolution / 2.0
		self.state = PlayerState.IDLE
		self.SPEED = 0.7 * game.resolution
		self.shots = [None] * 20

	def shoot(self):
		if None not in self.shots:
			return
		self.shots[self.shots.index(None)] = Shot(self.game, self.location)

	def update(self):
		if self.state == PlayerState.AIM_LEFT:
			self.location -= self.SPEED * self.game.delta / 1000000
		elif self.state == PlayerState.AIM_RIGHT:
			self.location += self.SPEED * self.game.delta / 1000000

		if self.location <= 0:
			self.location = 0
			self.state = PlayerState.IDLE
		elif self.location >= self.game.resolution - 1:
			self.location = self.game.resolution - 1
			self.state = PlayerState.IDLE

		for shot in self.shots:
			if shot:
				shot.update()
		for i in range(len(self.shots)):
			if self.shots[i] and self.shots[i].state == ShotState.DONE:
				self.shots[i] = None

		self.render()

	def render(self):
		self.game.pixels[math.floor(self.location + 0.5)] = Color.WHITE


class Shooters(Game):
	def __init__(self):
		super().__init__()
		self.player = Player(self)

		frog = Frog(self, -0.1 * self.resolution)
		frog.visibility = 1.0
		self.targets = [frog]

	def random_range(self, min, max):
		return min + self.rnd() * (max - min)

	def ease_out(self, t):
		return 1.0 - (1.0 - t) ** 2

	def blend_max(self, index, color):
		if index < 0 or index >= self.resolution:
			return
		existing = self.pixels[index]
		er, eg, eb = (existing >> 16) & 0xFF, (existing >> 8) & 0xFF, existing & 0xFF
		nr, ng, nb = (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF
		self.pixels[index] = (max(er, nr) << 16) | (max(eg, ng) << 8) | max(eb, nb)

	def scale_color(self, color, factor):
		r = math.floor(((color >> 16) & 0xFF) * factor)
		g = math.floor(((color >> 8) & 0xFF) * factor)
		b = math.floor((color & 0xFF) * factor)
		return (r << 16) | (g << 8) | b

	def play_croak(self, index):
		pass

	def loop(self):
		self.clear()
		for target in self.targets:
			target.update()
		self.player.update()

	def command(self, command):
		if command in (Command.FIRE_PRESS, Command.FIRE2_PRESS):
			self.player.shoot()
		elif command in (Command.LEFT_PRESS, Command.UP_PRESS):
			self.player.state = PlayerState.AIM_LEFT
		elif command in (Command.RIGHT_PRESS, Command.DOWN_PRESS):
			self.player.state = PlayerState.AIM_RIGHT
		elif command in (Command.LEFT_RELEASE, Command.UP_RELEASE):
			if self.player.state == PlayerState.AIM_LEFT:
				self.player.state = PlayerState.IDLE
		elif command in (Command.RIGHT_RELEASE, Command.DOWN_RELEASE):
			if self.player.state == PlayerState.AIM_RIGHT:
				self.player.state = PlayerState.IDLE
