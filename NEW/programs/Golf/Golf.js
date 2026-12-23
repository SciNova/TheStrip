import { Game } from '../Game.js';
import { Command } from '../Command.js';
import { Color } from '../Color.js';

class Hole {
	location = 0.0;
	radius = 0.0;

	contains(location) {
		return Math.abs(location - this.location) <= this.radius;
	}

	render(game) {
		const center = Math.round(this.location - game.viewportOffset);
		const span = Math.round(this.radius);
		for (let i = center - span; i <= center + span; i++) {
			if (i >= 0 && i < game.resolution)
				game.pixels[i] = i === center ? Color.BLACK : 0x003300;
		}
	}
}

const ObstacleType = {
	SAND: 0,
	LAKE: 1,
	CONCRETE: 2,
};

class Obstacle {
	type = ObstacleType.SAND;
	location = 0.0;
	size = 0.0;

	contains(location) {
		return location >= this.location && location < this.location + this.size;
	}

	speedFactor() {
		switch (this.type) {
			case ObstacleType.SAND: return 0.5;
			case ObstacleType.LAKE: return 0.25;
			default: return 1.0;
		}
	}

	render(game) {
		let color;
		switch (this.type) {
			case ObstacleType.SAND: color = 0x998033; break;
			case ObstacleType.LAKE: color = Color.CYAN; break;
			default: color = Color.GRAY; break;
		}
		const start = Math.round(this.location - game.viewportOffset);
		for (let i = 0; i < this.size; i++) {
			if (start + i >= 0 && start + i < game.resolution)
				game.pixels[start + i] = color;
		}
	}
}

class Ball {
	static GRAVITY = 10.0;
	static DRAG = 1.5;
	static HEIGHT_MARGIN = 1.2;
	static MAX_SHADOW = 30.0;

	location = 0.0;
	height = 0.0;
	apex = 0.0;
	vx = 0.0;
	vy = 0.0;
	isFlying = false;
	visible = true;

	hit(angle, speed, direction) {
		this.vx = speed * Math.cos(angle) * direction;
		this.vy = speed * Math.sin(angle);
		this.height = 0.0;
		this.apex = 0.0;
		this.isFlying = true;
	}

	update(game) {
		if (!this.isFlying)
			return;
		if (this.height > this.apex)
			this.apex = this.height;
		if (this.apex > 0.0) {
			const drag = 1.0 - Ball.DRAG * (1.0 - this.height / this.apex) * game.delta / 1000000;
			this.vx *= drag > 0.0 ? drag : 0.0;
		}
		this.vy -= Ball.GRAVITY * game.delta / 1000000;
		this.location += this.vx * game.delta / 1000000;
		this.height += this.vy * game.delta / 1000000;
		if (this.height <= 0.0) {
			this.height = 0.0;
			this.isFlying = false;
		}
	}

	render(game) {
		if (!this.visible)
			return;

		const pixel = Math.round(this.location - game.viewportOffset);
		const center = Math.floor(game.resolution / 2);
		let heightFraction = this.height / (game.resolution / 4.0 * Ball.HEIGHT_MARGIN);
		if (heightFraction > 1.0)
			heightFraction = 1.0;

		if (heightFraction > 0.0 && center > 0) {
			const shadowDistance = Math.round(Math.abs(pixel - center) / center * Ball.MAX_SHADOW * heightFraction);
			const shadowPixel = pixel < center ? pixel + shadowDistance : pixel - shadowDistance;
			if (shadowPixel >= 0 && shadowPixel < game.resolution)
				game.pixels[shadowPixel] = 0x333333;
		}

		if (pixel >= 0 && pixel < game.resolution)
			game.pixels[pixel] = Color.WHITE;
	}
}

const PlayerState = {
	AIMING: 0,
	WALKING: 1,
	ADVANCING: 2,
};

class Player {
	static MAX_ANGLE = Math.PI / 4;
	static POWER_FREQUENCY = 0.6;
	static BAR_LENGTH = 10;
	static WALK_SECONDS_PER_SCREEN = 4.0;
	static TEE_OFFSET_FRACTION = 1 / 6;

	state = PlayerState.AIMING;
	ball = new Ball();
	location = 0.0;
	walkTarget = 0.0;
	speed = 0.0;
	power = 0.0;
	charging = false;
	chargeStartTime = 0;
	holed = false;

