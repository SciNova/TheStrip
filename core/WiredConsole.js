import { System } from './System.js';
import { Audio } from './audio/Audio.js';
import { WiredPad } from './WiredPad.js';
import { Button, ButtonEvent } from './Button.js';
import { Command } from './Command.js';

export class WiredConsole {
	constructor(resolution, settings = null) {
		this.system = new System(resolution, null, settings);
		this.system.audio = new Audio(this.system);
		this.pads = [
			new WiredPad(this, 0),
			new WiredPad(this, 1),
		];
		this.inputs = [
			[false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false],
			[false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false],
		];
	}

	loop() {
		this.system.loop();

		const pad0 = this.pads[0];

		let event = pad0.buttons[Button.A].process(this.inputs[0][Button.A]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad0.id, Command.A_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad0.id, Command.A_RELEASE);

		event = pad0.buttons[Button.B].process(this.inputs[0][Button.B]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad0.id, Command.B_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad0.id, Command.B_RELEASE);

		event = pad0.buttons[Button.C].process(this.inputs[0][Button.C]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad0.id, Command.C_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad0.id, Command.C_RELEASE);

		event = pad0.buttons[Button.D].process(this.inputs[0][Button.D]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad0.id, Command.D_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad0.id, Command.D_RELEASE);

		pad0.buttons[Button.X].process(this.inputs[0][Button.X]);
		pad0.buttons[Button.Y].process(this.inputs[0][Button.Y]);
		pad0.buttons[Button.Z].process(this.inputs[0][Button.Z]);
		pad0.buttons[Button.W].process(this.inputs[0][Button.W]);

		event = pad0.buttons[Button.FIRE].process(this.inputs[0][Button.FIRE]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad0.id, Command.FIRE_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad0.id, Command.FIRE_RELEASE);

		event = pad0.buttons[Button.FIRE2].process(this.inputs[0][Button.FIRE2]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad0.id, Command.FIRE2_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad0.id, Command.FIRE2_RELEASE);

		event = pad0.buttons[Button.UP].process(this.inputs[0][Button.UP]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad0.id, Command.UP_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad0.id, Command.UP_RELEASE);

		event = pad0.buttons[Button.DOWN].process(this.inputs[0][Button.DOWN]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad0.id, Command.DOWN_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad0.id, Command.DOWN_RELEASE);

		event = pad0.buttons[Button.LEFT].process(this.inputs[0][Button.LEFT]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad0.id, Command.LEFT_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad0.id, Command.LEFT_RELEASE);

		event = pad0.buttons[Button.RIGHT].process(this.inputs[0][Button.RIGHT]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad0.id, Command.RIGHT_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad0.id, Command.RIGHT_RELEASE);

		event = pad0.buttons[Button.POWER].process(this.inputs[0][Button.POWER]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad0.id, Command.POWER_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad0.id, Command.POWER_LONG_PRESS);

		event = pad0.buttons[Button.MENU].process(this.inputs[0][Button.MENU]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad0.id, Command.MENU_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad0.id, Command.MENU_LONG_PRESS);

		event = pad0.buttons[Button.PAUSE].process(this.inputs[0][Button.PAUSE]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad0.id, Command.PAUSE_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad0.id, Command.PAUSE_LONG_PRESS);

		event = pad0.buttons[Button.BT].process(this.inputs[0][Button.BT]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad0.id, Command.BT_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad0.id, Command.BT_LONG_PRESS);

		event = pad0.buttons[Button.NEXT].process(this.inputs[0][Button.NEXT]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad0.id, Command.NEXT_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad0.id, Command.NEXT_LONG_PRESS);

		event = pad0.buttons[Button.PREV].process(this.inputs[0][Button.PREV]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad0.id, Command.PREV_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad0.id, Command.PREV_LONG_PRESS);

		const pad1 = this.pads[1];

		event = pad1.buttons[Button.A].process(this.inputs[1][Button.A]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad1.id, Command.A_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad1.id, Command.A_RELEASE);

		event = pad1.buttons[Button.B].process(this.inputs[1][Button.B]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad1.id, Command.B_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad1.id, Command.B_RELEASE);

		event = pad1.buttons[Button.C].process(this.inputs[1][Button.C]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad1.id, Command.C_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad1.id, Command.C_RELEASE);

		event = pad1.buttons[Button.D].process(this.inputs[1][Button.D]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad1.id, Command.D_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad1.id, Command.D_RELEASE);

		pad1.buttons[Button.X].process(this.inputs[1][Button.X]);
		pad1.buttons[Button.Y].process(this.inputs[1][Button.Y]);
		pad1.buttons[Button.Z].process(this.inputs[1][Button.Z]);
		pad1.buttons[Button.W].process(this.inputs[1][Button.W]);

		event = pad1.buttons[Button.FIRE].process(this.inputs[1][Button.FIRE]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad1.id, Command.FIRE_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad1.id, Command.FIRE_RELEASE);

		event = pad1.buttons[Button.FIRE2].process(this.inputs[1][Button.FIRE2]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad1.id, Command.FIRE2_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad1.id, Command.FIRE2_RELEASE);

		event = pad1.buttons[Button.UP].process(this.inputs[1][Button.UP]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad1.id, Command.UP_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad1.id, Command.UP_RELEASE);

		event = pad1.buttons[Button.DOWN].process(this.inputs[1][Button.DOWN]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad1.id, Command.DOWN_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad1.id, Command.DOWN_RELEASE);

		event = pad1.buttons[Button.LEFT].process(this.inputs[1][Button.LEFT]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad1.id, Command.LEFT_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad1.id, Command.LEFT_RELEASE);

		event = pad1.buttons[Button.RIGHT].process(this.inputs[1][Button.RIGHT]);
		if (event === ButtonEvent.PRESS) this.system.handleCommand(pad1.id, Command.RIGHT_PRESS);
		else if (event === ButtonEvent.RELEASE || event === ButtonEvent.HOLDRELEASE) this.system.handleCommand(pad1.id, Command.RIGHT_RELEASE);

		event = pad1.buttons[Button.POWER].process(this.inputs[1][Button.POWER]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad1.id, Command.POWER_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad1.id, Command.POWER_LONG_PRESS);

		event = pad1.buttons[Button.MENU].process(this.inputs[1][Button.MENU]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad1.id, Command.MENU_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad1.id, Command.MENU_LONG_PRESS);

		event = pad1.buttons[Button.PAUSE].process(this.inputs[1][Button.PAUSE]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad1.id, Command.PAUSE_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad1.id, Command.PAUSE_LONG_PRESS);

		event = pad1.buttons[Button.BT].process(this.inputs[1][Button.BT]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad1.id, Command.BT_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad1.id, Command.BT_LONG_PRESS);

		event = pad1.buttons[Button.NEXT].process(this.inputs[1][Button.NEXT]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad1.id, Command.NEXT_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad1.id, Command.NEXT_LONG_PRESS);

		event = pad1.buttons[Button.PREV].process(this.inputs[1][Button.PREV]);
		if (event === ButtonEvent.RELEASE) this.system.handleCommand(pad1.id, Command.PREV_SHORT_PRESS);
		else if (event === ButtonEvent.HOLD) this.system.handleCommand(pad1.id, Command.PREV_LONG_PRESS);
	}
}
