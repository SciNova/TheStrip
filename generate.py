"""Generates the Mini Pads family's .obj files (mp-b, mp-n, mp-d, mp-bd,
mp-bn): plain rounded-corner boxes (no .mtl, no texture - just geometry,
left to the viewer's default gray material). Named MP-B/MP-N/MP-D here
(ProductStudio's own SKUs); TheStrip repo's own hardware docs still call
these panels PB/PN/PD (docs/svg/PB.svg etc) - this rename is local to
ProductStudio, not a rename of the real hardware spec.

Footprint (150 x 50mm) matches the PB/PN/PD panel SVGs under docs/svg/
in TheStrip repo; heights come from the real component constraints each
top needs to clear (a plain button PCB for MP-N, a full rotary-encoder
body for MP-D). MP-D additionally gets its two encoder knobs modeled as
plain cylinders sharing its mesh, sized and placed to match the two
circles in the PD panel SVG, at a low-profile encoder's real ~8mm knob
height. mp-bd is the real assembled product: MP-B with MP-D snapped on
top, stacked along Y rather than two separate standalone pieces.
"""

import os
from pathlib import Path

from PIL import Image, ImageDraw, ImageFilter, ImageFont

# meshkit.py lives next to this script (ProductStudio's root); every
# generated file (.obj and the static textures alike) belongs in
# products/ regardless of where this script is run from, so every
# relative path below (write_obj's own f"{name}.obj" included) resolves
# against that directory instead of the caller's cwd.
from meshkit import (Mesh, add_dome, add_extrusion, check_mesh, circle_pts, cylinder_wall_xy, finalize_y_up,
                      punctured_polygon, quad, rectangle_face, rectangle_wall, rounded_box, rounded_rect_profile,
                      wall_corner, write_obj)

ROOT = Path(__file__).resolve().parent / "products"
os.chdir(ROOT)

PACKAGES_DIR = ROOT / "packages"
PACKAGES_DIR.mkdir(exist_ok=True)

WIDTH = 150
DEPTH = 50
CORNER_RADIUS = 8

# --- Top-face art (logo + SKU code, and the S-series' own photo/LED-ring
# style) - plain functions, no per-product classes: every SKU's texture
# is just another file this same script writes alongside its .obj/.mtl,
# the same way its geometry is. See PACKAGES/RETAIL_PACKAGES below for
# where these get called per SKU. ---

LOGO_FONT_PATH = ROOT / "nasalization.otf"
SKU_FONT_PATH = ROOT / "BebasNeue-Regular.ttf"
BACKGROUND_PATH = ROOT / "sx-top.jpg"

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
    """The product's own SKU code (e.g. "PB", not a package's "PK-PB") in
    Bebas Neue - tall/condensed so it stays legible at the small size a
    corner label needs. Sized to a fixed glyph height (not a fixed box,
    like `logo_image`'s square), since the string's width varies a lot
    across SKUs (PB vs PA-ABCD)."""
    font = ImageFont.truetype(str(SKU_FONT_PATH), height_px)
    bbox = ImageDraw.Draw(Image.new("RGBA", (1, 1))).textbbox((0, 0), text, font=font)
    img = Image.new("RGBA", (bbox[2] - bbox[0], bbox[3] - bbox[1]), (0, 0, 0, 0))
    ImageDraw.Draw(img).text((-bbox[0], -bbox[1]), text, fill=TEXT_COLOR, font=font)
    return img


def top_with_logo(background):
    """Pastes the logo onto `background` in its top-left corner, sized and
    margined the same fraction of the box's own footprint on every SKU -
    the one placement rule, applied regardless of whatever `background`
    itself is (a photo, a flat color, ...)."""
    width_px, depth_px = background.size
    logo_px = round(min(width_px, depth_px) * LOGO_SIZE_FRACTION)
    logo = logo_image(logo_px)
    margin = round(min(width_px, depth_px) * LOGO_MARGIN_FRACTION)
    background.paste(logo, (margin, margin), logo.convert("RGBA"))
    return background


def top_with_sku(background, product_sku):
    """Pastes the SKU code onto `background` in its bottom-right corner -
    the opposite corner from `top_with_logo` (top-left), same margin
    fraction, sized to the logo's own height so the two read as one
    matched pair."""
    width_px, depth_px = background.size
    margin = round(min(width_px, depth_px) * LOGO_MARGIN_FRACTION)
    sku_height_px = round(min(width_px, depth_px) * LOGO_SIZE_FRACTION)
    sku = sku_image(product_sku, sku_height_px)
    background.paste(sku, (width_px - margin - sku.width, depth_px - margin - sku.height), sku)
    return background


def feathered_background(width_px, height_px):
    src = Image.open(BACKGROUND_PATH).convert("RGBA").resize((width_px, height_px), Image.LANCZOS)
    mask = Image.new("L", (width_px, height_px), 0)
    margin = round(min(width_px, height_px) * FEATHER_MARGIN_FRACTION)
    ImageDraw.Draw(mask).rectangle([margin, margin, width_px - margin, height_px - margin], fill=255)
    feather_radius = round(min(width_px, height_px) * FEATHER_RADIUS_FRACTION)
    mask = mask.filter(ImageFilter.GaussianBlur(radius=feather_radius))
    black_bg = Image.new("RGBA", (width_px, height_px), (0, 0, 0, 255))
    return Image.composite(src, black_bg, mask).convert("RGB")


def led_side_image(width_mm, depth_mm, height_mm):
    """LED dot ring, one continuous pattern unrolled across all 4 sides.

    Dot spacing (not count) is what scales with box size, so the ring
    always wraps around the full perimeter with no seam or gap.
    """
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
    """Top panel plus the unfolded side ring, laid out as a print-ready
    spread - a real deliverable (sent to print), not one of the viewer's
    own textures."""
    sides = sides.resize((top.width, round(sides.height * top.width / sides.width)))
    spread = Image.new("RGB", (top.width, top.height + sides.height), (0, 0, 0))
    spread.paste(top, (0, 0))
    spread.paste(sides, (0, top.height))
    return spread


