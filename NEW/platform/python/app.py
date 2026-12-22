import random
import time

from kernal import kernal
from application import application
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

game = None


def app_init():
	global game
	game = MoodLight()
	game.pixels = kernal.pixels


def app_loop():
	game.time = application.time
	game.delta = application.delta
	game.loop()


def app_command(command):
	game.command(command)


application.init = app_init
application.loop = app_loop
application.command = app_command

kernal.init()

while True:
	kernal.loop()
