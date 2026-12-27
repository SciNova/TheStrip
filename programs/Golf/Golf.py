import math

from Game import Game
from Command import Command
from Color import Color


class Hole:
	def __init__(self):
		self.location = 0.0
		self.radius = 0.0

	def contains(self, location):
		return abs(location - self.location) <= self.radius

	def render(self, game):
		center = math.floor(self.location - game.viewport_offset + 0.5)
		span = math.floor(self.radius + 0.5)
		for i in range(center - span, center + span + 1):
			if 0 <= i < game.resolution:
				game.pixels[i] = Color.BLACK if i == center else 0x003300


class ObstacleType:
	SAND = 0
	LAKE = 1
	CONCRETE = 2


class Obstacle:
	def __init__(self):
		self.type = ObstacleType.SAND
		self.location = 0.0
		self.size = 0.0

	def contains(self, location):
		return self.location <= location < self.location + self.size

	def speed_factor(self):
		if self.type == ObstacleType.SAND: return 0.5
		if self.type == ObstacleType.LAKE: return 0.25
		return 1.0

	def render(self, game):
		if self.type == ObstacleType.SAND:
			color = 0x998033
		elif self.type == ObstacleType.LAKE:
			color = Color.CYAN
		else:
			color = Color.GRAY
		start = math.floor(self.location - game.viewport_offset + 0.5)
		for i in range(math.ceil(self.size)):
			if 0 <= start + i < game.resolution:
				game.pixels[start + i] = color


class Ball:
	GRAVITY = 10.0
	DRAG = 1.5
	HEIGHT_MARGIN = 1.2
	MAX_SHADOW = 30.0

	def __init__(self):
		self.location = 0.0
		self.height = 0.0
		self.apex = 0.0
		self.vx = 0.0
		self.vy = 0.0
		self.is_flying = False
		self.visible = True

	def hit(self, angle, speed, direction):
		self.vx = speed * math.cos(angle) * direction
		self.vy = speed * math.sin(angle)
		self.height = 0.0
		self.apex = 0.0
		self.is_flying = True

	def update(self, game):
		if not self.is_flying:
			return
		if self.height > self.apex:
			self.apex = self.height
		if self.apex > 0.0:
			drag = 1.0 - Ball.DRAG * (1.0 - self.height / self.apex) * game.delta / 1000000
			self.vx *= drag if drag > 0.0 else 0.0
		self.vy -= Ball.GRAVITY * game.delta / 1000000
		self.location += self.vx * game.delta / 1000000
		self.height += self.vy * game.delta / 1000000
		if self.height <= 0.0:
			self.height = 0.0
			self.is_flying = False

	def render(self, game):
		if not self.visible:
			return

		pixel = math.floor(self.location - game.viewport_offset + 0.5)
		center = game.resolution // 2
		height_fraction = self.height / (game.resolution / 4.0 * Ball.HEIGHT_MARGIN)
		if height_fraction > 1.0:
			height_fraction = 1.0

		if height_fraction > 0.0 and center > 0:
			shadow_distance = math.floor(abs(pixel - center) / center * Ball.MAX_SHADOW * height_fraction + 0.5)
			shadow_pixel = pixel + shadow_distance if pixel < center else pixel - shadow_distance
			if 0 <= shadow_pixel < game.resolution:
				game.pixels[shadow_pixel] = 0x333333

		if 0 <= pixel < game.resolution:
			game.pixels[pixel] = Color.WHITE


class PlayerState:
	AIMING = 0
	WALKING = 1
	ADVANCING = 2


