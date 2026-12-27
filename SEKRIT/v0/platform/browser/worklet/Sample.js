import { Sample as CoreSample } from '../../../core/audio/Sample.js';

export class Sample extends CoreSample {
	static deserialize(data) {
		return new Sample(data.data);
	}
}