def generate_plain_top(name, product_sku, width_mm, depth_mm):
    """Writes <name>-top.jpg: a flat black top face with just the logo and
    SKU code - the plain package boxes' own style (PK-PB/PN/PD/PA-*)."""
    width_px = round(width_mm * PX_PER_MM)
    depth_px = round(depth_mm * PX_PER_MM)
    top = Image.new("RGB", (width_px, depth_px), (0, 0, 0))
    top_with_logo(top)
    top_with_sku(top, product_sku)
    top.save(PACKAGES_DIR / f"{name}-top.jpg")


def generate_retail_top(name, product_sku, width_mm, depth_mm, height_mm):
    """Writes <name>-top.jpg, <name>-side.jpg and <name>-spread.jpg: the
    S-series' own retail style - a feathered product photo plus the logo
    and SKU code on top, an LED dot ring wrapped around the sides, and a
    print-ready spread combining both."""
    width_px = round(width_mm * PX_PER_MM)
    depth_px = round(depth_mm * PX_PER_MM)
    top = feathered_background(width_px, depth_px)
    top_with_logo(top)
    top_with_sku(top, product_sku)
    top.save(PACKAGES_DIR / f"{name}-top.jpg")

    sides = led_side_image(width_mm, depth_mm, height_mm)
    sides.save(PACKAGES_DIR / f"{name}-side.jpg")

    top_spread_image(top, sides).save(PACKAGES_DIR / f"{name}-spread.jpg")

# PA-F: the arcade button's base, same flat-top/flat-bottom rounded-corner
# style as PB/PN/PD (keeping that "iPhone" silhouette on purpose now,
# since it's what lets parts butt flush against each other), just at
# arcade scale. The button itself is a real dome (see add_dome) rather
# than a flat knob - base_radius matches PA-F.svg's circle (r=40).
PA_F_WIDTH = 100
PA_F_DEPTH = 100
PA_F_HEIGHT = 50
PA_F_BUTTON_RADIUS = 40
PA_F_BUTTON_HEIGHT = 30


def build_pa_f():
    mesh = Mesh()
    add_extrusion(mesh, rounded_rect_profile(PA_F_WIDTH, PA_F_DEPTH, CORNER_RADIUS), 0, PA_F_HEIGHT)
    add_dome(mesh, 0, 0, PA_F_BUTTON_RADIUS, PA_F_BUTTON_HEIGHT, PA_F_HEIGHT)
    finalize_y_up(mesh)
    return mesh


# PA-ABC / PA-ABCD: same box/dome dimensions as PA-F, repeated across
# one shared box - each button keeps PA-F's own 100x100mm cell, radius,
# and rise, just placed side by side and colored, matching docs/svg/
# PA-ABC.svg / PA-ABCD.svg (300x100 / 400x100mm panels, r=40 circles at
# 100mm centers). Colors reuse PN's own red/green/blue/yellow materials
# rather than inventing new ones - same ABCD convention, just on a dome.
PA_ABC_COLORS = ["red", "green", "blue"]
PA_ABCD_COLORS = ["red", "green", "blue", "yellow"]


def build_pa_multi(colors):
    """Returns (mesh, width, box_face_count, groups) in the same shape
    build_pn/write_pn already use for an arbitrary number of colored
    button groups on top of one shared box."""
    width = PA_F_WIDTH * len(colors)
    mesh = Mesh()
    add_extrusion(mesh, rounded_rect_profile(width, PA_F_DEPTH, CORNER_RADIUS), 0, PA_F_HEIGHT)
    box_face_count = len(mesh.faces)

    groups = []
    for i, material in enumerate(colors):
        cx = -width / 2 + PA_F_WIDTH * (i + 0.5)
        start = len(mesh.faces)
        add_dome(mesh, cx, 0, PA_F_BUTTON_RADIUS, PA_F_BUTTON_HEIGHT, PA_F_HEIGHT)
        groups.append((material, start, len(mesh.faces)))

    finalize_y_up(mesh)
    return mesh, width, box_face_count, groups

PB_HEIGHT = 10  # bare base enclosure
MP_B_TOP_THICKNESS = 2  # p-mp-b-top's own slab thickness
PN_HEIGHT = 7   # Nintendo-style button top

# Matches the PD panel SVG: two circles, r=20, centered at SVG x=45/105
# (i.e. +-30mm either side of the 150mm-wide panel's own center), both
# at the panel's vertical mid-line (SVG cy=25 -> 0mm from center, since
# DEPTH=50's own center is already 25).
PD_HEIGHT = 15
KNOB_RADIUS = 20
KNOB_HEIGHT = 8
KNOB_OFFSET_X = 30


# Matches the PN panel SVG: each (x, y, w, h) rect/circle converted from
# its top-left-origin SVG coords to the box's own centered (x, z) coords
# via box_x = svg_x + w/2 - WIDTH/2, box_z = svg_y + h/2 - DEPTH/2.
PN_BUTTON_SIZE = 14
PN_BUTTON_RADIUS = 2
PN_BUTTON_HEIGHT = 2
PN_FIRE_RADIUS = 8
# Direction buttons: white. ABCD: the same brightness-matched muted
# RGBY used elsewhere in this kit's branding (red/green/blue from the
# logo work, yellow computed the same way - equal BT.601 luma, same
# HLS saturation). Fire buttons: a gray clearly darker than PB's own
# body color (102,102,102), not a color at all.
PN_SQUARE_BUTTONS = [
    ((-56, 0), "white"),    # L
    ((-20, 0), "white"),    # R
    ((-38, -14), "white"),  # U
    ((-38, 14), "white"),   # D
    ((8, 10), "red"),       # BA
    ((26, 10), "green"),    # BB
    ((44, 10), "blue"),     # BC
    ((62, 10), "yellow"),   # BD
]
PN_FIRE_BUTTONS = [
    (23, -11),  # F1
    (49, -11),  # F2
]


