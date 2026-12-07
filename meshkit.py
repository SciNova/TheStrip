"""
meshkit.py -- reusable helpers for hand-building watertight OBJ meshes
(quads/triangles, vertex dedup, holes, validation) in Python.

Grew out of building the ProductStudio clock enclosures: adding a
rectangular USB-C cutout, screw-boss counterbores, and self-tapping
corner blocks all needed the same handful of primitives, and getting the
"flat face with a hole in it" case right (concave boundaries in
particular) took real trial and error. This module keeps the parts that
worked so future OBJ-editing tasks don't start from a blank script.

Typical usage:

    from meshkit import Mesh, quad, circle_pts, cylinder_wall_xy, punctured_polygon, write_obj, check_mesh

    m = Mesh()
    quad(m, (0,0,0), (10,0,0), (10,10,0), (0,10,0))
    ring = circle_pts(5, 5, 2, n=16)
    punctured_polygon(m, [(0,0),(10,0),(10,10),(0,10)], z=0, holes=[ring])
    bad_edges, dup_verts, degenerate = check_mesh(m)
    assert not bad_edges and not dup_verts and not degenerate
    write_obj("out.obj", ["# my part"], m)
"""

import math
from collections import Counter

import numpy as np
import shapely.geometry as sg
from shapely import constrained_delaunay_triangles


class Mesh:
    """Vertex-deduplicating mesh builder. Every call to .v(x, y, z) with
    coordinates that round to the same value (4 decimals) returns the same
    1-indexed vertex id -- this is what lets independently-built pieces
    (a wall, a shelf cap, a hole tunnel) share edges automatically instead
    of creating coincident-but-distinct vertices that silently break
    watertightness."""

    def __init__(self):
        self.verts = []
        self.faces = []
        self.cache = {}

    def v(self, x, y, z):
        key = (round(x, 4), round(y, 4), round(z, 4))
        idx = self.cache.get(key)
        if idx is None:
            idx = len(self.verts) + 1
            self.cache[key] = idx
            self.verts.append(key)
        return idx

    def f(self, *ids):
        self.faces.append(tuple(ids))


def quad(mesh, p1, p2, p3, p4):
    """Add a quad face from four (x, y, z) points, in winding order."""
    mesh.f(mesh.v(*p1), mesh.v(*p2), mesh.v(*p3), mesh.v(*p4))


def circle_pts(cx, cy, r, n):
    """n points evenly spaced around a circle in the XY plane, starting at
    angle 0 (+X direction), going counterclockwise. Returns raw (x, y)
    tuples -- caller adds the Z when turning them into mesh vertices."""
    return [(cx + r * math.cos(2 * math.pi * k / n), cy + r * math.sin(2 * math.pi * k / n)) for k in range(n)]


def cylinder_wall_xy(mesh, ring_lo_xy, z_lo, ring_hi_xy, z_hi, closed=True):
    """Side wall connecting two matching-length point rings living at two
    different Z heights (a tube/cylinder wall), or the same Z with two
    different radii (a flat annulus -- pass z_lo == z_hi). Set closed=False
    for an open strip (e.g. a boundary segment that shouldn't wrap back to
    its own start, because its two end-edges are already accounted for by
    adjacent, flush-fused geometry)."""
    n = len(ring_lo_xy)
    steps = n if closed else n - 1
    for i in range(steps):
        j = (i + 1) % n
        a = mesh.v(ring_lo_xy[i][0], ring_lo_xy[i][1], z_lo)
        b = mesh.v(ring_lo_xy[j][0], ring_lo_xy[j][1], z_lo)
        c = mesh.v(ring_hi_xy[j][0], ring_hi_xy[j][1], z_hi)
        d = mesh.v(ring_hi_xy[i][0], ring_hi_xy[i][1], z_hi)
        mesh.f(a, b, c, d)


