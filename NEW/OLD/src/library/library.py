from build.library.CROWD_CHEERING import CROWD_CHEERING
from build.library.CROWD_BOOING import CROWD_BOOING


class AudioClip:
	def __init__(self, data):
		self.size = len(data)
		self.data = data


class Library:
	sounds = [AudioClip(CROWD_CHEERING), AudioClip(CROWD_BOOING)]
