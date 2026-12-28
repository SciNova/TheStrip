#!/usr/bin/env python3
# The Strip's brand images. Each function draws one at the given height in pixels
# (the side, for the square ones) and returns it as a PIL image; the caller saves
# it, serves it, or pastes it into something else.
#
#   python3 brand.py <function> <height> <output>   saves one of them to one file
import os
import sys

from PIL import Image, ImageDraw, ImageFont

FONT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'fonts', 'nasalization.otf')
WHITE = (255, 255, 255, 255)
BLUE = (30, 50, 80, 255)
# the same apparent brightness, differing only in hue
RGB_COLORS = [(230, 115, 115, 255), (52, 219, 52, 255), (139, 139, 235, 255)]

# proportions of the drawings these replace
WEBSITE_GAP = 12 / 68     # the gap between RGB and STRIP, of the height
BOX_WORD = 81 / 400       # the word's height, of the box's side
ICON_LETTER = 121 / 256   # the S's height, of the icon's side


def logo(height):
	"""White STRIP on transparent, cropped to the letters."""
	# measured at 1000, where rounding doesn't matter; the largest size not taller than asked
	bbox = ImageFont.truetype(FONT, 1000).getbbox('STRIP')
	font = ImageFont.truetype(FONT, int(1000 * height / (bbox[3] - bbox[1])))
	bbox = font.getbbox('STRIP')
	img = Image.new('RGBA', (bbox[2] - bbox[0], bbox[3] - bbox[1]), (0, 0, 0, 0))
	ImageDraw.Draw(img).text((-bbox[0], -bbox[1]), 'STRIP', fill=WHITE, font=font)
	return img


def website_logo(height):
	"""RGB standing upright in front of the logo, on transparent."""
	word = logo(height)

	# turned upright, RGB is as tall as the word: its width before turning is the word's height
	bbox = ImageFont.truetype(FONT, 1000).getbbox('RGB')
	font = ImageFont.truetype(FONT, int(1000 * word.height / (bbox[2] - bbox[0])))
	bbox = font.getbbox('RGB')
	rgb = Image.new('RGBA', (round(font.getlength('RGB')) - bbox[0], bbox[3] - bbox[1]), (0, 0, 0, 0))
	draw = ImageDraw.Draw(rgb)
	x = -bbox[0]
	for letter, color in zip('RGB', RGB_COLORS):
		draw.text((x, -bbox[1]), letter, fill=color, font=font)
		x += font.getlength(letter)
	rgb = rgb.rotate(90, expand=True)

	gap = round(height * WEBSITE_GAP)
	img = Image.new('RGBA', (rgb.width + gap + word.width, max(rgb.height, word.height)), (0, 0, 0, 0))
	img.paste(rgb, (0, (img.height - rgb.height) // 2), rgb)
	img.paste(word, (rgb.width + gap, (img.height - word.height) // 2), word)
	return img


def box_logo(size):
	"""The logo in the middle of a blue square, for the boxes."""
	word = logo(round(size * BOX_WORD))
	img = Image.new('RGBA', (size, size), BLUE)
	img.paste(word, ((size - word.width) // 2, (size - word.height) // 2), word)
	return img


def icon(size):
	"""White S in the middle of a transparent square."""
	height = round(size * ICON_LETTER)
	bbox = ImageFont.truetype(FONT, 1000).getbbox('S')
	font = ImageFont.truetype(FONT, int(1000 * height / (bbox[3] - bbox[1])))
	bbox = font.getbbox('S')
	img = Image.new('RGBA', (size, size), (0, 0, 0, 0))
	x = (size - (bbox[2] - bbox[0])) / 2 - bbox[0]
	y = (size - (bbox[3] - bbox[1])) / 2 - bbox[1]
	ImageDraw.Draw(img).text((x, y), 'S', fill=WHITE, font=font)
	return img


if __name__ == '__main__':
	if len(sys.argv) != 4:
		sys.exit(f'usage: {sys.argv[0]} logo|website_logo|box_logo|icon <height> <output>')
	name, height, output = sys.argv[1], int(sys.argv[2]), sys.argv[3]
	img = {'logo': logo, 'website_logo': website_logo, 'box_logo': box_logo, 'icon': icon}[name](height)
	if output.endswith('.ico'):
		img.save(output, sizes=[(16, 16), (32, 32), (48, 48)])
	else:
		img.save(output)
