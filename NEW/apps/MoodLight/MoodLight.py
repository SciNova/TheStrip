import math

from App import App
from command import Command

SNAKE_CYCLE_DURATION = 0.5
THEME_FADE_DURATION = 1.5
RAMP_SPEED = 0.5
SPEED_STEP = 0.1
SPEED_MIN = 0.0
SPEED_MAX = 2.0
SPEED_RAMP_SPEED = 2.0

OCEAN_COLORS = [
	[0, 10, 60],
	[20, 70, 160],
	[110, 170, 230],
	[255, 255, 255],
]

NATURE_COLORS = [
	[8, 45, 18],
	[30, 115, 55],
	[110, 125, 80],
	[196, 155, 110],
]

FIRE_COLORS = [
	[60, 0, 0],
	[180, 30, 0],
	[255, 120, 0],
	[255, 200, 40],
]


def smoothstep(t):
	return t * t * (3.0 - 2.0 * t)


def hsv_to_rgb(h, s, v):
	h = h * 6.0
	i = math.floor(h)
	f = h - i
	p = v * (1.0 - s)
	q = v * (1.0 - f * s)
	t = v * (1.0 - (1.0 - f) * s)
	m = ((i % 6) + 6) % 6
	if m == 0: return [v, t, p]
	if m == 1: return [q, v, p]
	if m == 2: return [p, v, t]
	if m == 3: return [p, q, v]
	if m == 4: return [t, p, v]
	return [v, p, q]


class PlasmaTheme:
	SPEED = 1.8
	WARP = 0.35

	def __init__(self, scale, colors):
		self.scale = scale
		self.colors = colors
		self.phase = 0.0

	def value(self, pos):
		two_pi = math.pi * 2.0
		x = pos * self.scale * two_pi
		t = self.phase
		warp = PlasmaTheme.WARP * math.sin(t * 0.31 + x * 0.5)
		v = 0.0
		v += math.sin(x + warp + t)
		v += math.sin(x * 1.7 - t * 0.8 + 2.1)
		v += math.sin(x * 0.46 + t * 1.6 + 4.0)
		v += math.sin((x + warp) * 2.3 - t * 1.1)
		return v * 0.25

	def gradient(self, t):
		clamped = 0.0 if t < 0.0 else (1.0 if t > 1.0 else t)
		segments = len(self.colors) - 1
		scaled = clamped * segments
		idx = math.floor(scaled)
		if idx > segments - 1:
			idx = segments - 1
		frac = scaled - idx
		a = self.colors[idx]
		c = self.colors[idx + 1]
		return [
			a[0] + (c[0] - a[0]) * frac,
			a[1] + (c[1] - a[1]) * frac,
			a[2] + (c[2] - a[2]) * frac,
		]

	def update(self, delta_seconds, game_speed):
		self.phase += delta_seconds * game_speed * PlasmaTheme.SPEED

	def color_at(self, pos):
		v = self.value(pos)
		return self.gradient((v + 1.0) * 0.5)


class MoodLightMode:
	WHITE = 0
	COLOR = 1
	OCEAN = 2
	NATURE = 3
	FIRE = 4