	startCharge(game) {
		if (this.state !== PlayerState.AIMING || this.ball.isFlying)
			return;
		this.charging = true;
		this.chargeStartTime = game.time;
	}

	release(game) {
		if (!this.charging)
			return;
		this.charging = false;
		this.holed = false;
		const direction = game.holes[game.currentHole].location < this.ball.location ? -1 : 1;
		this.ball.hit(Player.MAX_ANGLE * this.power, this.power * game.maxSpeed, direction);
	}

	walk(game) {
		const terrain = game.terrainAt(this.location);
		const step = this.speed * (terrain ? terrain.speedFactor() : 1.0) * game.delta / 1000000;
		const remaining = this.walkTarget - this.location;

		if (Math.abs(remaining) > step) {
			this.location += remaining < 0.0 ? -step : step;
			return;
		}

		this.location = this.walkTarget;
		if (this.holed) {
			this.ball.location = this.walkTarget;
			this.ball.visible = true;
			this.state = PlayerState.ADVANCING;
		} else {
			this.state = PlayerState.AIMING;
		}
		this.holed = false;
	}

	update(game) {
		const wasFlying = this.ball.isFlying;
		this.ball.update(game);
		this.ball.render(game);

		if (wasFlying && !this.ball.isFlying) {
			const hole = game.holes[game.currentHole];
			this.holed = hole.contains(this.ball.location);
			if (this.holed) {
				this.ball.visible = false;
				this.walkTarget = hole.location + Player.TEE_OFFSET_FRACTION * game.resolution;
			} else {
				this.walkTarget = this.ball.location;
			}
		}

		if (this.state === PlayerState.AIMING) {
			if (!this.ball.isFlying && this.location !== this.ball.location) {
				this.state = PlayerState.WALKING;
				this.charging = false;
			} else if (this.charging) {
				this.power = 0.5 - 0.5 * Math.cos(((game.time - this.chargeStartTime) >>> 0) / 1000000 * Player.POWER_FREQUENCY * 2.0 * Math.PI);
			}
		} else if (this.state === PlayerState.WALKING) {
			this.walk(game);
		}
	}

	render(game) {
		const direction = game.holes[game.currentHole].location < this.location ? -1 : 1;

		let pixel = Math.round(this.location - game.viewportOffset);
		if (this.location === this.ball.location)
			pixel -= direction;
		if (pixel >= 0 && pixel < game.resolution)
			game.pixels[pixel] = Color.BLUE;

		if (!this.charging)
			return;
		const fillCount = Math.round(this.power * Player.BAR_LENGTH);
		for (let i = 0; i < fillCount; i++) {
			const barPixel = pixel - direction * (i + 1);
			if (barPixel >= 0 && barPixel < game.resolution)
				game.pixels[barPixel] = Color.LIGHT_GRAY;
		}
	}
}

export class Golf extends Game {
	static FIELD_SCREENS = 20;
	static HOLE_COUNT = 18;
	static START_RADIUS_FRACTION = 1 / 10;
	static END_RADIUS_FRACTION = 1 / 60;
	static SCROLL_SECONDS = 10.0;
	static MAX_OBSTACLES_PER_GAP = 3;
	static BASE_OBSTACLE_SIZE_FRACTION = 1 / 6;
	static CONCRETE_CLEARANCE_FRACTION = 1 / 8;

	holes = [];
	currentHole = 0;
	obstacles = [];
	player = new Player();

	maxSpeed;
	fieldLength;
	scrollSpeed;
	scrollDirection = 0;
	viewportOffset = 0.0;

	constructor() {
		super();
		this.maxSpeed = Math.sqrt(this.resolution * Ball.GRAVITY);
		this.fieldLength = Golf.FIELD_SCREENS * this.resolution;
		this.scrollSpeed = this.fieldLength / Golf.SCROLL_SECONDS;

		const playerStart = this.resolution / 5;
		const gap = this.resolution * 3 / 5;
		for (let i = 0; i < Golf.HOLE_COUNT; i++) {
			const t = i / (Golf.HOLE_COUNT - 1);
			const hole = new Hole();
			hole.location = playerStart + gap * (i + 1);
			hole.radius = this.resolution * (Golf.START_RADIUS_FRACTION + (Golf.END_RADIUS_FRACTION - Golf.START_RADIUS_FRACTION) * t);
			this.holes.push(hole);
		}
		this.placeObstacles();

		this.player.location = playerStart;
		this.player.walkTarget = playerStart;
		this.player.ball.location = playerStart;
		this.player.speed = this.resolution / Player.WALK_SECONDS_PER_SCREEN;
	}

