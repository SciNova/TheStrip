import random

from system import Game
from system import Command
from system import Colors
from system import Sound
from system import GameState

TOTAL_LEVELS = 10
BEEP_DURATION = 0.5
ENTRY_DURATION = 0.8
INPUT_TIMEOUT = 10.0

ALL_COLORS = [Colors.RED, Colors.GREEN, Colors.BLUE, Colors.YELLOW]
ALL_DARK_COLORS = [Colors.DARK_RED, Colors.DARK_GREEN, Colors.DARK_BLUE, Colors.DARK_YELLOW]
ALL_SOUNDS = [Sound.SIMONSAYS2, Sound.SIMONSAYS1, Sound.SIMONSAYS4, Sound.SIMONSAYS3]
ALL_COMMANDS = [Command.A, Command.B, Command.C, Command.D]

class SimonStage:
	PLAYBACK = 0
	INPUT = 1
	RESULT = 2
	LEVEL_FAIL = 3
	LEVEL_COMPLETE = 4
	COMPLETE = 5

class Sequence(Game):
	COLORS = 4

	def __init__(self, system):
		super().__init__("Sequence", system)
		self.colors = ALL_COLORS[:self.COLORS]
		self.dark_colors = ALL_DARK_COLORS[:self.COLORS]
		self.sounds = ALL_SOUNDS[:self.COLORS]
		self.commands = ALL_COMMANDS[:self.COLORS]
		self.sequence = [0] * TOTAL_LEVELS
		self.stage = SimonStage.PLAYBACK
		self.step = 1
		self.input_start_time = 0.0
		self.input_color = 0
		self._start_level()

	def build_stage(self):
		if self.time > 0:
			return
		for i in range(TOTAL_LEVELS):
			r = random.randint(0, self.COLORS - 1)
			self.sequence[i] = self.colors[r]

	def _display(self, color):
		section = self.resolution // self.COLORS
		for idx in range(self.COLORS):
			for i in range(idx * section, (idx + 1) * section):
				self.pixels[i] = self.dark_colors[idx]

		if color == 0:
			return

		idx = self.colors.index(color)
		start = idx * section
		for i in range(start, start + section):
			self.pixels[i] = color

	def _play_color_sound(self, color):
		idx = self.colors.index(color)
		self.audio.play(self.sounds[idx])

	def _start_level(self):
		self.stage = SimonStage.PLAYBACK
		self.step = 1
		self.input_start_time = 0.0
		self.play_level()
		self._display(self.sequence[0])
		self._play_color_sound(self.sequence[0])

	def loop(self):
		super().loop()
		if self.delay_time > 0.0:
			return

		if self.stage == SimonStage.PLAYBACK:
			lvl = self.level
			total = (lvl + 1) * ENTRY_DURATION
			if self.level_time >= total:
				self._display(0)
				self.stage = SimonStage.INPUT
				self.step = 1
				self.input_start_time = self.level_time
				return

			cur_step = int(self.level_time / ENTRY_DURATION) + 1
			in_step = self.level_time % ENTRY_DURATION
			if in_step < BEEP_DURATION:
				if cur_step != self.step:
					self.step = cur_step
					col = self.sequence[cur_step - 1]
					self._display(col)
					self._play_color_sound(col)
			else:
				self._display(0)

		elif self.stage == SimonStage.INPUT:
			if self.level_time - self.input_start_time > INPUT_TIMEOUT:
				self.audio.play(Sound.LEVEL_FAIL)
				self.delay(4.0)
				self.stage = SimonStage.LEVEL_FAIL

		elif self.stage == SimonStage.RESULT:
			expected = self.sequence[self.step - 1]
			if self.input_color == expected:
				if self.step == self.level + 1:
					self.audio.play(Sound.LEVEL_COMPLETE)
					self.delay(4.0)
					self.stage = SimonStage.LEVEL_COMPLETE
				else:
					self.step += 1
					self.stage = SimonStage.INPUT
					self.input_start_time = self.level_time
					self._display(0)
			else:
				self.audio.play(Sound.LEVEL_FAIL)
				self.delay(4.0)
				self.stage = SimonStage.LEVEL_FAIL

		elif self.stage == SimonStage.LEVEL_FAIL:
			self._start_level()

		elif self.stage == SimonStage.LEVEL_COMPLETE:
			self.next_level()
			if self.level >= TOTAL_LEVELS:
				self.stage = SimonStage.COMPLETE
				self.clear()
				self.audio.play(Sound.GAME_COMPLETE)
			else:
				self._start_level()

	def handle_input(self, pad_id, event):
		if self.stage != SimonStage.INPUT:
			return
		if self.delay_time > 0.0:
			return
		if event.command not in self.commands:
			return
		color = self.colors[self.commands.index(event.command)]
		self.input_color = color
		self._display(color)
		self._play_color_sound(color)
		self.delay(ENTRY_DURATION)
		self.stage = SimonStage.RESULT