def build_pn():
    """Returns (mesh, box_face_count, groups): box_face_count marks
    where the plain box ends and the first button begins - write_pn
    tags it with pn.mtl's own untextured "default" material (rather
    than leaving it with no usemtl at all), since an object that mixes
    unmarked faces with later usemtl groups isn't a case this kit's
    other multi-material SKUs rely on, and left the box rendering as
    the OBJLoader/MaterialCreator's own fallback instead of this
    viewer's intended plain gray. groups is an ordered list of
    (material_name, start, end) face-index ranges, one per button, for
    write_pn to tag with its own usemtl."""
    mesh = Mesh()
    add_extrusion(mesh, rounded_rect_profile(WIDTH, DEPTH, CORNER_RADIUS), 0, PN_HEIGHT)
    box_face_count = len(mesh.faces)

    groups = []

    def add_button(profile, material):
        start = len(mesh.faces)
        add_extrusion(mesh, profile, PN_HEIGHT, PN_HEIGHT + PN_BUTTON_HEIGHT)
        groups.append((material, start, len(mesh.faces)))

    for (cx, cz), material in PN_SQUARE_BUTTONS:
        profile = [(cx + x, cz + z) for x, z in rounded_rect_profile(PN_BUTTON_SIZE, PN_BUTTON_SIZE, PN_BUTTON_RADIUS)]
        add_button(profile, material)
    for cx, cz in PN_FIRE_BUTTONS:
        add_button(circle_pts(cx, cz, PN_FIRE_RADIUS, n=32), "firegray")

    finalize_y_up(mesh)
    return mesh, box_face_count, groups


def write_pn(name, mesh, box_face_count, groups, comment):
    """Like write_pbpd, but for an arbitrary number of material groups
    instead of a fixed two: the box's own faces are written first with
    no usemtl (so it keeps the plain default every other SKU gets),
    then each button's face range gets its own usemtl in turn."""
    bad_edges, dup_verts, degenerate = check_mesh(mesh)
    assert not bad_edges, f"{name}: not watertight: {bad_edges}"
    assert not dup_verts, f"{name}: duplicate vertex ids"
    assert not degenerate, f"{name}: {degenerate} degenerate triangle(s)"
    with open(f"{name}.obj", "w") as fh:
        fh.write(f"o {name.upper()}\n")
        fh.write(f"mtllib {name}.mtl\n")
        fh.write(f"# {comment}\n")
        for x, y, z in mesh.verts:
            fh.write(f"v {x:g} {y:g} {z:g}\n")
        fh.write("\n")
        fh.write("usemtl default\n")
        for face in mesh.faces[:box_face_count]:
            fh.write("f " + " ".join(str(i) for i in face) + "\n")
        for material, start, end in groups:
            fh.write(f"usemtl {material}\n")
            for face in mesh.faces[start:end]:
                fh.write("f " + " ".join(str(i) for i in face) + "\n")
    print(f"{name}.obj: {len(mesh.verts)} verts, {len(mesh.faces)} faces")


def build_pbpn():
    """PB with PN snapped on top - same reasoning as build_pbpd: one
    continuous box extrusion (0 to PB_HEIGHT+PN_HEIGHT), since PB and
    PN share the exact same footprint and radius, with the wall split
    into two segments at y=PB_HEIGHT purely so PB's share can be
    tagged "body" while PN's own share stays "default". PN's buttons
    then sit on top of that, exactly as in build_pn, just shifted up
    by PB_HEIGHT."""
    mesh = Mesh()
    profile = rounded_rect_profile(WIDTH, DEPTH, CORNER_RADIUS)
    punctured_polygon(mesh, profile, z=0, flip=True)
    cylinder_wall_xy(mesh, profile, 0, profile, PB_HEIGHT)
    body_face_count = len(mesh.faces)

    cylinder_wall_xy(mesh, profile, PB_HEIGHT, profile, PB_HEIGHT + PN_HEIGHT)
    punctured_polygon(mesh, profile, z=PB_HEIGHT + PN_HEIGHT)
    box_face_count = len(mesh.faces)

    groups = []
    top = PB_HEIGHT + PN_HEIGHT

    def add_button(button_profile, material):
        start = len(mesh.faces)
        add_extrusion(mesh, button_profile, top, top + PN_BUTTON_HEIGHT)
        groups.append((material, start, len(mesh.faces)))

    for (cx, cz), material in PN_SQUARE_BUTTONS:
        button_profile = [(cx + x, cz + z) for x, z in rounded_rect_profile(PN_BUTTON_SIZE, PN_BUTTON_SIZE, PN_BUTTON_RADIUS)]
        add_button(button_profile, material)
    for cx, cz in PN_FIRE_BUTTONS:
        add_button(circle_pts(cx, cz, PN_FIRE_RADIUS, n=32), "firegray")

    finalize_y_up(mesh)
    return mesh, body_face_count, box_face_count, groups


def write_pbpn(name, mesh, body_face_count, box_face_count, groups, comment):
    """Like write_pbpd, but PN's own share (box_face_count onward) is
    itself multi-material (the button groups), so it's written the
    same three-part way write_pn uses for PN alone: "body" for PB's
    share, "default" for PN's own box, then each button's own usemtl."""
    bad_edges, dup_verts, degenerate = check_mesh(mesh)
    assert not bad_edges, f"{name}: not watertight: {bad_edges}"
    assert not dup_verts, f"{name}: duplicate vertex ids"
    assert not degenerate, f"{name}: {degenerate} degenerate triangle(s)"
    with open(f"{name}.obj", "w") as fh:
        fh.write(f"o {name.upper()}\n")
        fh.write(f"mtllib {name}.mtl\n")
        fh.write(f"# {comment}\n")
        for x, y, z in mesh.verts:
            fh.write(f"v {x:g} {y:g} {z:g}\n")
        fh.write("\n")
        fh.write("usemtl body\n")
        for face in mesh.faces[:body_face_count]:
            fh.write("f " + " ".join(str(i) for i in face) + "\n")
        fh.write("usemtl default\n")
        for face in mesh.faces[body_face_count:box_face_count]:
            fh.write("f " + " ".join(str(i) for i in face) + "\n")
        for material, start, end in groups:
            fh.write(f"usemtl {material}\n")
            for face in mesh.faces[start:end]:
                fh.write("f " + " ".join(str(i) for i in face) + "\n")
    print(f"{name}.obj: {len(mesh.verts)} verts, {len(mesh.faces)} faces")


