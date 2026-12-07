// common.scad - shared modules, included (not run standalone) by every
// other file in this directory. Values are copied here, not imported from
// generate.py - this is the OpenSCAD-side source of truth now, same
// numbers, kept in sync by hand.

WIDTH = 150;
DEPTH = 50;
CORNER_RADIUS = 8;

module rounded_box(w, d, h, r, fn=32) {
    hull() {
        translate([r, r, 0]) cylinder(r=r, h=h, $fn=fn);
        translate([w - r, r, 0]) cylinder(r=r, h=h, $fn=fn);
        translate([r, d - r, 0]) cylinder(r=r, h=h, $fn=fn);
        translate([w - r, d - r, 0]) cylinder(r=r, h=h, $fn=fn);
    }
}

// rounded_box, but the corners cut off entirely below z0 so it can be used
// as a cutter spanning past both faces of whatever it's subtracted from.
module rounded_box_cutter(w, d, h, r, z0, fn=32) {
    translate([0, 0, z0]) rounded_box(w, d, h, r, fn);
}

// A spherical cap: base_r at the base (z0), rising cap_h straight up -
// the real geometry of a dome button, not an approximated squashed sphere.
module dome(cx, cy, base_r, cap_h, z0, fn=64) {
    R = (base_r * base_r + cap_h * cap_h) / (2 * cap_h);
    intersection() {
        translate([cx, cy, z0 + cap_h - R]) sphere(r=R, $fn=fn);
        translate([cx - base_r - 1, cy - base_r - 1, z0])
            cube([2 * (base_r + 1), 2 * (base_r + 1), cap_h + 1]);
    }
}
