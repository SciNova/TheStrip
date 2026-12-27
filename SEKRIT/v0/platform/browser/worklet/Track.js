import { Track as CoreTrack } from '../../../core/audio/Track.js';
import { SoundEvent } from '../../../core/audio/SoundEvent.js';

export class Track extends CoreTrack {
	static deserialize(data) {
		const track = new Track();
		track.tempo = data.tempo;
		track.beatsPerMeasure = data.beatsPerMeasure;
		track.segments = data.segments.map((bars) =>
			bars.map((channels) =>
				channels.map((events) =>
					events.map((e) => new SoundEvent(e.sound, e.note, e.position, e.duration, e.volume, e.offset))
				)
			)
		);
		return track;
	}
}
