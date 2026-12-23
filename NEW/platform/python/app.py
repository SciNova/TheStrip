import random
import time

from kernal import kernal
from MoodLight import MoodLight


def GETTIME():
	return time.monotonic_ns() // 1000 & 0xFFFFFFFF


def RANDOM():
	return random.random()


def SEED(value):
	pass


def RENDER():
	pass


import builtins
builtins.GETTIME = GETTIME
builtins.RANDOM = RANDOM
builtins.SEED = SEED
builtins.RENDER = RENDER


def program_init():
	kernal.program = MoodLight()
	kernal.program.create = program_init
	kernal.program.pixels = kernal.pixels


program_init()
kernal.init()

while True:
	kernal.loop()
