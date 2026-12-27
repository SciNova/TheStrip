#!/usr/bin/env python3
"""Exports one .scad file to one .3mf.

Usage: python3 scad_3mf.py <input.scad> <output.3mf>

The part's SKU is the .scad file's name. If a parts.csv next to the
.scad has a row for that SKU, the part is exported in that row's color;
otherwise it is exported as it is. Runs `openscad` from the PATH, which
must be a version that keeps color() in its 3MF export (2026.11 or newer).
"""
import csv
import subprocess
import sys
from pathlib import Path


def color_for(scad):
	table = scad.parent / "parts.csv"
	if not table.exists():
		return None
	with open(table, newline="") as fh:
		for row in csv.DictReader(fh):
			if row["SKU"] == scad.stem:
				return row["Color"].lower().replace("_", "")
	return None


def main():
	if len(sys.argv) != 3:
		sys.exit("usage: scad_3mf.py <input.scad> <output.3mf>")
	scad, output = Path(sys.argv[1]), Path(sys.argv[2])

	color = color_for(scad)
	if color is None:
		subprocess.run(["openscad", str(scad), "-o", str(output)], check=True)
		return

	wrapper = scad.parent / f".{scad.stem}-wrapper.scad"
	wrapper.write_text(
		f'module __part() {{ include <{scad.name}> }}\n'
		f'color("{color}") __part();\n'
	)
	try:
		subprocess.run(["openscad", str(wrapper), "-o", str(output)], check=True)
	finally:
		wrapper.unlink()


if __name__ == "__main__":
	main()
