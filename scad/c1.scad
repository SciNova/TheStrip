// c1.scad - MP-B + MPP-EE stacked (the assembled combo, not a standalone
// product of its own): one continuous box, mp-b's height then mpp-ee's,
// with mpp-ee's 2 knobs on top. No system buttons on this combo (the
// original build_pbpd doesn't add them either).
include <common.scad>

mp_b_height = 10;    // PB_HEIGHT
mpp_ee_height = 15;  // PD_HEIGHT
knob_radius = 20;
knob_height = 8;
knob_offset_x = 30;
total_height = mp_b_height + mpp_ee_height;

union() {
    rounded_box(WIDTH, DEPTH, total_height, CORNER_RADIUS);
    translate([WIDTH / 2 - knob_offset_x, DEPTH / 2, total_height])
        cylinder(r=knob_radius, h=knob_height, $fn=32);
    translate([WIDTH / 2 + knob_offset_x, DEPTH / 2, total_height])
        cylinder(r=knob_radius, h=knob_height, $fn=32);
}