def signed_area2(poly_xy):
    """Twice the signed area of a 2D polygon (positive = CCW)."""
    s = 0.0
    n = len(poly_xy)
    for i in range(n):
        x1, y1 = poly_xy[i]
        x2, y2 = poly_xy[(i + 1) % n]
        s += x1 * y2 - x2 * y1
    return s


def punctured_polygon(mesh, boundary_xy, z, holes=(), flip=False):
    """Triangulate a flat polygon (boundary_xy, a simple loop of (x, y) --
    convex OR concave) at height z, with zero or more polygon holes cut
    out of it (each hole is itself a simple loop of (x, y), e.g. from
    circle_pts). Uses shapely's constrained Delaunay triangulation, which
    -- unlike plain scipy.spatial.Delaunay -- respects the polygon's own
    edges and every hole boundary exactly. Plain Delaunay only works by
    luck when the boundary is convex and the holes sit clear of it and of
    each other; it silently mis-triangulates (missing/duplicated faces)
    around concave vertices or holes close to an edge or to each other,
    which is exactly what broke the first two attempts at this. Set
    flip=True to reverse the winding of the emitted faces."""
    poly = sg.Polygon(list(boundary_xy), holes=[list(h) for h in holes])
    tris = constrained_delaunay_triangles(poly)
    for tri in tris.geoms:
        coords = list(tri.exterior.coords)[:-1]
        ids = [mesh.v(p[0], p[1], z) for p in coords]
        area2 = (coords[1][0] - coords[0][0]) * (coords[2][1] - coords[0][1]) - \
                (coords[2][0] - coords[0][0]) * (coords[1][1] - coords[0][1])
        if area2 < 0:
            ids = [ids[0], ids[2], ids[1]]
        if flip:
            ids = [ids[0], ids[2], ids[1]]
        mesh.f(*ids)


def rounded_rect_profile(width, depth, radius, n=32):
    """Boundary points (CCW, as seen from +Z) of a `width` x `depth`
    rectangle centered on the origin, with all four corners filleted to
    `radius`. Built by slicing a single `circle_pts` call into four
    quarter-arcs and re-centering each on its own corner, rather than
    deriving the per-corner trig by hand. `n` is the full circle's point
    count and must be divisible by 4."""
    assert n % 4 == 0, "n must be divisible by 4 (one quarter-arc per corner)"
    per_corner = n // 4
    hw, hd = width / 2 - radius, depth / 2 - radius
    centers = [(hw, hd), (-hw, hd), (-hw, -hd), (hw, -hd)]
    arc = circle_pts(0, 0, radius, n)
    profile = []
    for i, (cx, cy) in enumerate(centers):
        for x, y in arc[i * per_corner:(i + 1) * per_corner]:
            profile.append((cx + x, cy + y))
    return profile


def rounded_box(width, depth, height, radius, n=32):
    """A solid `width` x `depth` x `height` box, centered on the origin in
    X/depth with its base at height 0, corners filleted to `radius` -
    the vertical, Y-up equivalent of `rounded_rect_profile`.

    Built entirely from `punctured_polygon` (top/bottom caps) and
    `cylinder_wall_xy` (the side wall) - the same two primitives the
    clock enclosures use for flat capped shapes - rather than placing
    vertices by hand. Those two functions work in their own natural
    (x, y, z-up) convention, with the cap boundary living in the local
    XY plane; since every other SKU in this kit is Y-up (OBJ's vertical
    axis), the result is built in that local convention first and then
    remapped by swapping Y and Z on every vertex. A straight swap of two
    axes mirrors the mesh (it flips handedness), so every face's winding
    is reversed right afterward to undo that and leave the normals
    pointing outward again."""
    mesh = Mesh()
    add_extrusion(mesh, rounded_rect_profile(width, depth, radius, n), 0, height)
    finalize_y_up(mesh)
    return mesh


