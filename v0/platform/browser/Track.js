import { Track as CoreTrack } from '../../core/audio/Track.js';

export class Track extends CoreTrack {
	serialize() {
		return {
			tempo: this.tempo,
			beatsPerMeasure: this.beatsPerMeasure,
			segments: this.segments.map((bars) =>
				bars.map((channels) =>
					channels.map((events) =>
						events.map((e) => ({
							sound: e.sound,
							note: e.note,
							position: e.position,
							duration: e.duration,
							volume: e.volume,
							offset: e.offset,
						}))
					)
				)
			),
		};
	}
}
