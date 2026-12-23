from button import Button, ButtonEvent
from Command import Command
from kernal import kernal


class PadButton:
	A = 0
	B = 1
	C = 2
	D = 3
	X = 4
	Y = 5
	Z = 6
	W = 7
	FIRE = 8
	FIRE2 = 9
	UP = 10
	DOWN = 11
	LEFT = 12
	RIGHT = 13
	POWER = 14
	MENU = 15
	PLAY_PAUSE = 16
	BT = 17
	BT_BLE = 17
	NEXT = 18
	PREV = 19


class Pad:
	def __init__(self):
		self.pins_in = 0
		self.button_a = Button()
		self.button_b = Button()
		self.button_c = Button()
		self.button_d = Button()
		self.button_x = Button()
		self.button_y = Button()
		self.button_z = Button()
		self.button_w = Button()
		self.fire_button = Button()
		self.fire2_button = Button()
		self.up_button = Button()
		self.down_button = Button()
		self.left_button = Button()
		self.right_button = Button()
		self.power_button = Button()
		self.menu_button = Button()
		self.play_pause_button = Button()
		self.bt_ble_button = Button()
		self.next_button = Button()
		self.prev_button = Button()

	def loop(self):
		event = self.button_a.process(bool((self.pins_in >> PadButton.A) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.A_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.A_RELEASE)

		event = self.button_b.process(bool((self.pins_in >> PadButton.B) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.B_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.B_RELEASE)

		event = self.button_c.process(bool((self.pins_in >> PadButton.C) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.C_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.C_RELEASE)

		event = self.button_d.process(bool((self.pins_in >> PadButton.D) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.D_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.D_RELEASE)

		event = self.button_x.process(bool((self.pins_in >> PadButton.X) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.X_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.X_RELEASE)

		event = self.button_y.process(bool((self.pins_in >> PadButton.Y) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.Y_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.Y_RELEASE)

		event = self.button_z.process(bool((self.pins_in >> PadButton.Z) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.Z_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.Z_RELEASE)

		event = self.button_w.process(bool((self.pins_in >> PadButton.W) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.W_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.W_RELEASE)

		event = self.fire_button.process(bool((self.pins_in >> PadButton.FIRE) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.FIRE_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.FIRE_RELEASE)

		event = self.fire2_button.process(bool((self.pins_in >> PadButton.FIRE2) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.FIRE2_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.FIRE2_RELEASE)

		event = self.up_button.process(bool((self.pins_in >> PadButton.UP) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.UP_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.UP_RELEASE)

		event = self.down_button.process(bool((self.pins_in >> PadButton.DOWN) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.DOWN_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.DOWN_RELEASE)

		event = self.left_button.process(bool((self.pins_in >> PadButton.LEFT) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.LEFT_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.LEFT_RELEASE)

		event = self.right_button.process(bool((self.pins_in >> PadButton.RIGHT) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.RIGHT_PRESS)
		elif event in (ButtonEvent.RELEASE, ButtonEvent.HOLDRELEASE): kernal.command(Command.RIGHT_RELEASE)

		event = self.power_button.process(bool((self.pins_in >> PadButton.POWER) & 1))
		if event == ButtonEvent.RELEASE: kernal.command(Command.POWER_SHORT_PRESS)
		elif event == ButtonEvent.HOLD: kernal.command(Command.POWER_LONG_PRESS)

		event = self.menu_button.process(bool((self.pins_in >> PadButton.MENU) & 1))
		if event == ButtonEvent.RELEASE: kernal.command(Command.MENU_SHORT_PRESS)
		elif event == ButtonEvent.HOLD: kernal.command(Command.MENU_LONG_PRESS)

		event = self.play_pause_button.process(bool((self.pins_in >> PadButton.PLAY_PAUSE) & 1))
		if event == ButtonEvent.PRESS: kernal.command(Command.PLAY_PAUSE_PRESS)

		event = self.bt_ble_button.process(bool((self.pins_in >> PadButton.BT) & 1))
		if event == ButtonEvent.RELEASE: kernal.command(Command.BT_BLE_SHORT_PRESS)
		elif event == ButtonEvent.HOLD: kernal.command(Command.BT_BLE_LONG_PRESS)

		event = self.next_button.process(bool((self.pins_in >> PadButton.NEXT) & 1))
		if event == ButtonEvent.RELEASE: kernal.command(Command.NEXT_SHORT_PRESS)
		elif event == ButtonEvent.HOLD: kernal.command(Command.NEXT_LONG_PRESS)

		event = self.prev_button.process(bool((self.pins_in >> PadButton.PREV) & 1))
		if event == ButtonEvent.RELEASE: kernal.command(Command.PREV_SHORT_PRESS)
		elif event == ButtonEvent.HOLD: kernal.command(Command.PREV_LONG_PRESS)


host_pad = Pad()
guest_pad = Pad()