def add_pd_body(mesh, y_base):
    """Appends a PD body (box + two knobs) into `mesh`, with its own
    base sitting at `y_base` instead of always 0 - used by the
    standalone `pd` SKU (y_base=0)."""
    add_extrusion(mesh, rounded_rect_profile(WIDTH, DEPTH, CORNER_RADIUS), y_base, y_base + PD_HEIGHT)
    for cx in (-KNOB_OFFSET_X, KNOB_OFFSET_X):
        add_extrusion(mesh, circle_pts(cx, 0, KNOB_RADIUS, n=32), y_base + PD_HEIGHT, y_base + PD_HEIGHT + KNOB_HEIGHT)


def build_pd():
    mesh = Mesh()
    add_pd_body(mesh, 0)
    finalize_y_up(mesh)
    return mesh


def build_pbpd():
    """PB with PD snapped on top. Built as one continuous box extrusion
    (0 to PB_HEIGHT+PD_HEIGHT) rather than PB's box plus a separate PD
    body, since both share the exact same footprint and corner radius -
    a second internal cap right at the seam would be redundant (and
    non-watertight: check_mesh correctly rejects two solids glued
    across an identical, fully-coincident boundary ring, since the
    shared vertices end up with 4 faces on each edge instead of 2).

    The wall itself is still split into two segments at y=PB_HEIGHT
    (sharing that one ring, no cap between them) purely so PB's share
    of the faces can be told apart from PD's afterward and tagged with
    a different material - `body_face_count` marks where that split
    falls in the finished face list, for `write_pbpd` to use."""
    mesh = Mesh()
    profile = rounded_rect_profile(WIDTH, DEPTH, CORNER_RADIUS)
    punctured_polygon(mesh, profile, z=0, flip=True)
    cylinder_wall_xy(mesh, profile, 0, profile, PB_HEIGHT)
    body_face_count = len(mesh.faces)

    cylinder_wall_xy(mesh, profile, PB_HEIGHT, profile, PB_HEIGHT + PD_HEIGHT)
    punctured_polygon(mesh, profile, z=PB_HEIGHT + PD_HEIGHT)
    for cx in (-KNOB_OFFSET_X, KNOB_OFFSET_X):
        add_extrusion(mesh, circle_pts(cx, 0, KNOB_RADIUS, n=32),
                       PB_HEIGHT + PD_HEIGHT, PB_HEIGHT + PD_HEIGHT + KNOB_HEIGHT)
    finalize_y_up(mesh)
    return mesh, body_face_count


def write_pbpd(name, mesh, body_face_count, comment):
    """Like `validate_and_write`, but for pbpd specifically: splits the
    face list at `body_face_count` and writes `usemtl body`/`usemtl
    default` (both already defined in pb.mtl) around the two halves,
    so PB's share of the combined piece renders in its own darker
    material while PD's share (and the knobs) keep the plain default
    the viewer already falls back to for every untextured SKU."""
    bad_edges, dup_verts, degenerate = check_mesh(mesh)
    assert not bad_edges, f"{name}: not watertight: {bad_edges}"
    assert not dup_verts, f"{name}: duplicate vertex ids"
    assert not degenerate, f"{name}: {degenerate} degenerate triangle(s)"
    with open(f"{name}.obj", "w") as fh:
        fh.write(f"o {name.upper()}\n")
        fh.write(f"mtllib {name}.mtl\n")
        fh.write(f"# {comment}\n")
        for x, y, z in mesh.verts:
            fh.write(f"v {x:g} {y:g} {z:g}\n")
        fh.write("\n")
        fh.write("usemtl body\n")
        for face in mesh.faces[:body_face_count]:
            fh.write("f " + " ".join(str(i) for i in face) + "\n")
        fh.write("usemtl default\n")
        for face in mesh.faces[body_face_count:]:
            fh.write("f " + " ".join(str(i) for i in face) + "\n")
    print(f"{name}.obj: {len(mesh.verts)} verts, {len(mesh.faces)} faces")


def validate_and_write(name, mesh, comment, header_extra=(), allow_open=False):
    """allow_open=True skips the watertight check - for a genuinely
    open, single-sided panel (e.g. rectangle_face(t=0), a bare lid with
    no thickness), which has no second face for its boundary edges to
    share and isn't a bug the way an open edge on a solid normally is."""
    bad_edges, dup_verts, degenerate = check_mesh(mesh)
    assert allow_open or not bad_edges, f"{name}: not watertight: {bad_edges}"
    assert not dup_verts, f"{name}: duplicate vertex ids"
    assert not degenerate, f"{name}: {degenerate} degenerate triangle(s)"
    write_obj(f"{name}.obj", [f"o {name.upper()}", *header_extra, f"# {comment}"], mesh)
    print(f"{name}.obj: {len(mesh.verts)} verts, {len(mesh.faces)} faces")


def add_box_bump(mesh, x_lo, x_hi, y_lo, y_hi, z_lo, z_hi):
    """A small box solid (native x/y/z-up convention, pre-finalize_y_up) -
    six quad faces, each wound so its normal points outward, used for the
    system-button bumps on MP-B's long wall (see build_mp_b)."""
    c = {}
    for xi, x in ((0, x_lo), (1, x_hi)):
        for yi, y in ((0, y_lo), (1, y_hi)):
            for zi, z in ((0, z_lo), (1, z_hi)):
                c[(xi, yi, zi)] = mesh.v(x, y, z)

    def f(*keys):
        mesh.f(*(c[k] for k in keys))

    f((0, 0, 0), (0, 0, 1), (0, 1, 1), (0, 1, 0))  # -X
    f((1, 0, 0), (1, 1, 0), (1, 1, 1), (1, 0, 1))  # +X
    f((0, 0, 0), (1, 0, 0), (1, 0, 1), (0, 0, 1))  # -Y
    f((0, 1, 1), (1, 1, 1), (1, 1, 0), (0, 1, 0))  # +Y
    f((0, 0, 0), (0, 1, 0), (1, 1, 0), (1, 0, 0))  # -Z
    f((0, 1, 1), (0, 0, 1), (1, 0, 1), (1, 1, 1))  # +Z


