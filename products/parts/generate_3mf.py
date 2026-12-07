#!/usr/bin/env python3
"""Exports every part listed in parts.csv (by its .scad basename, not
its SKU - see PART_FILES below) to a colored .3mf, overwriting the
existing one in this same folder. Uses the 2026.11-RC0 WASM OpenSCAD
build (/root/openscad-wasm/openscad.js in the DEBIAN-13 container) -
the installed native OpenSCAD silently drops color() on every export
path (confirmed on both CLI PNG and 3MF export), a known upstream bug
fixed only in that newer release.

Run inside the container:
	python ~/DevLab/DevLab.py DEBIAN-13 login -- \\
		"cd /host/STRIP/TheStrip/products && python3 generate_3mf.py"
"""
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
OPENSCAD_WASM = Path("/root/openscad-wasm/openscad.js")
COLOR = "gray"

# parts.csv's SKU column doesn't match these .scad basenames 1:1 (e.g.
# MPP-bottom is p-mpp-x-bottom.scad) - parts.csv is the human-facing
# name list, this is the actual file list.
PART_FILES = [
	"p-mp-b-button",
	"p-mpp-square-button",
	"p-mpp-round-button",
	"p-mpp-encoder",
	"p-mpp-x-bottom",
	"p-mp-b-top",
	"p-mp-b-bottom",
	"p-mp-b-5c-top",
	"p-mpp-x-top",
	"p-mpp-ee-top",
	"p-ap-f-top",
	"p-ap-f-bottom",
	"p-ap-abc-top",
	"p-ap-abc-bottom",
	"p-ap-abcd-top",
	"p-ap-abcd-bottom",
]


def export_colored(part, color):
	part_file = HERE / f"{part}.scad"
	if not part_file.exists():
		print(f"skipping {part}: no such file {part_file}", file=sys.stderr)
		return False

	wrapper = HERE / f".{part}-wrapper.scad"
	wrapper.write_text(
		f'module __part() {{ include <{part}.scad> }}\n'
		f'color("{color}") __part();\n'
	)
	try:
		subprocess.run(
			["node", str(OPENSCAD_WASM), str(wrapper), "-o", str(HERE / f"{part}.3mf")],
			check=True, cwd=HERE,
		)
		return True
	finally:
		wrapper.unlink()


if __name__ == "__main__":
	parts = sys.argv[1:] or PART_FILES
	failed = [p for p in parts if not export_colored(p, COLOR)]
	if failed:
		sys.exit(f"failed: {', '.join(failed)}")
