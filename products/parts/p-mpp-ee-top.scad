// p-mpp-ee-top.scad - MPP-EE's own wall + top, mirroring p-mpp-x-top's
// pattern: a standalone shell, open at the bottom, with 2 round holes
// through the top face for the real rotary encoders' own threaded
// mounting bushings (EC11-style, M7x0.75, 7mm panel hole - see the
// encoder hole size discussion), instead of the old solid raised knobs,
// plus its own 4 corner screw bosses. Its own lid is p-mpp-x-bottom -
// same generic WIDTH/DEPTH/CORNER_RADIUS inset slab, nothing MPP-X
// specific about it, so it's reused rather than duplicated.
include <common.scad>

height = 15;       // PD_HEIGHT
thickness = 1;     // matches the rest of the Mini Pads family
knob_offset_x = 30;         // KNOB_OFFSET_X
encoder_hole_radius = 3.5;  // 7mm panel hole / 2, EC11-style M7x0.75 bushing

screw_boss_radius = 3;
screw_hole_radius = 1;
screw_head_clearance = 2;
screw_top_margin = 1;
screw_boss_bottom_z = thickness + screw_head_clearance;
screw_corners = [
    [CORNER_RADIUS, CORNER_RADIUS],
    [WIDTH - CORNER_RADIUS, CORNER_RADIUS],
    [CORNER_RADIUS, DEPTH - CORNER_RADIUS],
    [WIDTH - CORNER_RADIUS, DEPTH - CORNER_RADIUS],
];

difference() {
    union() {
        difference() {
            rounded_box(WIDTH, DEPTH, height, CORNER_RADIUS);

            translate([thickness, thickness, -1])
                rounded_box(WIDTH - 2 * thickness, DEPTH - 2 * thickness, height - thickness + 1, CORNER_RADIUS - thickness);
        }

        for (c = screw_corners)
            translate([c[0], c[1], screw_boss_bottom_z])
                cylinder(r=screw_boss_radius, h=height - screw_boss_bottom_z, $fn=32);
    }

    translate([WIDTH / 2 - knob_offset_x, DEPTH / 2, height - thickness - 1])
        cylinder(r=encoder_hole_radius, h=thickness + 2, $fn=32);
    translate([WIDTH / 2 + knob_offset_x, DEPTH / 2, height - thickness - 1])
        cylinder(r=encoder_hole_radius, h=thickness + 2, $fn=32);

    for (c = screw_corners)
        translate([c[0], c[1], screw_boss_bottom_z - 1])
            cylinder(r=screw_hole_radius, h=(height - screw_top_margin) - screw_boss_bottom_z + 1, $fn=16);
}
