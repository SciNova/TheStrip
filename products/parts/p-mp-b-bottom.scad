// p-mp-b-bottom.scad
// Floor + wall of MP-B's base shell. The wall runs all the way up to the
// top (height - thickness, not height - 2*thickness) - the top lid gets
// made smaller to fit inside it later, instead of the wall stopping short
// to leave room for the lid's own thickness.

width = 150;
depth = 50;
height = 10;
radius = 8;
thickness = 1;

wall_height = height - thickness;

// button holes: width 12mm each, centered 4mm tall on the wall, on the
// y=0 face (OpenSCAD is Z-up, and the viewer's Z-up-to-Y-up conversion
// flips front/back, so this is the wall that faces the viewer's
// +Z/"front" once loaded) - POWER, BT, MENU, PREV, NEXT, PAUSE, left to right
button_width = 12;
button_height = 4;
button_x = [10, 27, 77, 94, 111, 128];
// centered on the whole piece's height (0..height), not the wall segment
// alone - the wall's own translate([0,0,thickness]) means a local z of 0
// there is already at world z=thickness, so this has to subtract that
// back out, or the holes end up shifted up by half the floor's thickness.
button_z = (height - button_height) / 2 - thickness;

// usb hole: 10x4mm, centered on the opposite wall (y=depth), same
// vertical centering as the buttons. Centered horizontally between the
// left edge and the 5C battery cavity's own left edge (cavity_left) -
// this piece is shared across every variant, including ones with no
// cavity at all, but the position has to be picked once and shared, so
// it's chosen to make sense for the 5C variant rather than just
// centered on the whole board.
usb_width = 10;
usb_height = 4;
cavity_left = (width - 55) / 2;  // mirrors p-mp-b-5c-top's own cavity_x
usb_x = cavity_left / 2 - usb_width / 2;
usb_z = (height - usb_height) / 2 - thickness;

// 4 corner screw bosses - placeholder sizes, to refine once a real screw
// is picked. Centered at the fillet's own center (radius, radius) from
// each corner, same reasoning as the screw-position discussion: farthest
// from both edges while staying as close to the corner as possible.
// `thickness` doubles as the lid's own thickness here too (both are the
// same settled 1mm value) - boss_height stops short of where the lid
// sits by head_clearance, leaving room for the screw head under the lid
// instead of poking into it. The pilot hole is blind (stops
// floor_margin above the true bottom), not a hole through the outside.
screw_boss_radius = 3;
screw_hole_radius = 1;
screw_head_clearance = 2;
screw_floor_margin = 1;
screw_boss_height = height - thickness - screw_head_clearance;
screw_corners = [
    [radius, radius],
    [width - radius, radius],
    [radius, depth - radius],
    [width - radius, depth - radius],
];

module rounded_box(w, d, h, r) {
    hull() {
        translate([r, r, 0]) cylinder(r=r, h=h, $fn=32);
        translate([w - r, r, 0]) cylinder(r=r, h=h, $fn=32);
        translate([r, d - r, 0]) cylinder(r=r, h=h, $fn=32);
        translate([w - r, d - r, 0]) cylinder(r=r, h=h, $fn=32);
    }
}

difference() {
    union() {
        // floor
        rounded_box(width, depth, thickness, radius);

        // wall, with the inner cavity and all the holes cut in one pass
        translate([0, 0, thickness])
            difference() {
                rounded_box(width, depth, wall_height, radius);

                translate([thickness, thickness, -1])
                    rounded_box(width - 2 * thickness, depth - 2 * thickness, wall_height + 2, radius - thickness);

                for (bx = button_x)
                    translate([bx, -1, button_z])
                        cube([button_width, thickness + 2, button_height]);

                translate([usb_x, depth - thickness - 1, usb_z])
                    cube([usb_width, thickness + 2, usb_height]);
            }

        // screw bosses
        for (c = screw_corners)
            translate([c[0], c[1], 0])
                cylinder(r=screw_boss_radius, h=screw_boss_height, $fn=32);
    }

    // pilot holes, bored down from each boss's top, blind at the bottom
    for (c = screw_corners)
        translate([c[0], c[1], screw_floor_margin])
            cylinder(r=screw_hole_radius, h=screw_boss_height - screw_floor_margin + 1, $fn=32);
}
