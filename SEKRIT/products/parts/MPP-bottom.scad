// p-mpp-x-bottom.scad - MPP-X's own lid, mirroring p-ap-f-bottom: a
// thin inset slab that drops into the top piece's open bottom, flush
// with its rim, with 4 counterbored screw holes.
include <common.scad>

thickness = 1;  // matches p-mpp-x-top's own wall thickness

clearance_radius = 1.2;
counterbore_radius = 2.5;
counterbore_depth = 0.6;
screw_corners = [
    [CORNER_RADIUS, CORNER_RADIUS],
    [WIDTH - CORNER_RADIUS, CORNER_RADIUS],
    [CORNER_RADIUS, DEPTH - CORNER_RADIUS],
    [WIDTH - CORNER_RADIUS, DEPTH - CORNER_RADIUS],
];

difference() {
    translate([thickness, thickness, 0])
        rounded_box(WIDTH - 2 * thickness, DEPTH - 2 * thickness, thickness, CORNER_RADIUS - thickness);

    for (c = screw_corners) {
        translate([c[0], c[1], -1])
            cylinder(r=clearance_radius, h=thickness + 2, $fn=32);
        translate([c[0], c[1], -1])
            cylinder(r=counterbore_radius, h=counterbore_depth + 1, $fn=32);
    }
}
