import { Sample as CoreSample } from '../../core/audio/Sample.js';

export class Sample extends CoreSample {
	serialize() {
		return { data: this.data };
	}
}
