const VOLUME_RANGE = 1.0;

export class VCA {
	audio_in = 0;
	control = 0;
	amount = 0;
	audio_out = 0;

	render() {
		const gain = 1 + this.control * this.amount * VOLUME_RANGE;
		this.audio_out = this.audio_in * gain;
	}
}