class Player:
	MAX_ANGLE = math.pi / 4
	POWER_FREQUENCY = 0.6
	BAR_LENGTH = 10
	WALK_SECONDS_PER_SCREEN = 4.0
	TEE_OFFSET_FRACTION = 1 / 6

	def __init__(self):
		self.state = PlayerState.AIMING
		self.ball = Ball()
		self.location = 0.0
		self.walk_target = 0.0
		self.speed = 0.0
		self.power = 0.0
		self.charging = False
		self.charge_start_time = 0
		self.holed = False

	def start_charge(self, game):
		if self.state != PlayerState.AIMING or self.ball.is_flying:
			return
		self.charging = True
		self.charge_start_time = game.time

	def release(self, game):
		if not self.charging:
			return
		self.charging = False
		self.holed = False
		direction = -1 if game.holes[game.current_hole].location < self.ball.location else 1
		self.ball.hit(Player.MAX_ANGLE * self.power, self.power * game.max_speed, direction)

	def walk(self, game):
		terrain = game.terrain_at(self.location)
		step = self.speed * (terrain.speed_factor() if terrain else 1.0) * game.delta / 1000000
		remaining = self.walk_target - self.location

		if abs(remaining) > step:
			self.location += -step if remaining < 0.0 else step
			return

		self.location = self.walk_target
		if self.holed:
			self.ball.location = self.walk_target
			self.ball.visible = True
			self.state = PlayerState.ADVANCING
		else:
			self.state = PlayerState.AIMING
		self.holed = False

	def update(self, game):
		was_flying = self.ball.is_flying
		self.ball.update(game)
		self.ball.render(game)

		if was_flying and not self.ball.is_flying:
			hole = game.holes[game.current_hole]
			self.holed = hole.contains(self.ball.location)
			if self.holed:
				self.ball.visible = False
				self.walk_target = hole.location + Player.TEE_OFFSET_FRACTION * game.resolution
			else:
				self.walk_target = self.ball.location

		if self.state == PlayerState.AIMING:
			if not self.ball.is_flying and self.location != self.ball.location:
				self.state = PlayerState.WALKING
				self.charging = False
			elif self.charging:
				self.power = 0.5 - 0.5 * math.cos(((game.time - self.charge_start_time) & 0xFFFFFFFF) / 1000000 * Player.POWER_FREQUENCY * 2.0 * math.pi)
		elif self.state == PlayerState.WALKING:
			self.walk(game)

	def render(self, game):
		direction = -1 if game.holes[game.current_hole].location < self.location else 1

		pixel = math.floor(self.location - game.viewport_offset + 0.5)
		if self.location == self.ball.location:
			pixel -= direction
		if 0 <= pixel < game.resolution:
			game.pixels[pixel] = Color.BLUE

		if not self.charging:
			return
		fill_count = math.floor(self.power * Player.BAR_LENGTH + 0.5)
		for i in range(fill_count):
			bar_pixel = pixel - direction * (i + 1)
			if 0 <= bar_pixel < game.resolution:
				game.pixels[bar_pixel] = Color.LIGHT_GRAY


