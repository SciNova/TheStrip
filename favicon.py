import os

from PIL import Image, ImageDraw, ImageFont

SIZE = 256
BG_COLOR = (30, 50, 80)
TEXT_COLOR = (255, 255, 255)
FONT_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "fonts", "nasalization.otf")

img = Image.new('RGB', (SIZE, SIZE), BG_COLOR)
draw = ImageDraw.Draw(img)

font = ImageFont.truetype(FONT_PATH, 180)
bbox = draw.textbbox((0, 0), "S", font=font)
x = (SIZE - (bbox[2] - bbox[0])) / 2 - bbox[0]
y = (SIZE - (bbox[3] - bbox[1])) / 2 - bbox[1]
draw.text((x, y), "S", fill=TEXT_COLOR, font=font)

img.save("favicon.ico", sizes=[(16, 16), (32, 32), (48, 48)])
