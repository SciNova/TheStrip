// A box over the page that tells things: the log, the keys, all kind of stuff.
// Its button in the bottom bar toggles it; one is open at a time.
export class Blab {
	static all = [];

	constructor() {
		this.element = document.createElement('div');
		this.element.className = 'blab';
		document.body.appendChild(this.element);
		Blab.all.push(this);
	}

	get isOpen() {
		return this.element.classList.contains('open');
	}

	open() {
		for (const blab of Blab.all) {
			blab.close();
		}
		this.element.classList.add('open');
	}

	close() {
		this.element.classList.remove('open');
	}

	toggle() {
		if (this.isOpen) {
			this.close();
		} else {
			this.open();
		}
	}

	write(text) {
		this.element.textContent = text;
	}
}
