export class Settings {
	constructor(library) {
		this.apps = new Array(library.COUNT);
		let index = 0;
		for (let i = 0; i < library.apps.length; i++) {
			this.apps[index++] = library.apps[i];
		}
		for (let i = 0; i < library.games.length; i++) {
			this.apps[index++] = library.games[i];
		}
	}

	load() {
	}

	save() {
	}
}