def rectangle_face(x_size, y_size, r=0, t=0, n=32, position=(0, 0, 0), orientation=(0, 0, 1)):
    """A `x_size` x `y_size` rectangle, square-cornered by default or
    filleted to `r` - a flat single-sided panel (t=0, e.g. a lid) or a
    solid slab of thickness `t` (t>0, the same shape `rounded_box`
    builds, just under a plainer name for this kit's own basic
    shapes). The building block meant to cover every lid/base/panel
    footprint in this kit; pair with `rectangle_wall` to build a
    hollow shell instead of a solid block, and with a hole-cutting
    helper (TODO) for a cutout in either.

    `position` is where the face's own corner lands - the corner at
    the start of both the `x_size` and `y_size` run (local x=0, y=0,
    z=0 before placement), not the shape's center. `orientation` is
    the unit normal `t` extrudes along: this kit's own convention
    treats `z` as the vertical axis (a product's real height, lying
    flat), so the default `(0, 0, 1)` is an ordinary flat lid, while
    e.g. `(1, 0, 0)` or `(0, 1, 0)` turn the exact same shape into a
    vertical wall panel instead - `x_size`/`y_size` always run along
    whichever two axes are perpendicular to `orientation`, built from
    a reference vector and two cross products rather than a fixed
    per-axis table, so any unit vector works, not just the three this
    kit actually uses.

    r=0 skips rounded_rect_profile's own fillet math (which, at radius
    0, would still visit the corner 8 times over via a collapsed,
    zero-radius arc - harmless in principle but a wasteful, degenerate
    way to describe a plain corner) for an actual 4-point rectangle."""
    profile = rounded_rect_profile(x_size, y_size, r, n) if r > 0 else [
        (-x_size / 2, -y_size / 2), (x_size / 2, -y_size / 2),
        (x_size / 2, y_size / 2), (-x_size / 2, y_size / 2)
    ]
    mesh = Mesh()
    if t <= 0:
        punctured_polygon(mesh, profile, z=0)
    else:
        add_extrusion(mesh, profile, 0, t)

    # `right`/`down` span the face's own plane, built from `orientation`
    # (the plane's normal) via a reference vector and two cross
    # products - the only way to pick *some* basis perpendicular to an
    # arbitrary normal, rather than a fixed table for 3 axes. `right`
    # is always perpendicular to `normal` by construction, so
    # `down x normal` reduces to `-right` - making this basis always a
    # reflection (det -1), exactly like the Y/Z swap `finalize_y_up`
    # performs right after. Each stage reverses winding to undo its
    # own flip (same reasoning as that function's own docstring), so
    # the two compose back into a proper rotation.
    normal = np.array(orientation, dtype=float)
    normal /= np.linalg.norm(normal)
    reference = np.array([1.0, 0, 0]) if abs(normal[1]) > 0.9 else np.array([0, 1.0, 0])
    right = np.cross(reference, normal)
    right /= np.linalg.norm(right)
    down = np.cross(right, normal)
    origin = np.array(position, dtype=float)
    mesh.verts = [
        tuple(round(c, 4) for c in origin + (x + x_size / 2) * right + (y_size / 2 - y) * down + z * normal)
        for (x, y, z) in mesh.verts
    ]
    mesh.faces = [tuple(reversed(face)) for face in mesh.faces]

    finalize_y_up(mesh)
    return mesh


