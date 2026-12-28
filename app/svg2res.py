#!/usr/bin/env python3
# Converts one of TheStrip's panel SVGs (bezel rect + button rects/circles) into an
# Android layout XML plus one small VectorDrawable per distinct button. Dev-only, run
# by hand when the source SVGs change.
import os
import sys
import xml.etree.ElementTree as ET

SVG_NS = "{http://www.w3.org/2000/svg}"

# Cosmetic only: corner radius as a percentage of a rect button's own box. The real,
# panel-specific mm size/position lives in the layout, not here.
BUTTON_SIZE = 100
BUTTON_RADIUS = 12


def rounded_rect_path(x, y, w, h, r):
	if r <= 0:
		return f"M{x},{y} H{x+w} V{y+h} H{x} Z"
	return (
		f"M{x+r:g},{y:g} "
		f"H{x+w-r:g} A{r:g},{r:g} 0 0 1 {x+w:g},{y+r:g} "
		f"V{y+h-r:g} A{r:g},{r:g} 0 0 1 {x+w-r:g},{y+h:g} "
		f"H{x+r:g} A{r:g},{r:g} 0 0 1 {x:g},{y+h-r:g} "
		f"V{y+r:g} A{r:g},{r:g} 0 0 1 {x+r:g},{y:g} Z"
	)


def circle_path(cx, cy, r):
	return (
		f"M{cx-r:g},{cy:g} "
		f"A{r:g},{r:g} 0 0 1 {cx+r:g},{cy:g} "
		f"A{r:g},{r:g} 0 0 1 {cx-r:g},{cy:g} Z"
	)


def write_vector(path_file, viewport_w, viewport_h, fill, path_data):
	with open(path_file, "w") as f:
		f.write(
			'<vector xmlns:android="http://schemas.android.com/apk/res/android"\n'
			f'\tandroid:width="{viewport_w:g}dp" android:height="{viewport_h:g}dp"\n'
			f'\tandroid:viewportWidth="{viewport_w:g}" android:viewportHeight="{viewport_h:g}">\n'
			f'\t<path android:fillColor="{fill}" android:pathData="{path_data}" />\n'
			"</vector>\n"
		)


def main():
	if len(sys.argv) != 3:
		sys.exit(f"usage: {sys.argv[0]} <panel.svg> <layout.xml>")
	svg_path, layout_path = sys.argv[1:3]
	drawable_dir = "res/drawable"
	# Android resource file names must be lowercase; the bezel's drawable is named after the layout
	panel_name = os.path.splitext(os.path.basename(layout_path))[0]

	tree = ET.parse(svg_path)
	root = tree.getroot()
	width, height = root.get("width"), root.get("height")

	bezel = root.find(f"{SVG_NS}rect")
	write_vector(
		f"{drawable_dir}/{panel_name}.xml", float(width), float(height), bezel.get("fill"),
		rounded_rect_path(0, 0, float(width), float(height), float(bezel.get("rx")))
	)

	children = [("rect", el) for el in root.findall(f"{SVG_NS}rect")[1:]]
	children += [("circle", el) for el in root.findall(f"{SVG_NS}circle")]

	views = []
	for shape, el in children:
		name = el.get("data-code")
		drawable = name.lower()
		fill = el.get("fill")

		if shape == "rect":
			x, y = float(el.get("x")), float(el.get("y"))
			w, h = float(el.get("width")), float(el.get("height"))
			path_data = rounded_rect_path(0, 0, BUTTON_SIZE, BUTTON_SIZE, BUTTON_RADIUS)
		else:
			cx, cy, r = float(el.get("cx")), float(el.get("cy")), float(el.get("r"))
			x, y, w, h = cx - r, cy - r, 2 * r, 2 * r
			path_data = circle_path(BUTTON_SIZE / 2, BUTTON_SIZE / 2, BUTTON_SIZE / 2)

		write_vector(f"{drawable_dir}/{drawable}.xml", BUTTON_SIZE, BUTTON_SIZE, fill, path_data)

		views.append(
			'\t<View\n'
			f'\t\tandroid:id="@+id/{name}"\n'
			f'\t\tandroid:layout_width="{w:g}dp"\n'
			f'\t\tandroid:layout_height="{h:g}dp"\n'
			f'\t\tandroid:layout_marginStart="{x:g}dp"\n'
			f'\t\tandroid:layout_marginTop="{y:g}dp"\n'
			f'\t\tandroid:background="@drawable/{drawable}" />\n'
		)

	with open(layout_path, "w") as f:
		f.write(
			'<FrameLayout xmlns:android="http://schemas.android.com/apk/res/android"\n'
			f'\tandroid:layout_width="{width}dp"\n'
			f'\tandroid:layout_height="{height}dp"\n'
			f'\tandroid:background="@drawable/{panel_name}">\n\n'
			+ "\n".join(views)
			+ "\n</FrameLayout>\n"
		)


if __name__ == "__main__":
	main()
