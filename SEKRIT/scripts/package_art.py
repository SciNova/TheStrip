#!/usr/bin/env python3
"""Draws the artwork for one package box.

Usage: python3 package_art.py <package.obj> <output-dir>

The package's SKU is the .obj file's name. Its size and style come from
packages.csv next to the .obj:
  plain   writes <SKU>-top.jpg: a black top with the logo and the SKU.
  retail  writes <SKU>-top.jpg (the cover photo with the logo and the SKU),
          <SKU>-side.jpg (an LED dot ring around the sides) and
          <SKU>-spread.jpg (top and sides together, for printing).
The cover photo is strip-package-cover.jpg next to the .obj; the fonts
are in ../fonts next to this script.
"""
import csv
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFilter, ImageFont

FONTS = Path(__file__).resolve().parent.parent / "fonts"
LOGO_FONT_PATH = FONTS / "nasalization.otf"
SKU_FONT_PATH = FONTS / "BebasNeue-Regular.ttf"

LOGO_BG_COLOR = (30, 50, 80)
TEXT_COLOR = (255, 255, 255)

LED_COLORS = [
    (255, 0, 0),
    (255, 127, 0),
    (255, 255, 0),
    (0, 255, 0),
    (0, 255, 255),
    (0, 0, 255),
    (139, 0, 255),
    (255, 255, 255),
]

PX_PER_MM = 4
LED_SPACING_TARGET_PX = 100
LED_DIAMETER_PX = 70
FEATHER_RADIUS_FRACTION = 50 / 1024
FEATHER_MARGIN_FRACTION = FEATHER_RADIUS_FRACTION * 2
LOGO_SIZE_FRACTION = 0.18
LOGO_MARGIN_FRACTION = 0.08


def logo_image(size_px):
    img = Image.new("RGB", (size_px, size_px), LOGO_BG_COLOR)
    draw = ImageDraw.Draw(img)
    font_big = ImageFont.truetype(str(LOGO_FONT_PATH), round(size_px * 0.30))
    strip_bbox = draw.textbbox((0, 0), "STRIP", font=font_big)
    strip_w = strip_bbox[2] - strip_bbox[0]
    draw.text(((size_px - strip_w) / 2, size_px * 0.375), "STRIP", fill=TEXT_COLOR, font=font_big)
    return img


def sku_image(text, height_px):
    font = ImageFont.truetype(str(SKU_FONT_PATH), height_px)
    bbox = ImageDraw.Draw(Image.new("RGBA", (1, 1))).textbbox((0, 0), text, font=font)
    img = Image.new("RGBA", (bbox[2] - bbox[0], bbox[3] - bbox[1]), (0, 0, 0, 0))
    ImageDraw.Draw(img).text((-bbox[0], -bbox[1]), text, fill=TEXT_COLOR, font=font)
    return img


def top_with_logo(background):
    width_px, depth_px = background.size
    logo_px = round(min(width_px, depth_px) * LOGO_SIZE_FRACTION)
    logo = logo_image(logo_px)
    margin = round(min(width_px, depth_px) * LOGO_MARGIN_FRACTION)
    background.paste(logo, (margin, margin), logo.convert("RGBA"))
    return background


def top_with_sku(background, product_sku):
    width_px, depth_px = background.size
    margin = round(min(width_px, depth_px) * LOGO_MARGIN_FRACTION)
    sku_height_px = round(min(width_px, depth_px) * LOGO_SIZE_FRACTION)
    sku = sku_image(product_sku, sku_height_px)
    background.paste(sku, (width_px - margin - sku.width, depth_px - margin - sku.height), sku)
    return background


def feathered_background(cover, width_px, height_px):
    src = Image.open(cover).convert("RGBA").resize((width_px, height_px), Image.LANCZOS)
    mask = Image.new("L", (width_px, height_px), 0)
    margin = round(min(width_px, height_px) * FEATHER_MARGIN_FRACTION)
    ImageDraw.Draw(mask).rectangle([margin, margin, width_px - margin, height_px - margin], fill=255)
    feather_radius = round(min(width_px, height_px) * FEATHER_RADIUS_FRACTION)
    mask = mask.filter(ImageFilter.GaussianBlur(radius=feather_radius))
    black_bg = Image.new("RGBA", (width_px, height_px), (0, 0, 0, 255))
    return Image.composite(src, black_bg, mask).convert("RGB")


def led_side_image(width_mm, depth_mm, height_mm):
    perimeter_px = round(2 * (width_mm + depth_mm) * PX_PER_MM)
    height_px = round(height_mm * PX_PER_MM)
    num_leds = max(4, round(perimeter_px / LED_SPACING_TARGET_PX))
    spacing = perimeter_px / num_leds
    radius = LED_DIAMETER_PX / 2
    center_y = height_px / 2

    img = Image.new("RGB", (perimeter_px, height_px), (0, 0, 0))
    draw = ImageDraw.Draw(img)
    for i in range(num_leds):
        center_x = i * spacing + spacing / 2
        color = LED_COLORS[i % len(LED_COLORS)]
        draw.ellipse([center_x - radius, center_y - radius, center_x + radius, center_y + radius], fill=color)
    return img


def top_spread_image(top, sides):
    sides = sides.resize((top.width, round(sides.height * top.width / sides.width)))
    spread = Image.new("RGB", (top.width, top.height + sides.height), (0, 0, 0))
    spread.paste(top, (0, 0))
    spread.paste(sides, (0, top.height))
    return spread


def package_row(obj):
    with open(obj.parent / "packages.csv", newline="") as fh:
        for row in csv.DictReader(fh):
            if row["SKU"] == obj.stem:
                return row
    sys.exit(f"{obj.stem}: no row in packages.csv")


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: package_art.py <package.obj> <output-dir>")
    obj, out = Path(sys.argv[1]), Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)

    row = package_row(obj)
    sku = row["SKU"]
    width_mm, depth_mm, height_mm = float(row["Width"]), float(row["Depth"]), float(row["Height"])
    width_px = round(width_mm * PX_PER_MM)
    depth_px = round(depth_mm * PX_PER_MM)

    if row["Style"] == "retail":
        top = feathered_background(obj.parent / "strip-package-cover.jpg", width_px, depth_px)
    else:
        top = Image.new("RGB", (width_px, depth_px), (0, 0, 0))
    top_with_logo(top)
    top_with_sku(top, sku)
    top.save(out / f"{sku}-top.jpg")

    if row["Style"] == "retail":
        sides = led_side_image(width_mm, depth_mm, height_mm)
        sides.save(out / f"{sku}-side.jpg")
        top_spread_image(top, sides).save(out / f"{sku}-spread.jpg")


if __name__ == "__main__":
    main()
