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
		"cd /host/STRIP/TheStrip/SEKRIT/products && python3 generate_3mf.py"
"""
import csv
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
OPENSCAD_WASM = Path("/root/openscad-wasm/openscad.js")

# parts.csv's SKU column doesn't match these .scad basenames 1:1 (e.g.
# MPP-bottom is p-mpp-x-bottom.scad) - parts.csv is the human-facing
# name/color list, this maps each actual file to its SKU there.
PART_FILES = {
	"p-mp-b-button": "MP-B-button",
	"p-mpp-square-button-white": "MPP-square-button-white",
	"p-mpp-square-button-red": "MPP-square-button-red",
	"p-mpp-square-button-green": "MPP-square-button-green",
	"p-mpp-square-button-blue": "MPP-square-button-blue",
	"p-mpp-square-button-yellow": "MPP-square-button-yellow",
	"p-mpp-round-button-black": "MPP-round-button-black",
	"p-ap-button": "AP-button",
	"p-ap-button-red": "AP-button-red",
	"p-ap-button-green": "AP-button-green",
	"p-ap-button-blue": "AP-button-blue",
	"p-ap-button-yellow": "AP-button-yellow",
	"p-mpp-encoder": "MPP-encoder",
	"p-mpp-x-bottom": "MPP-bottom",
	"p-mp-b-top": "MP-B-top",
	"p-mp-b-bottom": "MP-B-bottom",
	"p-mp-b-5c-top": "MP-B-5C-top",
	"p-mpp-x-top": "MPP-X-top",
	"p-mpp-ee-top": "MPP-EE-top",
	"p-ap-f-top": "AP-F-top",
	"p-ap-f-bottom": "AP-F-bottom",
	"p-ap-abc-top": "AP-ABC-top",
	"p-ap-abc-bottom": "AP-ABC-bottom",
	"p-ap-abcd-top": "AP-ABCD-top",
	"p-ap-abcd-bottom": "AP-ABCD-bottom",
}


def load_colors():
	"""SKU -> OpenSCAD color name, from parts.csv's own Color column
	(e.g. DARK_GRAY -> darkgray, a name OpenSCAD itself recognizes)."""
	with open(HERE / "parts.csv", newline="") as fh:
		return {row["SKU"]: row["Color"].lower().replace("_", "") for row in csv.DictReader(fh)}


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
	parts = sys.argv[1:] or list(PART_FILES)
	colors = load_colors()
	failed = [p for p in parts if not export_colored(p, colors[PART_FILES[p]])]
	if failed:
		sys.exit(f"failed: {', '.join(failed)}")