class Golf(Game):
	FIELD_SCREENS = 20
	HOLE_COUNT = 18
	START_RADIUS_FRACTION = 1 / 10
	END_RADIUS_FRACTION = 1 / 60
	SCROLL_SECONDS = 10.0
	MAX_OBSTACLES_PER_GAP = 3
	BASE_OBSTACLE_SIZE_FRACTION = 1 / 6
	CONCRETE_CLEARANCE_FRACTION = 1 / 8

	def __init__(self):
		super().__init__()
		self.holes = []
		self.current_hole = 0
		self.obstacles = []
		self.player = Player()

		self.scroll_direction = 0
		self.viewport_offset = 0.0

		self.max_speed = math.sqrt(self.resolution * Ball.GRAVITY)
		self.field_length = Golf.FIELD_SCREENS * self.resolution
		self.scroll_speed = self.field_length / Golf.SCROLL_SECONDS

		player_start = self.resolution / 5
		gap = self.resolution * 3 / 5
		for i in range(Golf.HOLE_COUNT):
			t = i / (Golf.HOLE_COUNT - 1)
			hole = Hole()
			hole.location = player_start + gap * (i + 1)
			hole.radius = self.resolution * (Golf.START_RADIUS_FRACTION + (Golf.END_RADIUS_FRACTION - Golf.START_RADIUS_FRACTION) * t)
			self.holes.append(hole)
		self.place_obstacles()

		self.player.location = player_start
		self.player.walk_target = player_start
		self.player.ball.location = player_start
		self.player.speed = self.resolution / Player.WALK_SECONDS_PER_SCREEN

	def place_obstacles(self):
		for i in range(Golf.HOLE_COUNT - 1):
			start = self.holes[i].location
			end = self.holes[i + 1].location
			t = i / (Golf.HOLE_COUNT - 2)
			count = math.floor(t * Golf.MAX_OBSTACLES_PER_GAP + 0.5)
			type_count = 3 if t > 2 / 3 else (2 if t > 1 / 3 else 1)

			first = len(self.obstacles)
			for j in range(count):
				obstacle = Obstacle()
				type = math.floor(self.rnd() * type_count)
				obstacle.type = type if type < type_count else type_count - 1
				obstacle.size = self.resolution * Golf.BASE_OBSTACLE_SIZE_FRACTION * (0.6 + t * 0.8) * (0.7 + self.rnd() * 0.6)
				room = end - start - obstacle.size

				for attempt in range(20):
					obstacle.location = start + self.rnd() * (room if room > 0.0 else 0.0)
					if self.fits(obstacle, first):
						self.obstacles.append(obstacle)
						break

	def fits(self, obstacle, first):
		for i in range(first, len(self.obstacles)):
			other = self.obstacles[i]
			needs_clearance = obstacle.type == ObstacleType.CONCRETE or other.type == ObstacleType.CONCRETE
			clearance = self.resolution * Golf.CONCRETE_CLEARANCE_FRACTION if needs_clearance else 0.0
			if obstacle.location < other.location + other.size + clearance and other.location < obstacle.location + obstacle.size + clearance:
				return False
		return True

	def terrain_at(self, location):
		for obstacle in self.obstacles:
			if obstacle.contains(location):
				return obstacle
		return None

	def update_viewport(self):
		if self.player.ball.is_flying or self.player.state == PlayerState.WALKING:
			hole = self.holes[self.current_hole].location
			low = min(hole, self.player.location, self.player.ball.location)
			high = max(hole, self.player.location, self.player.ball.location)
			self.viewport_offset = (low + high) / 2 - self.resolution / 2
		elif self.player.state == PlayerState.ADVANCING and self.current_hole < Golf.HOLE_COUNT - 1:
			target = (self.player.location + self.holes[self.current_hole + 1].location) / 2 - self.resolution / 2
			step = self.player.speed * self.delta / 1000000
			remaining = target - self.viewport_offset
			if abs(remaining) <= step:
				self.viewport_offset = target
				self.current_hole += 1
				self.player.state = PlayerState.AIMING
			else:
				self.viewport_offset += -step if remaining < 0.0 else step
		else:
			self.viewport_offset += self.scroll_direction * self.scroll_speed * self.delta / 1000000
		self.viewport_offset = max(0.0, min(self.field_length - self.resolution, self.viewport_offset))

	def loop(self):
		self.update_viewport()

		for i in range(self.resolution):
			self.pixels[i] = Color.DARK_GREEN
		for obstacle in self.obstacles:
			obstacle.render(self)
		for hole in self.holes:
			hole.render(self)

		self.player.update(self)
		self.player.render(self)

	def command(self, command):
		if command == Command.FIRE_PRESS:
			self.player.start_charge(self)
		elif command == Command.FIRE_RELEASE:
			self.player.release(self)
		elif command == Command.LEFT_PRESS:
			self.scroll_direction = -1
		elif command == Command.RIGHT_PRESS:
			self.scroll_direction = 1
		elif command == Command.LEFT_RELEASE:
			if self.scroll_direction == -1:
				self.scroll_direction = 0
		elif command == Command.RIGHT_RELEASE:
			if self.scroll_direction == 1:
				self.scroll_direction = 0
