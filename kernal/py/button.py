from kernal import kernal

HOLD_DURATION = 5000000  # microseconds


class ButtonState:
	IDLE = 0
	PRESS = 1
	HOLD = 2


class ButtonEvent:
	NONE = 0
	PRESS = 1
	RELEASE = 2
	HOLD = 3
	HOLDRELEASE = 4


class Button:
	def __init__(self):
		self.state = ButtonState.IDLE
		self.press_timestamp = 0
		self.held = False

	def process(self, value):
		now = kernal.time
		if value and self.state == ButtonState.IDLE:
			self.state = ButtonState.PRESS
			self.press_timestamp = now
			self.held = False
			return ButtonEvent.PRESS
		elif not value and self.state in (ButtonState.PRESS, ButtonState.HOLD):
			event = ButtonEvent.HOLDRELEASE if self.state == ButtonState.HOLD else ButtonEvent.RELEASE
			self.state = ButtonState.IDLE
			return event
		elif self.state == ButtonState.PRESS and not self.held:
			if ((now - self.press_timestamp) & 0xFFFFFFFF) >= HOLD_DURATION:
				self.state = ButtonState.HOLD
				self.held = True
				return ButtonEvent.HOLD
		return ButtonEvent.NONE