# MP-B's 6 system buttons, on the long wall facing the player, phone-
# edge-button style: the group of 4 (MENU/PREV/NEXT/PAUSE) on the left,
# the group of 2 (POWER/BT) on the right, a small gap between buttons
# within each group, a much wider gap between the two groups, and larger
# margins at both ends to clear the box's own rounded corners. Buttons
# shrunk to 12mm (from an initial, corner-colliding 15mm) with the edge
# margins grown to 10mm; whatever's left over all goes into the one
# middle gap: 150 = 2*10 (margins) + 6*12 (buttons) + 4*5 (the 3 small
# gaps inside the group of 4, plus the 1 inside the group of 2) + 1
# middle gap -> middle gap = 38mm. Rough first pass, sizes easy to tune
# once checked against the real hardware.
MP_B_BUTTON_WIDTH = 12
MP_B_EDGE_MARGIN = 10
MP_B_SMALL_GAP = 5
# Buttons live on the wall facing +Z now (see build_mp_b's add_box_bump
# call), not -Z like the first pass - a viewer facing that wall has
# their own right hand toward -X, not +X, so the group of 2 (POWER/BT)
# goes first here (negative X) to stay on their right.
MP_B_BUTTON_GROUPS = [["POWER", "BT"], ["MENU", "PREV", "NEXT", "PAUSE"]]
MP_B_SMALL_GAP_COUNT = sum(len(group) - 1 for group in MP_B_BUTTON_GROUPS)
MP_B_MIDDLE_GAP = (WIDTH - 2 * MP_B_EDGE_MARGIN - 6 * MP_B_BUTTON_WIDTH
                   - MP_B_SMALL_GAP_COUNT * MP_B_SMALL_GAP)
MP_B_BUTTON_HEIGHT = 6  # vertical extent on the 10mm wall, centered
MP_B_BUTTON_PROTRUSION = 2


def add_system_buttons(mesh):
    """MP-B's 6 system button bumps (see MP_B_BUTTON_GROUPS above) -
    shared by build_mp_b and build_mp_b_5c, since the battery cavity
    only changes the top face, not this wall."""
    cursor = -WIDTH / 2 + MP_B_EDGE_MARGIN
    z_lo = (PB_HEIGHT - MP_B_BUTTON_HEIGHT) / 2
    z_hi = z_lo + MP_B_BUTTON_HEIGHT
    for g, group in enumerate(MP_B_BUTTON_GROUPS):
        for i, _button in enumerate(group):
            add_box_bump(mesh, cursor, cursor + MP_B_BUTTON_WIDTH,
                         DEPTH / 2, DEPTH / 2 + MP_B_BUTTON_PROTRUSION,
                         z_lo, z_hi)
            cursor += MP_B_BUTTON_WIDTH
            if i < len(group) - 1:
                cursor += MP_B_SMALL_GAP
        if g < len(MP_B_BUTTON_GROUPS) - 1:
            cursor += MP_B_MIDDLE_GAP


def build_mp_b():
    mesh = Mesh()
    add_extrusion(mesh, rounded_rect_profile(WIDTH, DEPTH, CORNER_RADIUS), 0, PB_HEIGHT)
    box_face_count = len(mesh.faces)
    add_system_buttons(mesh)
    finalize_y_up(mesh)
    return mesh, box_face_count


# mtllib/usemtl so MP-B keeps its own darker material (mp-b.mtl's "body")
# on every regeneration, instead of silently reverting to the plain,
# untextured style every other standalone SKU in this kit uses. Button
# bumps share the same "body" material - same part, same material.
mp_b_mesh, mp_b_box_face_count = build_mp_b()
validate_and_write("mp-b", mp_b_mesh,
                    f"{WIDTH} x {DEPTH} x {PB_HEIGHT}mm, corner radius {CORNER_RADIUS}mm, "
                    f"6x system button {MP_B_BUTTON_WIDTH}x{MP_B_BUTTON_HEIGHT}mm on the long wall",
                    header_extra=["mtllib mp-b.mtl", "usemtl body"])


# MP-B-5C: same base + buttons as MP-B, plus an open battery cavity cut
# into the top face for a BL-5C cell (real cell: 53x34x5.5mm) - centered
# on the top, no lid, since the snap-on panel covers it once assembled.
# Sized with a little clearance over the bare cell for insertion/fit.
MP_B_5C_CAVITY_X = 55
MP_B_5C_CAVITY_Z = 36
MP_B_5C_CAVITY_Y = 6


# The USB-C socket slot: on the back wall (opposite the system buttons -
# a cable plugged in there runs away from the player, never sideways or
# toward them), centered in the strip of room between the left edge and
# the battery cavity (the side that holds the PCB; POWER/BT's side, on
# the front face, from the player's own point of view looking at it -
# the same side reversed when looking at the back face instead, since
# you're now facing the opposite way). Just the cutout itself for now,
# no connector geometry - a reasonable practical USB-C panel knockout,
# 10 x 4mm, centered vertically on the 10mm wall.
MP_B_5C_USB_WIDTH = 10
MP_B_5C_USB_HEIGHT = 4
# A real through-hole in a zero-thickness wall has no 2nd face for its
# own rim to share, so check_mesh correctly refuses it as non-manifold -
# giving the slot a short recess with an inner cap (same idea as the
# battery cavity's own floor) keeps it watertight. A placeholder depth,
# not a real wall thickness - refine once that's settled.
MP_B_5C_USB_DEPTH = 3