def rectangle_wall(w, h, r=0, t=0, height=0, n=32):
    """The vertical-wall counterpart to `rectangle_face`, sharing its
    `w`/`h`/`r` footprint exactly (same fillet fallback for r=0) so the
    two pair up into a hollow shell. Where `rectangle_face`'s own `t`
    is a thickness in Z (flat face vs. solid slab), here it's a
    thickness in the footprint plane (open single-surface wall vs. a
    closed hollow one), with `height` taking over as the new vertical
    extent.

    t=0 is a single open surface swept straight up from the footprint
    to `height` - no top/bottom caps, the wall's equivalent of
    `rectangle_face`'s bare t=0 face, meant to mate with caps supplied
    elsewhere rather than stand alone as a solid.

    t>0 is a real hollow tube, closed and watertight on its own: an
    inner profile offset inward by `t` (radius shrunk to `r - t`,
    clamped at 0 the same way `rectangle_face`'s own r=0 case is), an
    outer wall and an inner wall, and a flat annulus cap at each end
    tying the two together. The inner wall reuses the swapped
    z_lo/z_hi trick already used for MP-B-5C's battery cavity
    (`build_mp_b_5c`) to flip `cylinder_wall_xy`'s winding so it faces
    into the cavity instead of outward like the outer wall."""
    outer = rounded_rect_profile(w, h, r, n) if r > 0 else [
        (-w / 2, -h / 2), (w / 2, -h / 2), (w / 2, h / 2), (-w / 2, h / 2)
    ]
    mesh = Mesh()
    if t <= 0:
        cylinder_wall_xy(mesh, outer, 0, outer, height)
    else:
        iw, ih, ir = w - 2 * t, h - 2 * t, max(r - t, 0)
        inner = rounded_rect_profile(iw, ih, ir, n) if ir > 0 else [
            (-iw / 2, -ih / 2), (iw / 2, -ih / 2), (iw / 2, ih / 2), (-iw / 2, ih / 2)
        ]
        cylinder_wall_xy(mesh, outer, 0, outer, height)
        cylinder_wall_xy(mesh, inner, height, inner, 0)
        punctured_polygon(mesh, outer, z=height, holes=[inner])
        punctured_polygon(mesh, outer, z=0, holes=[inner], flip=True)
    finalize_y_up(mesh)
    return mesh


def wall_corner(radius, thickness, height, position=(0, 0, 0), orientation=(0, 0, 1), rotation=0, n=32):
    """One quarter-circle wall corner - the rounded counterpart to a
    straight wall segment built from `rectangle_face`, placed the same
    way: `position` is the sharp, un-rounded corner itself (where two
    straight segments would meet without the fillet, sitting just
    outside the rounded material), and `orientation`/`n` carry the
    same meaning they do there (the vertical axis, and points per full
    circle). `radius`/`thickness`/`height` match `rectangle_wall`'s own
    fillet radius, wall thickness, and vertical extent. `rotation` is a
    further clockwise turn about `orientation`, in degrees - 0 (the
    default) is the one corner already confirmed correct; a
    rectangle's other 3 corners each need their own `rotation`, not a
    different `radius`/`thickness`.

    The material is the ring between an outer arc (radius `radius`)
    and an inner arc (radius `radius - thickness`, clamped to 0, same
    rule as the straight wall), both centered at the same point -
    `(radius, radius)` in the face's own local right/down plane, the
    only point equidistant (by `radius`) from both straight edges
    leading away from `position` - swept 90 degrees and extruded from
    0 to `height`: a standalone, closed solid, same as a straight
    segment is.

    n/4 points per arc (plus the shared endpoint, so n/4+1 - a
    standalone wedge needs both of its own ends explicit, unlike one
    corner of `rounded_rect_profile`'s continuous loop, which borrows
    its neighbors' endpoints instead)."""
    assert n % 4 == 0, "n must be divisible by 4 (one quarter-arc)"
    per_corner = n // 4
    inner_radius = max(radius - thickness, 0)

    def arc(r):
        return [
            (radius + r * math.cos(math.pi * (1 + 0.5 * i / per_corner)),
             radius + r * math.sin(math.pi * (1 + 0.5 * i / per_corner)))
            for i in range(per_corner + 1)
        ]

    outer = arc(radius)
    inner = arc(inner_radius) if inner_radius > 0 else [(radius, radius)]
    profile = outer + list(reversed(inner))

    mesh = Mesh()
    add_extrusion(mesh, profile, 0, height)

    # Same placement as `rectangle_face`: `right`/`down` span the local
    # plane (built from `orientation` via a reference vector and two
    # cross products), and every local point here is already a
    # non-negative distance from `position` along those two axes, so
    # no re-centering is needed before applying them.
    normal = np.array(orientation, dtype=float)
    normal /= np.linalg.norm(normal)
    reference = np.array([1.0, 0, 0]) if abs(normal[1]) > 0.9 else np.array([0, 1.0, 0])
    right = np.cross(reference, normal)
    right /= np.linalg.norm(right)
    down = np.cross(right, normal)
    right, down = -down, right  # rotate 90 degrees clockwise about `normal`

    # `rotation`: a further clockwise turn about `normal`, in degrees -
    # 0 (the default) leaves the line above as the only rotation applied.
    a = math.radians(rotation)
    cos_a, sin_a = math.cos(a), math.sin(a)
    right, down = right * cos_a + down * sin_a, -right * sin_a + down * cos_a

    origin = np.array(position, dtype=float)
    mesh.verts = [
        tuple(round(c, 4) for c in origin + x * right + y * down + z * normal)
        for (x, y, z) in mesh.verts
    ]
    mesh.faces = [tuple(reversed(face)) for face in mesh.faces]

    finalize_y_up(mesh)
    return mesh


