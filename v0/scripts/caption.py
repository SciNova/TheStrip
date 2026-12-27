import csv
import os
import sys

import ffmpeg

TITLE = sys.argv[1]
ROOT_DIR = os.path.dirname(os.path.dirname(__file__))
VIDEO_PATH = os.path.join(ROOT_DIR, "var", "video", f"{TITLE}.mp4")
CSV_PATH = os.path.join(ROOT_DIR, "..", "video", "captions", f"{TITLE}.csv")
OUT_PATH = os.path.join(ROOT_DIR, "var", "video", f"{TITLE}.mp4")
from PIL import Image, ImageDraw, ImageFont, ImageFilter

WIDTH, HEIGHT, FPS = 720, 1280, 30

FONT_PATH = os.path.join(ROOT_DIR, "..", "fonts", "Ubuntu-Bold.ttf")
FONT_SIZE = 48
LINE_SPACING = 1.2
TEXT_COLOR = (255, 255, 255, 255)
FADE = 0.5

SAFE_ZONE = (0.1, 0.2, 0.9, 0.75)

SHADOW_OFFSET = (2, 3)
SHADOW_LAYERS = ((7, 150), (2, 200))


def add_shadow(image):
    pad = 3 * max(r for r, _ in SHADOW_LAYERS) + max(SHADOW_OFFSET)
    ox, oy = SHADOW_OFFSET
    size = (image.width + pad * 2, image.height + pad * 2)
    alpha = Image.new("L", size, 0)
    alpha.paste(image.getchannel("A"), (pad + ox, pad + oy))
    composite = Image.new("RGBA", size, (0, 0, 0, 0))
    for radius, opacity in SHADOW_LAYERS:
        mask = alpha.filter(ImageFilter.GaussianBlur(radius)).point(lambda a: a * opacity // 255)
        layer = Image.new("RGBA", size, (0, 0, 0, 0))
        layer.putalpha(mask)
        composite.alpha_composite(layer)
    composite.alpha_composite(image.convert("RGBA"), (pad, pad))
    return composite, pad


def wrap_text(text, font, draw, max_width):
    words = text.split()
    lines = []
    line = words[0]
    for word in words[1:]:
        candidate = line + " " + word
        if draw.textbbox((0, 0), candidate, font=font)[2] <= max_width:
            line = candidate
        else:
            lines.append(line)
            line = word
    lines.append(line)
    return lines


def render_caption(text, width, height):
    font = ImageFont.truetype(FONT_PATH, FONT_SIZE)
    tmp = Image.new("RGBA", (1, 1))
    draw = ImageDraw.Draw(tmp)

    left, top, right, bottom = SAFE_ZONE
    box_x0, box_y0 = int(width * left), int(height * top)
    box_x1, box_y1 = int(width * right), int(height * bottom)
    box_w, box_h = box_x1 - box_x0, box_y1 - box_y0

    lines = wrap_text(text, font, draw, box_w)
    line_height = int(FONT_SIZE * LINE_SPACING)
    block_h = line_height * len(lines)

    text_layer = Image.new("RGBA", (box_w, block_h), (0, 0, 0, 0))
    draw = ImageDraw.Draw(text_layer)
    for i, line in enumerate(lines):
        bbox = draw.textbbox((0, 0), line, font=font)
        line_w = bbox[2] - bbox[0]
        x = (box_w - line_w) // 2 - bbox[0]
        y = i * line_height - bbox[1]
        draw.text((x, y), line, font=font, fill=TEXT_COLOR)

    shadowed, pad = add_shadow(text_layer)

    canvas = Image.new("RGBA", (width, height), (0, 0, 0, 0))
    x = box_x0 + (box_w - shadowed.width) // 2
    y = box_y0 + (box_h - shadowed.height) // 2
    canvas.alpha_composite(shadowed, (x, y))
    return canvas


def read_captions(csv_path):
    rows = []
    with open(csv_path, newline="") as f:
        for row in csv.DictReader(f):
            rows.append((row["text"], float(row["timestamp"]), float(row["duration"])))
    return rows


def main():
    video_path, csv_path, out_path = VIDEO_PATH, CSV_PATH, OUT_PATH
    if not os.path.exists(csv_path):
        print("no captions file, skipping:", csv_path)
        return
    captions = read_captions(csv_path)

    video_duration = float(ffmpeg.probe(video_path)["format"]["duration"])
    captions = [c for c in captions if c[1] < video_duration]
    print("captions loaded:", len(captions))

    out_dir = os.path.join(ROOT_DIR, "build", TITLE)  # per-title, same as export.mjs/assembly.mjs
    os.makedirs(out_dir, exist_ok=True)
    png_paths = []
    input_video = ffmpeg.input(video_path)
    stream = input_video.video
    for i, (text, timestamp, duration) in enumerate(captions):
        png_path = os.path.join(out_dir, f".caption_{i}.png")
        render_caption(text, WIDTH, HEIGHT).save(png_path)
        png_paths.append(png_path)
        print("caption rendered:", i, repr(text))

        end = timestamp + duration
        window_start = timestamp - FADE
        window_len = duration + 2 * FADE
        overlay = (
            ffmpeg
            .input(png_path, loop=1, framerate=FPS, t=window_len, itsoffset=window_start)
            .filter("format", "rgba")
            .filter("fade", t="in", st=timestamp, d=FADE, alpha=1)
            .filter("fade", t="out", st=end - FADE, d=FADE, alpha=1)
        )
        stream = ffmpeg.overlay(stream, overlay, enable=f"between(t,{timestamp},{end})")

    tmp_path = out_path + ".tmp.mp4"
    (
        ffmpeg
        .output(stream, input_video.audio, tmp_path, vcodec="libx264", acodec="aac", pix_fmt="yuv420p", shortest=None)
        .overwrite_output()
        .run()
    )
    os.replace(tmp_path, out_path)
    print("wrote", out_path)

    for p in png_paths:
        os.remove(p)


if __name__ == "__main__":
    main()