def build_mp_b_5c():
    mesh = Mesh()
    outer = rounded_rect_profile(WIDTH, DEPTH, CORNER_RADIUS)
    cavity = [
        (-MP_B_5C_CAVITY_X / 2, -MP_B_5C_CAVITY_Z / 2),
        (MP_B_5C_CAVITY_X / 2, -MP_B_5C_CAVITY_Z / 2),
        (MP_B_5C_CAVITY_X / 2, MP_B_5C_CAVITY_Z / 2),
        (-MP_B_5C_CAVITY_X / 2, MP_B_5C_CAVITY_Z / 2),
    ]
    floor_z = PB_HEIGHT - MP_B_5C_CAVITY_Y

    # The USB-C slot needs its left/right edges (hole_lo/hole_hi) in the
    # outer boundary itself, not just in the wall - inserted right where
    # they fall on the flat back edge (rounded_rect_profile's own point
    # order puts that edge between corner 2, the back-left corner's arc,
    # and corner 3, the back-right corner's - indices 3*per_corner-1 and
    # 3*per_corner), so the top/bottom caps and every height band of the
    # wall all share the exact same vertices there - the only way this
    # stays watertight, since any independently-built edge (even one
    # describing the same physical line) fails check_mesh's matching.
    per_corner = len(outer) // 4
    split = 3 * per_corner
    p0, p1 = outer[split - 1], outer[split]  # the two actual profile points bounding that edge

    # p0 isn't exactly on the flat back edge (rounded_rect_profile's own
    # per-corner point count always falls one step short of the true
    # tangent - an existing approximation, not something introduced
    # here) - hole_lo/hole_hi are interpolated along the real p0->p1
    # segment instead of assuming a clean flat rectangle, so they land
    # exactly on the boundary rather than slightly off it.
    def point_at_x(x):
        t = (x - p0[0]) / (p1[0] - p0[0])
        return (x, p0[1] + t * (p1[1] - p0[1]))

    # Centered between the board's own left edge and the cavity's left
    # edge - not the flat wall's own (narrower) extent, which only
    # bounds how far the frame strips can reach, not where the slot sits.
    usb_center_x = (-WIDTH / 2 + -MP_B_5C_CAVITY_X / 2) / 2
    usb_x_lo = usb_center_x - MP_B_5C_USB_WIDTH / 2
    usb_x_hi = usb_center_x + MP_B_5C_USB_WIDTH / 2
    usb_z_lo = (PB_HEIGHT - MP_B_5C_USB_HEIGHT) / 2
    usb_z_hi = usb_z_lo + MP_B_5C_USB_HEIGHT
    hole_lo, hole_hi = point_at_x(usb_x_lo), point_at_x(usb_x_hi)

    outer_with_slot = outer[:split] + [hole_lo, hole_hi] + outer[split:]
    # hole_lo/hole_hi's own indices shift by the insertion above.
    slot_lo_idx, slot_hi_idx = split, split + 1

    punctured_polygon(mesh, outer_with_slot, z=PB_HEIGHT, holes=[cavity])  # top, cavity cut out
    punctured_polygon(mesh, outer_with_slot, z=0, flip=True)  # bottom

    # Below and above the slot's own height range, the wall is solid
    # all the way around (hole_lo/hole_hi are just extra points on an
    # otherwise plain edge there) - one ordinary closed sweep each.
    for za, zb in [(0, usb_z_lo), (usb_z_hi, PB_HEIGHT)]:
        cylinder_wall_xy(mesh, outer_with_slot, za, outer_with_slot, zb)

    # At the slot's own height, the wall is open between hole_lo and
    # hole_hi - sweep everything else, reordered so that gap falls on
    # the open strip's own (skipped) wrap-around edge.
    reordered = outer_with_slot[slot_hi_idx:] + outer_with_slot[:slot_lo_idx + 1]
    cylinder_wall_xy(mesh, reordered, usb_z_lo, reordered, usb_z_hi, closed=False)

    # The slot's own short recess: a tiny tunnel from the outer rim
    # (hole_lo/hole_hi, at the real wall's position) in to an inner rim
    # offset by MP_B_5C_USB_DEPTH, capped there - same reasoning as the
    # battery cavity's own inner walls/floor.
    hole_lo_in = (hole_lo[0], hole_lo[1] + MP_B_5C_USB_DEPTH)
    hole_hi_in = (hole_hi[0], hole_hi[1] + MP_B_5C_USB_DEPTH)
    quad(mesh, (*hole_lo, usb_z_lo), (*hole_hi, usb_z_lo), (*hole_hi_in, usb_z_lo), (*hole_lo_in, usb_z_lo))
    quad(mesh, (*hole_lo_in, usb_z_hi), (*hole_hi_in, usb_z_hi), (*hole_hi, usb_z_hi), (*hole_lo, usb_z_hi))
    quad(mesh, (*hole_lo_in, usb_z_lo), (*hole_lo, usb_z_lo), (*hole_lo, usb_z_hi), (*hole_lo_in, usb_z_hi))
    quad(mesh, (*hole_hi, usb_z_lo), (*hole_hi_in, usb_z_lo), (*hole_hi_in, usb_z_hi), (*hole_hi, usb_z_hi))
    quad(mesh, (*hole_lo_in, usb_z_lo), (*hole_hi_in, usb_z_lo), (*hole_hi_in, usb_z_hi), (*hole_lo_in, usb_z_hi))

    # Cavity walls/floor: z_lo/z_hi swapped from the outer walls' own
    # convention, which reverses cylinder_wall_xy's winding so these
    # faces point inward (into the cavity) instead of outward like a
    # normal exterior wall; the floor stays unflipped (same as any
    # ordinary top cap) since it's seen from above, looking down in.
    cylinder_wall_xy(mesh, cavity, PB_HEIGHT, cavity, floor_z)
    punctured_polygon(mesh, cavity, z=floor_z)
    box_face_count = len(mesh.faces)

    add_system_buttons(mesh)
    finalize_y_up(mesh)
    return mesh, box_face_count


