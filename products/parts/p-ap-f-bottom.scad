// p-ap-f-bottom.scad - AP-F's own lid, mirrored from p-mp-b-top: a
// thin inset slab that drops into the top piece's open bottom, flush
// with its rim, with 4 counterbored screw holes - the counterbore
// recess faces down (the screw enters from underneath, since this lid
// IS the bottom here, not capping over the top).
include <common.scad>

width = 100;    // PA_F_WIDTH
depth = 100;    // PA_F_DEPTH
thickness = 2;  // matches p-ap-f-top's own wall thickness

clearance_radius = 1.2;
counterbore_radius = 2.5;
counterbore_depth = 0.6;
screw_corners = [
    [CORNER_RADIUS, CORNER_RADIUS],
    [width - CORNER_RADIUS, CORNER_RADIUS],
    [CORNER_RADIUS, depth - CORNER_RADIUS],
    [width - CORNER_RADIUS, depth - CORNER_RADIUS],
];

difference() {
    translate([thickness, thickness, 0])
        rounded_box(width - 2 * thickness, depth - 2 * thickness, thickness, CORNER_RADIUS - thickness);

    for (c = screw_corners) {
        translate([c[0], c[1], -1])
            cylinder(r=clearance_radius, h=thickness + 2, $fn=32);
        translate([c[0], c[1], -1])
            cylinder(r=counterbore_radius, h=counterbore_depth + 1, $fn=32);
    }
}
