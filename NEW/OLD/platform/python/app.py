import os
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'core'))

import kernal


def GETTIME():
	return (time.monotonic_ns() // 1000) & 0xFFFFFFFF


kernal.GETTIME = GETTIME

def setup():
	kernal.kernal.init(0)


def loop():
	kernal.kernal.loop()


setup()
while True:
	loop()
