#!/usr/bin/env python3
"""Renders every part's colored .3mf (from generate_3mf.py) to a
transparent PNG, on the real VPS (not the DEBIAN-13 proot container -
see render_png.mjs's docstring for why). Syncs this whole products/
folder to its own dedicated remote folder, kept entirely separate from
video/'s own remote folder and node_modules.

Usage: python3 snapshot_vps.py [part ...]   (default: every part in PART_FILES)
"""
import subprocess
import sys
from pathlib import Path

from generate_3mf import PART_FILES

HERE = Path(__file__).resolve().parent
HOST = "root@reubeninstitute.duckdns.org"
REMOTE_DIR = "/root/TheStrip-products-snapshot"


def run(cmd):
	subprocess.run(cmd, check=True)


def main():
	parts = sys.argv[1:] or list(PART_FILES)

	run(["rsync", "-a", "--delete", "--exclude", "node_modules",
	     f"{HERE}/", f"{HOST}:{REMOTE_DIR}/"])

	run(["ssh", HOST,
	     f"cd {REMOTE_DIR} && "
	     f"[ -d node_modules/playwright ] || (npm install --omit=dev && npx playwright install chromium) && "
	     f"node render_png.mjs {' '.join(parts)}"])

	for part in parts:
		run(["scp", f"{HOST}:{REMOTE_DIR}/{part}.png", str(HERE / f"{part}.png")])
		print(HERE / f"{part}.png")


if __name__ == "__main__":
	main()
