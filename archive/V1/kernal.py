import math

SAMPLERATE = 44100
FPS = 30

SAMPLERATE_INTERVAL = 1000000 / SAMPLERATE
FPS_INTERVAL = 1000000 / FPS


class Kernal:
	tck = 0
	time = 0
	delta = 0
	strip_timestamp = 0
	uptime_seconds = 0
	uptime_microseconds = 0

	@staticmethod
	def init():
		Kernal.tck = GETTIME()
		Kernal.time = Kernal.tck
		Kernal.strip_timestamp = Kernal.tck

	@staticmethod
	def loop():
		now = GETTIME()
		delta = (now - Kernal.tck) & 0xFFFFFFFF
		Kernal.tck = now
		Kernal.uptime_microseconds += delta
		if Kernal.uptime_microseconds >= 1000000:
			Kernal.uptime_microseconds -= 1000000
			Kernal.uptime_seconds += 1
		if (Kernal.tck - Kernal.strip_timestamp) & 0xFFFFFFFF >= FPS_INTERVAL:
			Kernal.strip_timestamp = Kernal.tck
			# render_pixels()
		while True:
			microseconds = Kernal.time % 1000000
			samplerate_step = math.floor(microseconds / SAMPLERATE_INTERVAL)
			while round(samplerate_step * SAMPLERATE_INTERVAL) <= microseconds:
				samplerate_step += 1
			samplerate_time = round(samplerate_step * SAMPLERATE_INTERVAL)
			gap = samplerate_time - microseconds
			if gap > ((Kernal.tck - Kernal.time) & 0xFFFFFFFF):
				return
			Kernal.delta = gap
			Kernal.time = (Kernal.time + gap) & 0xFFFFFFFF
			# render_audio()
