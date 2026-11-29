export class Recorder {
	constructor(system) {
		this.system = system;
		this.recording = [];
	}

	record(padId, command) {
		this.recording.push([padId, command, this.system.game.time]);
	}
}
