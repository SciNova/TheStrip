from Blop import Blop
from crowd_cheering import crowd_cheering
from crowd_booing import crowd_booing

blops = [
	# SUCCESS
	Blop(crowd_cheering),
	# FAILURE
	Blop(crowd_booing),
	# HIT
	None,
	# MISS
	None,
	# SPAWN
	None,
	# WARNING
	None,
	# SHOOT
	None,
	# EXPLOSION
	None,
	# TICK
	None,
	# CHECKPOINT
	None,
]
