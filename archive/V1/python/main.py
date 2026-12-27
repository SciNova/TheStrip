import os
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))

import kernal


def GETTIME():
	return (time.monotonic_ns() // 1000) & 0xFFFFFFFF


kernal.GETTIME = GETTIME

kernal.Kernal.init()
while True:
	kernal.Kernal.loop()
