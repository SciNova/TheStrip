export class Audible {
	static CHEERING = 0;
	static BOOING = 1;

	constructor(data) {
		this.size = data.length;
		this.data = data;
	}
}