	placeObstacles() {
		for (let i = 0; i < Golf.HOLE_COUNT - 1; i++) {
			const from = this.holes[i].location;
			const to = this.holes[i + 1].location;
			const t = i / (Golf.HOLE_COUNT - 2);
			const count = Math.round(t * Golf.MAX_OBSTACLES_PER_GAP);
			const typeCount = t > 2 / 3 ? 3 : (t > 1 / 3 ? 2 : 1);

			const first = this.obstacles.length;
			for (let j = 0; j < count; j++) {
				const obstacle = new Obstacle();
				const type = Math.floor(this.rnd() * typeCount);
				obstacle.type = type < typeCount ? type : typeCount - 1;
				obstacle.size = this.resolution * Golf.BASE_OBSTACLE_SIZE_FRACTION * (0.6 + t * 0.8) * (0.7 + this.rnd() * 0.6);
				const room = to - from - obstacle.size;

				for (let attempt = 0; attempt < 20; attempt++) {
					obstacle.location = from + this.rnd() * (room > 0.0 ? room : 0.0);
					if (this.fits(obstacle, first)) {
						this.obstacles.push(obstacle);
						break;
					}
				}
			}
		}
	}

	fits(obstacle, first) {
		for (let i = first; i < this.obstacles.length; i++) {
			const other = this.obstacles[i];
			const needsClearance = obstacle.type === ObstacleType.CONCRETE || other.type === ObstacleType.CONCRETE;
			const clearance = needsClearance ? this.resolution * Golf.CONCRETE_CLEARANCE_FRACTION : 0.0;
			if (obstacle.location < other.location + other.size + clearance && other.location < obstacle.location + obstacle.size + clearance)
				return false;
		}
		return true;
	}

	terrainAt(location) {
		for (const obstacle of this.obstacles) {
			if (obstacle.contains(location))
				return obstacle;
		}
		return null;
	}

	updateViewport() {
		if (this.player.ball.isFlying || this.player.state === PlayerState.WALKING) {
			const hole = this.holes[this.currentHole].location;
			const low = Math.min(hole, this.player.location, this.player.ball.location);
			const high = Math.max(hole, this.player.location, this.player.ball.location);
			this.viewportOffset = (low + high) / 2 - this.resolution / 2;
		} else if (this.player.state === PlayerState.ADVANCING && this.currentHole < Golf.HOLE_COUNT - 1) {
			const target = (this.player.location + this.holes[this.currentHole + 1].location) / 2 - this.resolution / 2;
			const step = this.player.speed * this.delta / 1000000;
			const remaining = target - this.viewportOffset;
			if (Math.abs(remaining) <= step) {
				this.viewportOffset = target;
				this.currentHole += 1;
				this.player.state = PlayerState.AIMING;
			} else {
				this.viewportOffset += remaining < 0.0 ? -step : step;
			}
		} else {
			this.viewportOffset += this.scrollDirection * this.scrollSpeed * this.delta / 1000000;
		}
		this.viewportOffset = Math.max(0.0, Math.min(this.fieldLength - this.resolution, this.viewportOffset));
	}

	loop() {
		this.updateViewport();

		for (let i = 0; i < this.resolution; i++)
			this.pixels[i] = Color.DARK_GREEN;
		for (const obstacle of this.obstacles)
			obstacle.render(this);
		for (const hole of this.holes)
			hole.render(this);

		this.player.update(this);
		this.player.render(this);
	}

	command(command) {
		switch (command) {
			case Command.FIRE_PRESS:
				this.player.startCharge(this);
				break;

			case Command.FIRE_RELEASE:
				this.player.release(this);
				break;

			case Command.LEFT_PRESS:
				this.scrollDirection = -1;
				break;

			case Command.RIGHT_PRESS:
				this.scrollDirection = 1;
				break;

			case Command.LEFT_RELEASE:
				if (this.scrollDirection === -1)
					this.scrollDirection = 0;
				break;

			case Command.RIGHT_RELEASE:
				if (this.scrollDirection === 1)
					this.scrollDirection = 0;
				break;
		}
	}
}
