export class Kernal {
	static SAMPLERATE = 44100;
	static FPS = 30;

	static SAMPLERATE_INTERVAL = 1000000 / Kernal.SAMPLERATE;
	static FPS_INTERVAL = 1000000 / Kernal.FPS;

	static tck = 0;
	static time = 0;
	static delta = 0;
	static strip_timestamp = 0;
	static uptime = {
		seconds: 0,
		microseconds: 0,
	};

	static init() {
		Kernal.tck = GETTIME();
		Kernal.time = Kernal.tck;
		Kernal.strip_timestamp = Kernal.tck;
	}

	static loop() {
		const now = GETTIME();
		const delta = (now - Kernal.tck) >>> 0;
		Kernal.tck = now;
		Kernal.uptime.microseconds += delta;
		if (Kernal.uptime.microseconds >= 1000000) {
			Kernal.uptime.microseconds -= 1000000;
			Kernal.uptime.seconds++;
		}
		if ((Kernal.tck - Kernal.strip_timestamp) >>> 0 >= Kernal.FPS_INTERVAL) {
			Kernal.strip_timestamp = Kernal.tck;
			// renderPixels()
		}
		for (;;) {
			const microseconds = Kernal.time % 1000000;
			let samplerateStep = Math.floor(microseconds / Kernal.SAMPLERATE_INTERVAL);
			while (Math.round(samplerateStep * Kernal.SAMPLERATE_INTERVAL) <= microseconds)
				samplerateStep++;
			const samplerateTime = Math.round(samplerateStep * Kernal.SAMPLERATE_INTERVAL);
			const gap = samplerateTime - microseconds;
			if (gap > ((Kernal.tck - Kernal.time) >>> 0))
				return;
			Kernal.delta = gap;
			Kernal.time = (Kernal.time + gap) >>> 0;
			// renderAudio()
		}
	}
}
