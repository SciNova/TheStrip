// p-mpp-x-top.scad - MPP-X's own wall + top, mirroring p-ap-f-top's
// pattern: a standalone shell, open at the bottom, with 10 holes through
// the top face (8 D-pad/ABCD + 2 fire buttons) for real button
// mechanisms to mount through, instead of the old solid raised bumps,
// plus its own 4 corner screw bosses. A separate SKU's own 2-part
// split, same as every other part pair so far - not tied to MP-B's own
// pieces at all.
include <common.scad>

height = 7;        // PN_HEIGHT
thickness = 1;     // matches the rest of the Mini Pads family
button_size = 14;
button_radius = 2;
fire_radius = 8;

square_buttons = [
    [19, 25], [55, 25], [37, 11], [37, 39],
    [83, 35], [101, 35], [119, 35], [137, 35],
];
fire_buttons = [
    [98, 14], [124, 14],
];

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

    for (p = square_buttons)
        translate([p[0] - button_size / 2, p[1] - button_size / 2, height - thickness - 1])
            rounded_box(button_size, button_size, thickness + 2, button_radius);
    for (p = fire_buttons)
        translate([p[0], p[1], height - thickness - 1])
            cylinder(r=fire_radius, h=thickness + 2, $fn=32);

    for (c = screw_corners)
        translate([c[0], c[1], screw_boss_bottom_z - 1])
            cylinder(r=screw_hole_radius, h=(height - screw_top_margin) - screw_boss_bottom_z + 1, $fn=16);
}
