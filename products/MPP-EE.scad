// mpp-ee.scad - MPP-EE (PD): box + 2 rotary-encoder knobs on top.
include <common.scad>

height = 15;       // PD_HEIGHT
knob_radius = 20;
knob_height = 8;
knob_offset_x = 30;

union() {
    rounded_box(WIDTH, DEPTH, height, CORNER_RADIUS);
    translate([WIDTH / 2 - knob_offset_x, DEPTH / 2, height])
        cylinder(r=knob_radius, h=knob_height, $fn=32);
    translate([WIDTH / 2 + knob_offset_x, DEPTH / 2, height])
        cylinder(r=knob_radius, h=knob_height, $fn=32);
}