def add_extrusion(mesh, profile_xy, z_lo, z_hi):
    """Appends one closed, watertight extruded solid into `mesh`, from a
    flat `profile_xy` boundary (convex or concave; no holes) spanning
    `z_lo` to `z_hi` - the two-cap-plus-wall half of what `rounded_box`
    does, factored out so several solids (e.g. a box plus cylindrical
    knobs sitting on top of it) can share one combined mesh. Leaves the
    result in the same native (x, y, z-up) convention `punctured_polygon`
    / `cylinder_wall_xy` use; call `finalize_y_up` once, after every
    solid sharing the mesh has been added, to get a proper Y-up .obj."""
    punctured_polygon(mesh, profile_xy, z=z_hi)
    punctured_polygon(mesh, profile_xy, z=z_lo, flip=True)
    cylinder_wall_xy(mesh, profile_xy, z_lo, profile_xy, z_hi)


def add_dome(mesh, cx, cz, base_radius, height, y_base, n_rings=8, n_around=32):
    """Appends a watertight spherical-cap dome into `mesh`, in the same
    native (x, y, z-up) convention `add_extrusion` uses - a closed,
    independent solid in its own right (base cap included, same as
    PD's encoder knobs), meant to sit on top of an existing flat face
    (e.g. an arcade button's box) without sharing any boundary with it
    - its circular base doesn't line up with whatever shape it's
    resting on, so (unlike PB/PD's own flush wall-splitting trick) it
    needs its own closing cap rather than leaving that edge open.

    A real dome, not a cone: `base_radius` and `height` only fix two
    points of some sphere's cross-section, so the sphere's own radius
    is solved for (R = (base_radius^2 + height^2) / (2*height)) and
    every intermediate ring's radius is read off that same sphere, not
    linearly interpolated - that curvature is what makes it read as a
    pushbutton dome instead of a pointed cone.

    The final ring-to-apex band can't use `cylinder_wall_xy` like every
    other band does (that needs two same-length rings; the apex is one
    point) - built as an explicit triangle fan instead of collapsing a
    quad's two apex corners onto each other, which would pass through
    `cylinder_wall_xy` fine structurally but leave a real zero-area
    triangle behind once OBJLoader/any viewer splits that quad in half,
    exactly what `check_mesh`'s degenerate-triangle check exists to catch."""
    sphere_r = (base_radius ** 2 + height ** 2) / (2 * height)
    y_center = height - sphere_r
    rings = []
    for i in range(n_rings + 1):
        y = height * i / n_rings
        r = math.sqrt(max(sphere_r ** 2 - (y - y_center) ** 2, 0.0))
        rings.append((y_base + y, r))

    punctured_polygon(mesh, circle_pts(cx, cz, base_radius, n_around), z=y_base, flip=True)

    for i in range(n_rings):
        y_lo, r_lo = rings[i]
        y_hi, r_hi = rings[i + 1]
        ring_lo = circle_pts(cx, cz, r_lo, n_around)
        if r_hi < 1e-9:
            apex = mesh.v(cx, cz, y_hi)
            n = len(ring_lo)
            for k in range(n):
                p1 = mesh.v(*ring_lo[k], y_lo)
                p2 = mesh.v(*ring_lo[(k + 1) % n], y_lo)
                mesh.f(p1, p2, apex)
        else:
            ring_hi = circle_pts(cx, cz, r_hi, n_around)
            cylinder_wall_xy(mesh, ring_lo, y_lo, ring_hi, y_hi)