class MoodLight(App):
	def __init__(self):
		super().__init__()
		self.ocean_theme = PlasmaTheme(1.2, OCEAN_COLORS)
		self.nature_theme = PlasmaTheme(2.4, NATURE_COLORS)
		self.fire_theme = PlasmaTheme(5.5, FIRE_COLORS)

		self.mode = MoodLightMode.WHITE
		self.brightness = 0.5
		self.temperature = 0.5
		self.hue = 0.0
		self.speed = 1.0

		self.fading = False
		self.fade_from_mode = MoodLightMode.WHITE
		self.fade_progress = 0.0

		self.brightness_fade = False
		self.brightness_fade_start_time = 0
		self.brightness_fade_start = 0.0
		self.brightness_fade_target = 0.0

		self.brightness_ramp_direction = 0
		self.mode_ramp_direction = 0

	def theme_for(self, m):
		if m == MoodLightMode.OCEAN: return self.ocean_theme
		if m == MoodLightMode.NATURE: return self.nature_theme
		if m == MoodLightMode.FIRE: return self.fire_theme
		return None

	def mode_color(self, m, pos):
		if m == MoodLightMode.WHITE:
			cool_r, cool_g, cool_b = 0.8, 0.8, 1.0
			warm_r, warm_g, warm_b = 1.0, 0.6, 0.2
			t = self.temperature
			return [
				(cool_r + t * (warm_r - cool_r)) * 255.0,
				(cool_g + t * (warm_g - cool_g)) * 255.0,
				(cool_b + t * (warm_b - cool_b)) * 255.0,
			]
		if m == MoodLightMode.COLOR:
			r, g, b = hsv_to_rgb(self.hue, 1.0, 1.0)
			return [r * 255.0, g * 255.0, b * 255.0]
		return self.theme_for(m).color_at(pos)

	def switch_mode(self):
		self.fade_from_mode = self.mode
		if self.mode == MoodLightMode.FIRE:
			self.mode = MoodLightMode.WHITE
		else:
			self.mode = self.mode + 1
		self.fade_progress = 0.0
		self.fading = True

	def level_pressed(self):
		now = self.time
		if self.brightness_fade:
			self.brightness_fade_start = self.brightness
			self.brightness_fade_target = 0.0 if self.brightness_fade_target == 1.0 else 1.0
			self.brightness_fade_start_time = now
		else:
			self.brightness_fade = True
			self.brightness_fade_start_time = now
			self.brightness_fade_start = self.brightness
			self.brightness_fade_target = 1.0 if self.brightness < 1.0 else 0.0

	def update_brightness_fade(self):
		if not self.brightness_fade:
			return
		now = self.time
		elapsed = (now - self.brightness_fade_start_time) & 0xFFFFFFFF
		fade_duration = 1000000
		if elapsed >= fade_duration:
			self.brightness = self.brightness_fade_target
			self.brightness_fade = False
		else:
			t = elapsed / fade_duration
			self.brightness = self.brightness_fade_start + (self.brightness_fade_target - self.brightness_fade_start) * t

	def update_ramps(self):
		dt = self.delta * 0.000001

		if self.brightness_ramp_direction != 0:
			self.brightness_fade = False
			self.brightness += self.brightness_ramp_direction * RAMP_SPEED * dt
			self.brightness = 0.0 if self.brightness < 0.0 else (1.0 if self.brightness > 1.0 else self.brightness)

		if self.mode_ramp_direction != 0:
			if self.mode == MoodLightMode.WHITE:
				self.temperature += self.mode_ramp_direction * RAMP_SPEED * dt
				self.temperature = 0.0 if self.temperature < 0.0 else (1.0 if self.temperature > 1.0 else self.temperature)
			elif self.mode == MoodLightMode.COLOR:
				self.hue += self.mode_ramp_direction * RAMP_SPEED * dt
				self.hue = ((self.hue % 1.0) + 1.0) % 1.0
			else:
				self.speed += self.mode_ramp_direction * SPEED_RAMP_SPEED * dt
				self.speed = SPEED_MIN if self.speed < SPEED_MIN else (SPEED_MAX if self.speed > SPEED_MAX else self.speed)

	def level_step(self, direction):
		self.brightness_fade = False
		self.brightness += direction / 100.0
		self.brightness = 0.0 if self.brightness < 0.0 else (1.0 if self.brightness > 1.0 else self.brightness)

	def mode_step(self, direction):
		if self.mode == MoodLightMode.WHITE:
			self.temperature += direction / 50.0
			self.temperature = 0.0 if self.temperature < 0.0 else (1.0 if self.temperature > 1.0 else self.temperature)
		elif self.mode == MoodLightMode.COLOR:
			self.hue += direction / 360.0
			self.hue = ((self.hue % 1.0) + 1.0) % 1.0
		else:
			self.speed += direction * SPEED_STEP
			self.speed = SPEED_MIN if self.speed < SPEED_MIN else (SPEED_MAX if self.speed > SPEED_MAX else self.speed)

	def loop(self):
		self.update_brightness_fade()
		self.update_ramps()

		if self.brightness <= 0.0:
			self.clear()
			return

		delta_seconds = self.delta * 0.000001

		if self.fading:
			self.fade_progress += delta_seconds / THEME_FADE_DURATION
			if self.fade_progress >= 1.0:
				self.fading = False
				self.fade_progress = 1.0
			from_theme = self.theme_for(self.fade_from_mode)
			if from_theme is not None:
				from_theme.update(delta_seconds, self.speed)

		active_theme = self.theme_for(self.mode)
		if active_theme is not None:
			active_theme.update(delta_seconds, self.speed)

		mix = smoothstep(self.fade_progress) if self.fading else 1.0

		for i in range(self.resolution):
			pos = i / self.resolution
			r, g, b = self.mode_color(self.mode, pos)

			if self.fading:
				fr, fg, fb = self.mode_color(self.fade_from_mode, pos)
				r = fr + (r - fr) * mix
				g = fg + (g - fg) * mix
				b = fb + (b - fb) * mix

			r *= self.brightness
			g *= self.brightness
			b *= self.brightness

			self.pixels[i] = (round(r) << 16) | (round(g) << 8) | round(b)

	def command(self, command):
		if command in (Command.FIRE_PRESS, Command.A_PRESS, Command.B_PRESS, Command.C_PRESS, Command.D_PRESS):
			self.level_pressed()
		elif command == Command.FIRE2_PRESS:
			self.switch_mode()
		elif command == Command.DOWN_PRESS:
			self.brightness_ramp_direction = -1
		elif command == Command.UP_PRESS:
			self.brightness_ramp_direction = 1
		elif command == Command.DOWN_RELEASE:
			if self.brightness_ramp_direction == -1:
				self.brightness_ramp_direction = 0
		elif command == Command.UP_RELEASE:
			if self.brightness_ramp_direction == 1:
				self.brightness_ramp_direction = 0
		elif command == Command.LEFT_PRESS:
			self.mode_ramp_direction = -1
		elif command == Command.RIGHT_PRESS:
			self.mode_ramp_direction = 1
		elif command == Command.LEFT_RELEASE:
			if self.mode_ramp_direction == -1:
				self.mode_ramp_direction = 0
		elif command == Command.RIGHT_RELEASE:
			if self.mode_ramp_direction == 1:
				self.mode_ramp_direction = 0
		elif command == Command.ENCODER_LEFT:
			self.level_step(-1)
		elif command == Command.ENCODER_RIGHT:
			self.level_step(1)
		elif command == Command.ENCODER2_LEFT:
			self.mode_step(-1)
		elif command == Command.ENCODER2_RIGHT:
			self.mode_step(1)
