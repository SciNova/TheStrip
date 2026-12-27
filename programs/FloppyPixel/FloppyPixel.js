import { Game } from '../Game.js';
import { Command } from '../Command.js';
import { Color } from '../Color.js';

class Bird {
	position = 0.0;
	speed = 0.0;

	boost() {
		this.speed = 20.0;
	}

	update(game) {
		this.speed -= 20.0 * game.delta / 1000000;
		this.position += this.speed * game.delta / 1000000;
		if (this.position < 0.0)
			this.position = 0.0;
		if (this.position > game.resolution - 1.0)
			this.position = game.resolution - 1.0;
	}
}

class Terrain {
	height = 0.0;
	baseHeight = 0.0;
	fluctuation = 0.0;
	speed = 0.0;

	update(game) {
		this.height += (game.rnd() * 2.0 - 1.0) * this.speed * game.resolution * game.delta / 1000000;

		const minH = this.baseHeight - this.fluctuation * game.resolution;
		const maxH = this.baseHeight + this.fluctuation * game.resolution;
		if (this.height < minH)
			this.height = minH;
		if (this.height > maxH)
			this.height = maxH;
	}
}

export class FloppyPixel extends Game {
	bird = new Bird();
	topTerrain = new Terrain();
	bottomTerrain = new Terrain();

	gap = 0.5;
	gapPosition = 0.5;
	fluctuation = 0.1;

	constructor() {
		super();
		this.bird.position = this.resolution / 2.0;
	}

	loop() {
		let t = this.time / 60000000.0;
		if (t > 1.0)
			t = 1.0;

		this.gap = 0.5 - (0.5 - 0.2) * t;
		this.fluctuation = 0.0 + (0.3 - 0.0) * t;

		this.topTerrain.fluctuation = 0.0 + (0.15 - 0.0) * t;
		this.bottomTerrain.fluctuation = this.topTerrain.fluctuation;

		this.topTerrain.speed = 0.1 + (1.0 - 0.1) * t;
		this.bottomTerrain.speed = this.topTerrain.speed;

		const gapCenter = this.gapPosition * this.resolution;
		const gapSize = this.gap * this.resolution;

		this.topTerrain.baseHeight = this.resolution - (gapCenter + gapSize / 2.0);
		this.bottomTerrain.baseHeight = gapCenter - gapSize / 2.0;

		this.topTerrain.update(this);
		this.bottomTerrain.update(this);
		this.bird.update(this);

		for (let i = 0; i < this.resolution; i++)
			this.pixels[i] = 0x00007F;

		const topHeight = Math.floor(this.topTerrain.height + 0.5);
		for (let i = 0; i < topHeight; i++)
			this.pixels[this.resolution - 1 - i] = Color.RED;

		const bottomHeight = Math.floor(this.bottomTerrain.height + 0.5);
		for (let i = 0; i < bottomHeight; i++)
			this.pixels[i] = Color.RED;

		const birdIdx = Math.floor(this.bird.position + 0.5);
		if (birdIdx >= 0 && birdIdx < this.resolution)
			this.pixels[birdIdx] = Color.YELLOW;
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
				this.bird.boost();
				break;
		}
	}
}