mp_b_5c_mesh, mp_b_5c_box_face_count = build_mp_b_5c()
validate_and_write("mp-b-5c", mp_b_5c_mesh,
                    f"{WIDTH} x {DEPTH} x {PB_HEIGHT}mm, corner radius {CORNER_RADIUS}mm, "
                    f"6x system button {MP_B_BUTTON_WIDTH}x{MP_B_BUTTON_HEIGHT}mm on the long wall, "
                    f"open BL-5C cavity {MP_B_5C_CAVITY_X}x{MP_B_5C_CAVITY_Z}x{MP_B_5C_CAVITY_Y}mm centered on top",
                    header_extra=["mtllib mp-b-5c.mtl", "usemtl body"])

pn_mesh, pn_box_face_count, pn_groups = build_pn()
write_pn("mpp-x", pn_mesh, pn_box_face_count, pn_groups,
         f"{WIDTH} x {DEPTH} x {PN_HEIGHT}mm, corner radius {CORNER_RADIUS}mm, "
         f"D-pad + 2 fire + ABCD buttons h={PN_BUTTON_HEIGHT}mm")

validate_and_write("mpp-ee", build_pd(),
                    f"{WIDTH} x {DEPTH} x {PD_HEIGHT}mm body, corner radius {CORNER_RADIUS}mm, "
                    f"2x knob r={KNOB_RADIUS} h={KNOB_HEIGHT}mm")

# c1/c2: the two assembled combos (MP-B+MPP-EE, MP-B+MPP-X) - not real,
# standalone SKUs of their own, so they get plain lowercase codes rather
# than a name built from parts that no longer even share MP-B's own
# naming scheme.
pbpd_mesh, pbpd_body_face_count = build_pbpd()
write_pbpd("c1", pbpd_mesh, pbpd_body_face_count,
           f"MP-B ({PB_HEIGHT}mm) + MPP-EE ({PD_HEIGHT}mm body + {KNOB_HEIGHT}mm knobs) stacked, "
           f"total height {PB_HEIGHT + PD_HEIGHT + KNOB_HEIGHT}mm")

pbpn_mesh, pbpn_body_face_count, pbpn_box_face_count, pbpn_groups = build_pbpn()
write_pbpn("c2", pbpn_mesh, pbpn_body_face_count, pbpn_box_face_count, pbpn_groups,
           f"MP-B ({PB_HEIGHT}mm) + MPP-X ({PN_HEIGHT}mm body + {PN_BUTTON_HEIGHT}mm buttons) stacked, "
           f"total height {PB_HEIGHT + PN_HEIGHT + PN_BUTTON_HEIGHT}mm")


# Plain retail packaging boxes, one per standalone part - sharp corners
# (no rounded_rect_profile), matching this kit's existing S-series
# packaging style rather than the rounded enclosure style the parts
# themselves use. A simple uniform clearance around each part: 5mm on
# every side in width/depth, 5mm above its tallest feature.
PACKAGE_CLEARANCE = 5


def build_package(part_width, part_depth, part_height):
    """Returns (mesh, width, depth, height, top_face_count): like
    add_extrusion's result, except the top cap is built as its own call
    (not through add_extrusion) so its face count can be captured before
    the bottom cap/walls are added - write_package needs that range on
    its own, to give the top face a textured `top` material (the logo)
    while the rest keeps the flat `black` material every package already
    had."""
    width = part_width + 2 * PACKAGE_CLEARANCE
    depth = part_depth + 2 * PACKAGE_CLEARANCE
    height = part_height + PACKAGE_CLEARANCE
    rect = [(-width / 2, -depth / 2), (width / 2, -depth / 2), (width / 2, depth / 2), (-width / 2, depth / 2)]
    mesh = Mesh()
    punctured_polygon(mesh, rect, z=height)
    top_face_count = len(mesh.faces)
    punctured_polygon(mesh, rect, z=0, flip=True)
    cylinder_wall_xy(mesh, rect, 0, rect, height)
    finalize_y_up(mesh)
    return mesh, width, depth, height, top_face_count


def write_package(name, mesh, width, depth, top_face_count, comment):
    """Like validate_and_write, but the top `top_face_count` faces get
    their own `top` material (the dynamically-served logo texture, see
    products/s.py's LogoBox) with UV coords computed directly from each
    vertex's own (x, z) position - rather than a hand-placed quad like
    S1/S2/S4's - since punctured_polygon triangulates even a plain
    rectangle into 2 triangles, not 1 quad face. V is inverted
    (1 - z/depth) to match the showroom's default camera angle - the
    same fix applied to S1/S2/S4's own UVs. Everything else (sides,
    bottom) stays untextured `black`, exactly as before."""
    bad_edges, dup_verts, degenerate = check_mesh(mesh)
    assert not bad_edges, f"{name}: not watertight: {bad_edges}"
    assert not dup_verts, f"{name}: duplicate vertex ids"
    assert not degenerate, f"{name}: {degenerate} degenerate triangle(s)"

    top_vert_ids = sorted({vid for face in mesh.faces[:top_face_count] for vid in face})
    vt_index = {}
    vt_lines = []
    for vid in top_vert_ids:
        x, _y, z = mesh.verts[vid - 1]
        u = (x + width / 2) / width
        v = (depth / 2 - z) / depth
        vt_index[vid] = len(vt_lines) + 1
        vt_lines.append(f"vt {u:g} {v:g}")

    with open(PACKAGES_DIR / f"{name}.obj", "w") as fh:
        fh.write(f"o {name.upper()}\n")
        fh.write(f"mtllib {name}.mtl\n")
        fh.write(f"# {comment}\n")
        for x, y, z in mesh.verts:
            fh.write(f"v {x:g} {y:g} {z:g}\n")
        fh.write("\n")
        for line in vt_lines:
            fh.write(line + "\n")
        fh.write("\n")
        fh.write("usemtl top\n")
        for face in mesh.faces[:top_face_count]:
            fh.write("f " + " ".join(f"{i}/{vt_index[i]}" for i in face) + "\n")
        fh.write("usemtl black\n")
        for face in mesh.faces[top_face_count:]:
            fh.write("f " + " ".join(str(i) for i in face) + "\n")
    print(f"{name}.obj: {len(mesh.verts)} verts, {len(mesh.faces)} faces")


PA_HEIGHT = PA_F_HEIGHT + PA_F_BUTTON_HEIGHT  # box + dome rise, same for PA-F/ABC/ABCD

