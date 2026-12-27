import { Game } from '../Game.js';
import { Command } from '../Command.js';

class Player {
	static LOW_SIZE = 3;
	static HIGH_SIZE = 15;
	static GRAVITY = 4.0;
	static JUMP_SPEED = 2.828;

	height = 0.0;
	speed = 0.0;
	isJumping = false;

	jump() {
		if (!this.isJumping) {
			this.isJumping = true;
			this.speed = Player.JUMP_SPEED;
		}
	}

	update(game) {
		if (!this.isJumping)
			return;
		this.speed -= Player.GRAVITY * game.delta / 1000000;
		this.height += this.speed * game.delta / 1000000;
		if (this.height <= 0.0) {
			this.height = 0.0;
			this.speed = 0.0;
			this.isJumping = false;
		}
	}

	render(game) {
		let size = Player.LOW_SIZE + Math.floor(this.height * (Player.HIGH_SIZE - Player.LOW_SIZE));
		if (size % 2 === 0)
			size += 1;
		const color = Math.floor(0x99 + (0xFF - 0x99) * this.height) << 8;

		const start = Math.floor(game.resolution * 0.3) - Math.floor(size / 2);
		for (let i = start; i < start + size; i++) {
			if (i >= 0 && i < game.resolution)
				game.pixels[i] = color;
		}
	}
}

class Obstacle {
	static LOW_SIZE = 1;
	static HIGH_SIZE = 15;

	height = 0.0; // 0 = no obstacle

	render(game, position) {
		let size = Obstacle.LOW_SIZE + Math.floor(this.height * (Obstacle.HIGH_SIZE - Obstacle.LOW_SIZE));
		if (size % 2 === 0)
			size += 1;
		const color = Math.floor(0x99 + (0xCC - 0x99) * this.height) * 0x010101;

		const start = position - Math.floor(size / 2);
		for (let i = start; i < start + size; i++) {
			if (i >= 0 && i < game.resolution)
				game.pixels[i] = color;
		}

		const center = Math.floor(game.resolution / 2);
		const shadowSize = Math.floor(Math.abs(position - center) * size / center);
		const shadowStart = position < center ? start + size : start - shadowSize;
		for (let i = shadowStart; i < shadowStart + shadowSize; i++) {
			if (i >= 0 && i < game.resolution)
				game.pixels[i] = 0x333333;
		}
	}
}

export class Brontosaurus extends Game {
	static MIN_GAP = 50;
	static MAX_GAP = 70;
	static MIN_HEIGHT = 0.1;
	static MAX_HEIGHT = 0.5;
	static SPEED = 30.0;

	player = new Player();
	obstacles = Array.from({ length: this.resolution }, () => new Obstacle());
	gap = 0;
	positionRemainder = 0.0;

	loop() {
		this.player.update(this);

		this.positionRemainder += Brontosaurus.SPEED * this.delta / 1000000;
		while (this.positionRemainder >= 1.0) {
			this.positionRemainder -= 1.0;

			for (let i = 0; i < this.resolution - 1; i++)
				this.obstacles[i].height = this.obstacles[i + 1].height;
			this.obstacles[this.resolution - 1].height = 0.0;

			this.gap -= 1;
			if (this.gap <= 0) {
				this.obstacles[this.resolution - 1].height = Brontosaurus.MIN_HEIGHT + this.rnd() * (Brontosaurus.MAX_HEIGHT - Brontosaurus.MIN_HEIGHT);
				this.gap = Brontosaurus.MIN_GAP + Math.floor(this.rnd() * (Brontosaurus.MAX_GAP - Brontosaurus.MIN_GAP + 1));
			}
		}

		this.clear();
		for (let i = 0; i < this.resolution; i++) {
			if (this.obstacles[i].height > 0.0)
				this.obstacles[i].render(this, i);
		}
		this.player.render(this);
	}

	command(command) {
		switch (command) {
			case Command.A_PRESS:
			case Command.B_PRESS:
			case Command.C_PRESS:
			case Command.D_PRESS:
			case Command.X_PRESS:
			case Command.Y_PRESS:
			case Command.Z_PRESS:
			case Command.W_PRESS:
			case Command.FIRE_PRESS:
			case Command.FIRE2_PRESS:
			case Command.UP_PRESS:
			case Command.DOWN_PRESS:
			case Command.LEFT_PRESS:
			case Command.RIGHT_PRESS:
				this.player.jump();
				break;
		}
	}
}
