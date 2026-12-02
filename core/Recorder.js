export class Recorder {
	constructor(system) {
		this.system = system;
		this.recording = [];
	}

	record(pad, command) {
		this.recording.push([pad, command, this.system.game.time]);
	}
}
