import { Button, ButtonEvent } from './button.js';
import { Command } from '../../programs/Command.js';
import { kernal } from './kernal.js';

export class PadButton {
	static A = 0;
	static B = 1;
	static C = 2;
	static D = 3;
	static X = 4;
	static Y = 5;
	static Z = 6;
	static W = 7;
	static FIRE = 8;
	static FIRE2 = 9;
	static UP = 10;
	static DOWN = 11;
	static LEFT = 12;
	static RIGHT = 13;
	static POWER = 14;
	static MENU = 15;
	static PLAY_PAUSE = 16;
	static BT = 17;
	static BT_BLE = 17;
	static NEXT = 18;
	static PREV = 19;
}

export class Pad {
	pinsIn = 0;
	buttonA = new Button();
	buttonB = new Button();
	buttonC = new Button();
	buttonD = new Button();
	buttonX = new Button();
	buttonY = new Button();
	buttonZ = new Button();
	buttonW = new Button();
	fireButton = new Button();
	fire2Button = new Button();
	upButton = new Button();
	downButton = new Button();
	leftButton = new Button();
	rightButton = new Button();
	powerButton = new Button();
	menuButton = new Button();
	playPauseButton = new Button();
	btBleButton = new Button();
	nextButton = new Button();
	prevButton = new Button();

	loop() {
		let event;

		event = this.buttonA.process(!!((this.pinsIn >> PadButton.A) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.A_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.A_RELEASE);

		event = this.buttonB.process(!!((this.pinsIn >> PadButton.B) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.B_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.B_RELEASE);

		event = this.buttonC.process(!!((this.pinsIn >> PadButton.C) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.C_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.C_RELEASE);

		event = this.buttonD.process(!!((this.pinsIn >> PadButton.D) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.D_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.D_RELEASE);

		event = this.buttonX.process(!!((this.pinsIn >> PadButton.X) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.X_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.X_RELEASE);

		event = this.buttonY.process(!!((this.pinsIn >> PadButton.Y) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.Y_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.Y_RELEASE);

		event = this.buttonZ.process(!!((this.pinsIn >> PadButton.Z) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.Z_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.Z_RELEASE);

		event = this.buttonW.process(!!((this.pinsIn >> PadButton.W) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.W_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.W_RELEASE);

		event = this.fireButton.process(!!((this.pinsIn >> PadButton.FIRE) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.FIRE_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.FIRE_RELEASE);

		event = this.fire2Button.process(!!((this.pinsIn >> PadButton.FIRE2) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.FIRE2_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.FIRE2_RELEASE);

		event = this.upButton.process(!!((this.pinsIn >> PadButton.UP) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.UP_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.UP_RELEASE);

		event = this.downButton.process(!!((this.pinsIn >> PadButton.DOWN) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.DOWN_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.DOWN_RELEASE);

		event = this.leftButton.process(!!((this.pinsIn >> PadButton.LEFT) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.LEFT_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.LEFT_RELEASE);

		event = this.rightButton.process(!!((this.pinsIn >> PadButton.RIGHT) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.RIGHT_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) kernal.command(Command.RIGHT_RELEASE);

		event = this.powerButton.process(!!((this.pinsIn >> PadButton.POWER) & 1));
		if (event === ButtonEvent.RELEASE) kernal.command(Command.POWER_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) kernal.command(Command.POWER_LONG_PRESS);

		event = this.menuButton.process(!!((this.pinsIn >> PadButton.MENU) & 1));
		if (event === ButtonEvent.RELEASE) kernal.command(Command.MENU_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) kernal.command(Command.MENU_LONG_PRESS);

		event = this.playPauseButton.process(!!((this.pinsIn >> PadButton.PLAY_PAUSE) & 1));
		if (event === ButtonEvent.PRESS) kernal.command(Command.PLAY_PAUSE_PRESS);

		event = this.btBleButton.process(!!((this.pinsIn >> PadButton.BT) & 1));
		if (event === ButtonEvent.RELEASE) kernal.command(Command.BT_BLE_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) kernal.command(Command.BT_BLE_LONG_PRESS);

		event = this.nextButton.process(!!((this.pinsIn >> PadButton.NEXT) & 1));
		if (event === ButtonEvent.RELEASE) kernal.command(Command.NEXT_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) kernal.command(Command.NEXT_LONG_PRESS);

		event = this.prevButton.process(!!((this.pinsIn >> PadButton.PREV) & 1));
		if (event === ButtonEvent.RELEASE) kernal.command(Command.PREV_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) kernal.command(Command.PREV_LONG_PRESS);
	}
}

export const hostPad = new Pad();
export const guestPad = new Pad();
