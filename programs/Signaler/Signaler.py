import math

from Program import Program
from Command import Command
from Color import Color

SNAKE_CYCLE_DURATION = 0.5
CENTER_FRACTION = 0.4
REVERSE_CAP_FRACTION = 0.2
REVERSE_BEEP_INTERVAL = 1000000 # microseconds


class TurnState:
	NONE = 0
	LEFT = 1
	RIGHT = 2
	HAZARD = 3


class Signaler(Program):
	def __init__(self):
		super().__init__()
		self.turn_state = TurnState.NONE
		self.snake_phase = 0.0
		self.brake_on = False
		self.reverse_on = False
		self.reverse_beep_time = 0

		self.center_width = math.floor(self.resolution * CENTER_FRACTION + 0.5)
		self.left_width = (self.resolution - self.center_width) // 2
		self.right_width = self.resolution - self.center_width - self.left_width
		self.reverse_cap_width = max(1, math.floor(self.center_width * REVERSE_CAP_FRACTION + 0.5))

	def set_turn(self, state):
		self.turn_state = state
		self.snake_phase = 0.0

	def play_click(self):
		pass

	def play_reverse_beep(self):
		pass

	def render_turn_zone(self, start_index, width, near_edge_is_high):
		lit_count = math.floor(self.snake_phase * width)
		for i in range(width):
			dist_from_near = width - 1 - i if near_edge_is_high else i
			self.pixels[start_index + i] = Color.ORANGE if dist_from_near < lit_count else Color.BLACK

	def loop(self):
		if self.turn_state != TurnState.NONE:
			self.snake_phase += self.delta / SNAKE_CYCLE_DURATION / 1000000
			if self.snake_phase >= 1.0:
				self.snake_phase -= 1.0
				self.play_click()
		else:
			self.snake_phase = 0.0

		if self.reverse_on and ((self.time - self.reverse_beep_time) & 0xFFFFFFFF) >= REVERSE_BEEP_INTERVAL:
			self.reverse_beep_time = (self.reverse_beep_time + REVERSE_BEEP_INTERVAL) & 0xFFFFFFFF
			self.play_reverse_beep()

		left_active = self.turn_state in (TurnState.LEFT, TurnState.HAZARD)
		right_active = self.turn_state in (TurnState.RIGHT, TurnState.HAZARD)

		if left_active:
			self.render_turn_zone(0, self.left_width, True)
		else:
			for i in range(self.left_width):
				self.pixels[i] = Color.BLACK

		center_start = self.left_width
		center_color = Color.RED if self.brake_on else Color.DARK_RED
		for i in range(self.center_width):
			self.pixels[center_start + i] = center_color

		if self.reverse_on:
			for i in range(self.reverse_cap_width):
				self.pixels[center_start + i] = Color.WHITE
				self.pixels[center_start + self.center_width - 1 - i] = Color.WHITE

		right_start = self.left_width + self.center_width
		if right_active:
			self.render_turn_zone(right_start, self.right_width, False)
		else:
			for i in range(self.right_width):
				self.pixels[right_start + i] = Color.BLACK

	def command(self, command):
		if command == Command.LEFT_PRESS:
			self.set_turn(TurnState.NONE if self.turn_state == TurnState.LEFT else TurnState.LEFT)
		elif command == Command.RIGHT_PRESS:
			self.set_turn(TurnState.NONE if self.turn_state == TurnState.RIGHT else TurnState.RIGHT)
		elif command == Command.FIRE2_PRESS:
			self.set_turn(TurnState.NONE if self.turn_state == TurnState.HAZARD else TurnState.HAZARD)
		elif command == Command.DOWN_PRESS:
			self.brake_on = True
		elif command == Command.DOWN_RELEASE:
			self.brake_on = False
		elif command == Command.UP_PRESS:
			self.reverse_on = not self.reverse_on
			if self.reverse_on:
				self.reverse_beep_time = self.time
