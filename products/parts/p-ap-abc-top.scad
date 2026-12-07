// p-ap-abc-top.scad - AP-ABC's wall + top, mirrors p-ap-f-top: same
// shell, but 3 of AP-F's own 100mm cells side by side, one shared box,
// one round button hole per cell (screw bosses stay at the 4 overall
// corners only, not per cell).
include <common.scad>

cell_w = 100;   // PA_F_WIDTH
depth = 100;    // PA_F_DEPTH
height = 50;    // PA_F_HEIGHT
thickness = 2;
button_hole_radius = 40;  // PA_F_BUTTON_RADIUS
count = 3;
width = cell_w * count;

screw_boss_radius = 3;
screw_hole_radius = 1;
screw_head_clearance = 2;
screw_top_margin = 1;
screw_boss_bottom_z = thickness + screw_head_clearance;
screw_corners = [
    [CORNER_RADIUS, CORNER_RADIUS],
    [width - CORNER_RADIUS, CORNER_RADIUS],
    [CORNER_RADIUS, depth - CORNER_RADIUS],
    [width - CORNER_RADIUS, depth - CORNER_RADIUS],
];

difference() {
    union() {
        difference() {
            rounded_box(width, depth, height, CORNER_RADIUS);

            translate([thickness, thickness, -1])
                rounded_box(width - 2 * thickness, depth - 2 * thickness, height - thickness + 1, CORNER_RADIUS - thickness);
        }

        for (c = screw_corners)
            translate([c[0], c[1], screw_boss_bottom_z])
                cylinder(r=screw_boss_radius, h=height - screw_boss_bottom_z, $fn=32);
    }

    for (i = [0 : count - 1])
        translate([cell_w * (i + 0.5), depth / 2, height - thickness - 1])
            cylinder(r=button_hole_radius, h=thickness + 2, $fn=64);

    for (c = screw_corners)
        translate([c[0], c[1], screw_boss_bottom_z - 1])
            cylinder(r=screw_hole_radius, h=(height - screw_top_margin) - screw_boss_bottom_z + 1, $fn=16);
}
