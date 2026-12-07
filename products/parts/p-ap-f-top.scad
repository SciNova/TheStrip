// p-ap-f-top.scad - AP-F's wall + top, fused into one piece (mirrors
// p-mp-b-bottom's role, just inverted: the solid structural half is the
// TOP here, not the bottom, since access is from underneath). Open at
// the bottom for the removable lid (p-ap-f-bottom) to attach via 4
// screws; the top face has a round hole (same radius as the old solid
// dome's own base) for a real arcade pushbutton assembly to mount
// through, instead of modeling the button as part of this shell.
include <common.scad>

width = 100;    // PA_F_WIDTH
depth = 100;    // PA_F_DEPTH
height = 50;    // PA_F_HEIGHT
thickness = 2;  // wall/top thickness - thicker than MP-B's 1mm, per request
button_hole_radius = 40;  // PA_F_BUTTON_RADIUS

screw_boss_radius = 3;
screw_hole_radius = 1;
screw_head_clearance = 2;
screw_top_margin = 1;  // pilot hole stays blind, doesn't break through the visible top face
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

            // hollow interior, open at the bottom - the top `thickness`
            // mm stays solid (the top face), everything below it down
            // through z=0 is removed.
            translate([thickness, thickness, -1])
                rounded_box(width - 2 * thickness, depth - 2 * thickness, height - thickness + 1, CORNER_RADIUS - thickness);
        }

        // screw bosses, hanging from the solid top face down toward the
        // open bottom, stopping short of the lid's own level by
        // screw_head_clearance (same reasoning as p-mp-b-bottom's bosses)
        for (c = screw_corners)
            translate([c[0], c[1], screw_boss_bottom_z])
                cylinder(r=screw_boss_radius, h=height - screw_boss_bottom_z, $fn=32);
    }

    // round hole for the real pushbutton assembly, through the top face
    translate([width / 2, depth / 2, height - thickness - 1])
        cylinder(r=button_hole_radius, h=thickness + 2, $fn=64);

    // pilot holes, bored up from each boss's bottom end, blind at the top
    for (c = screw_corners)
        translate([c[0], c[1], screw_boss_bottom_z - 1])
            cylinder(r=screw_hole_radius, h=(height - screw_top_margin) - screw_boss_bottom_z + 1, $fn=16);
}