PACKAGES = {
    "mp-b": (WIDTH, DEPTH, PB_HEIGHT),
    "mpp-x": (WIDTH, DEPTH, PN_HEIGHT + PN_BUTTON_HEIGHT),
    "mpp-ee": (WIDTH, DEPTH, PD_HEIGHT + KNOB_HEIGHT),
    "ap-f": (PA_F_WIDTH, PA_F_DEPTH, PA_HEIGHT),
    "ap-abc": (PA_F_WIDTH * len(PA_ABC_COLORS), PA_F_DEPTH, PA_HEIGHT),
    "ap-abcd": (PA_F_WIDTH * len(PA_ABCD_COLORS), PA_F_DEPTH, PA_HEIGHT),
}

for name, (part_width, part_depth, part_height) in PACKAGES.items():
    mesh, box_width, box_depth, box_height, top_face_count = build_package(part_width, part_depth, part_height)
    write_package(name, mesh, box_width, box_depth, top_face_count,
                  f"{box_width} x {box_depth} x {box_height}mm, {PACKAGE_CLEARANCE}mm clearance "
                  f"around a {part_width} x {part_depth} x {part_height}mm part")
    generate_plain_top(name, name.upper(), box_width, box_depth)


# The S-series retail boxes (S1/S2/S4): geometry predates this script (a
# hand-authored .obj/.mtl, not built here) - only their own top-face art
# (photo + logo + SKU code + LED side ring) is generated, from each
# box's own real footprint/height.
RETAIL_PACKAGES = {
    "s1": (220, 220, 60),
    "s2": (300, 300, 60),
    "s4": (400, 400, 60),
}

for name, (box_width, box_depth, box_height) in RETAIL_PACKAGES.items():
    generate_retail_top(name, name.upper(), box_width, box_depth, box_height)

validate_and_write("ap-f", build_pa_f(),
                    f"{PA_F_WIDTH} x {PA_F_DEPTH} x {PA_F_HEIGHT}mm base, corner radius {CORNER_RADIUS}mm, "
                    f"dome button r={PA_F_BUTTON_RADIUS} h={PA_F_BUTTON_HEIGHT}mm")

for pa_name, pa_colors in [("ap-abc", PA_ABC_COLORS), ("ap-abcd", PA_ABCD_COLORS)]:
    pa_mesh, pa_width, pa_box_face_count, pa_groups = build_pa_multi(pa_colors)
    write_pn(pa_name, pa_mesh, pa_box_face_count, pa_groups,
             f"{pa_width} x {PA_F_DEPTH} x {PA_F_HEIGHT}mm base, corner radius {CORNER_RADIUS}mm, "
             f"{len(pa_colors)}x dome button r={PA_F_BUTTON_RADIUS} h={PA_F_BUTTON_HEIGHT}mm, "
             f"colors={'/'.join(pa_colors)}")


# Parts: MP-B's own shared bottom shell plus its two interchangeable
# tops (p-MP-B-top for MP-B/MP-B-LI, p-MP-B-5C-top for MP-B-5C's own
# battery-cavity cutout) - built with rectangle_face/rectangle_wall
# instead of one solid block each, so the bottom tooling stays identical
# across all three variants. Only p-MP-B-top exists so far (rectangle_face,
# t=MP_B_TOP_THICKNESS) - p-mp-b-bottom and p-mp-b-5c-top aren't built yet,
# next steps. position.z is PB_HEIGHT - MP_B_TOP_THICKNESS, not PB_HEIGHT
# itself, since rectangle_face's `position` is the slab's own bottom face -
# offsetting by its thickness keeps the slab's TOP surface (position.z + t)
# flush with the base shell's real height, instead of poking up past it.
validate_and_write("p-mp-b-top",
                    rectangle_face(WIDTH, DEPTH, CORNER_RADIUS, MP_B_TOP_THICKNESS,
                                    position=(-WIDTH / 2, DEPTH / 2, PB_HEIGHT - MP_B_TOP_THICKNESS)),
                    f"{WIDTH} x {DEPTH}mm, corner radius {CORNER_RADIUS}mm, {MP_B_TOP_THICKNESS}mm slab, "
                    f"top surface flush with base height {PB_HEIGHT}mm")

# p-mp-b-bottom, so far 2 of its own wall's 4 corners (wall_corner - the
# other 2 corners and the 4 straight sides join them next) - same
# WIDTH/DEPTH/CORNER_RADIUS corners p-mp-b-top itself sits on, reusing
# MP_B_TOP_THICKNESS as the wall's own thickness too. height spans only
# between the bottom floor and the top cap, not the full PB_HEIGHT - the
# floor's own MP_B_TOP_THICKNESS at the bottom and p-mp-b-top's
# MP_B_TOP_THICKNESS at the top each eat into it from their own side. The
# second corner is the first one's diagonal opposite (WIDTH/DEPTH negated),
# rotation=180 about the same vertical axis.
MP_B_BOTTOM_CORNER_ARGS = (CORNER_RADIUS, MP_B_TOP_THICKNESS, PB_HEIGHT - 2 * MP_B_TOP_THICKNESS)
mp_b_bottom = wall_corner(*MP_B_BOTTOM_CORNER_ARGS, position=(-WIDTH / 2, DEPTH / 2, MP_B_TOP_THICKNESS))
corner2 = wall_corner(*MP_B_BOTTOM_CORNER_ARGS, position=(WIDTH / 2, -DEPTH / 2, MP_B_TOP_THICKNESS), rotation=180)
corner2_offset = len(mp_b_bottom.verts)
mp_b_bottom.verts += corner2.verts
mp_b_bottom.faces += [tuple(i + corner2_offset for i in f) for f in corner2.faces]
validate_and_write("p-mp-b-bottom", mp_b_bottom,
                    f"corner radius {CORNER_RADIUS}mm, wall thickness {MP_B_TOP_THICKNESS}mm, "
                    f"height {PB_HEIGHT - 2 * MP_B_TOP_THICKNESS}mm between floor and top cap, 2 of 4 corners")