def finalize_y_up(mesh):
    """Swaps every vertex's native Y/Z (so the extrusion axis becomes
    OBJ's Y-up height) and reverses every face's winding to undo the
    handedness flip that swap introduces (see `rounded_box`'s docstring
    for why). Call this exactly once, after all of a mesh's solids have
    been added via `add_extrusion`."""
    mesh.verts = [(x, z, y) for (x, y, z) in mesh.verts]
    mesh.faces = [tuple(reversed(face)) for face in mesh.faces]


def side_strip(mesh, side_a_pts, side_b_pts, z, flip=False):
    """Triangulate one local patch between two point lists on the same
    flat boundary/annulus (e.g. 4 points on a subdivided inner edge vs. 2
    points on a plain outer edge) using plain (unconstrained) Delaunay.
    Only safe for small, local, close-together point sets like this --
    unlike punctured_polygon, it has no hole/concavity handling; it exists
    because plain Delaunay reliably keeps the intended boundary edges when
    there are no far-away competing points to create a "shortcut", which
    was cheaper than constrained triangulation for these small strips."""
    pts = list(side_a_pts) + list(side_b_pts)
    arr = np.array(pts)
    from scipy.spatial import Delaunay
    tri = Delaunay(arr)
    for simplex in tri.simplices:
        p = arr[simplex]
        ids = [mesh.v(p[i][0], p[i][1], z) for i in range(3)]
        area2 = (p[1][0] - p[0][0]) * (p[2][1] - p[0][1]) - (p[2][0] - p[0][0]) * (p[1][1] - p[0][1])
        if area2 < 0:
            ids = [ids[0], ids[2], ids[1]]
        if flip:
            ids = [ids[0], ids[2], ids[1]]
        mesh.f(*ids)


def write_obj(path, header_lines, mesh):
    """Write a Mesh out as a plain-text Wavefront OBJ."""
    with open(path, "w") as fh:
        for line in header_lines:
            fh.write(line + "\n")
        for (x, y, z) in mesh.verts:
            fh.write(f"v {x:g} {y:g} {z:g}\n")
        fh.write("\n")
        for face in mesh.faces:
            fh.write("f " + " ".join(str(i) for i in face) + "\n")


def check_mesh(mesh):
    """Validate a Mesh before writing it out. Returns (bad_edges, dup,
    degenerate):
      - bad_edges: dict of {edge: count} for every edge NOT shared by
        exactly 2 faces -- a non-empty dict means the mesh isn't
        watertight (a real gap, or two independently-tessellated pieces
        meeting with mismatched subdivision -- a "T-junction").
      - dup: True if two distinct vertex ids ended up at the same
        rounded coordinate (should never happen if you only ever create
        vertices through Mesh.v()).
      - degenerate: count of zero-area triangles.
    Always run this before write_obj -- every bug caught while building
    the clock parts showed up here first."""
    edge_count = Counter()
    for face in mesh.faces:
        n = len(face)
        for i in range(n):
            a, b = face[i], face[(i + 1) % n]
            edge_count[frozenset((a, b))] += 1
    bad = {e: c for e, c in edge_count.items() if c != 2}
    dup = len(mesh.verts) != len(set(mesh.verts))
    degenerate = 0
    for face in mesh.faces:
        if len(face) == 3:
            p = [np.array(mesh.verts[i - 1]) for i in face]
            area = np.linalg.norm(np.cross(p[1] - p[0], p[2] - p[0])) / 2
            if area < 1e-6:
                degenerate += 1
    return bad, dup, degenerate
