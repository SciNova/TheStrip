// p-mp-b-5c-top.scad - MP-B-5C's own top cap: same as p-mp-b-top, plus
// a real BL-5C battery compartment - the lid's own cutout (an opening,
// matching the old design's "open... no lid" top) PLUS walls hanging
// down from the lid's underside to the floor's own top surface
// (p-mp-b-bottom, shared across variants, not part of this piece), so
// the battery actually sits in an enclosed pocket rather than just
// looking at a hole in a 1mm sheet.
include <common.scad>

height = 10;    // PB_HEIGHT
thickness = 1;  // MP_B_TOP_THICKNESS, also this compartment wall's own thickness

clearance_radius = 1.2;
counterbore_radius = 2.5;
counterbore_depth = 0.6;
screw_corners = [
    [CORNER_RADIUS, CORNER_RADIUS],
    [WIDTH - CORNER_RADIUS, CORNER_RADIUS],
    [CORNER_RADIUS, DEPTH - CORNER_RADIUS],
    [WIDTH - CORNER_RADIUS, DEPTH - CORNER_RADIUS],
];

// BL-5C battery cavity footprint - same MP_B_5C_CAVITY_X/Z as the old
// single-piece design, centered in X but pushed toward the back wall
// (y=depth, the USB side) rather than centered front-to-back - leaving
// one clear strip along the front wall (the button side) for the
// board-to-board connector, instead of a centered cavity splitting that
// space in two. The compartment wall's OUTER face matches this exactly,
// flush with the lid's own cutout edge.
cavity_w = 55;
cavity_d = 36;
cavity_back_margin = 2;  // clearance from the back wall's own inner face
cavity_x = (WIDTH - cavity_w) / 2;
cavity_y = (DEPTH - thickness) - cavity_back_margin - cavity_d;
// floor's top (thickness) to lid's underside (height - thickness), +1
// overshoot past that so the wall's top face doesn't land exactly on
// the hole-cut's own boundary - two independently-built solids meeting
// at an exactly coincident plane is a classic CSG precision trap.
cavity_wall_height = height - 2 * thickness + 1;

// board-to-board connector: 19 holes (placeholder pin-hole diameter),
// standard 2.54mm pitch, centered on the pad's own width, on the
// midline of the free strip between the front wall's inner face
// (thickness) and the cavity's own front edge (cavity_y).
connector_pin_count = 19;
connector_pitch = 2.54;
connector_hole_radius = 0.5;
connector_y = (thickness + cavity_y) / 2;
connector_span = (connector_pin_count - 1) * connector_pitch;

// standing on the floor: the compartment walls/floor already hang down
// to z=thickness (not z=0, by design - see cavity_wall_height's own
// overshoot comment), so that's this piece's true lowest point; lowered
// by that same offset to rest flat on z=0 as a standalone part.
translate([0, 0, -thickness])
    union() {
        difference() {
            translate([thickness, thickness, height - thickness])
                rounded_box(WIDTH - 2 * thickness, DEPTH - 2 * thickness, thickness, CORNER_RADIUS - thickness);

            for (c = screw_corners) {
                translate([c[0], c[1], height - thickness - 1])
                    cylinder(r=clearance_radius, h=thickness + 2, $fn=32);
                translate([c[0], c[1], height - counterbore_depth])
                    cylinder(r=counterbore_radius, h=counterbore_depth + 1, $fn=32);
            }

            translate([cavity_x, cavity_y, height - thickness - 1])
                cube([cavity_w, cavity_d, thickness + 2]);

            for (i = [0 : connector_pin_count - 1])
                translate([WIDTH / 2 - connector_span / 2 + i * connector_pitch, connector_y, height - thickness - 1])
                    cylinder(r=connector_hole_radius, h=thickness + 2, $fn=16);
        }

        // compartment walls, hanging from the lid down to the floor
        translate([cavity_x, cavity_y, thickness])
            difference() {
                cube([cavity_w, cavity_d, cavity_wall_height]);
                translate([thickness, thickness, -1])
                    cube([cavity_w - 2 * thickness, cavity_d - 2 * thickness, cavity_wall_height + 2]);
            }

        // compartment floor - this piece's own, not relying on it resting
        // flush against the shared bottom's floor - sitting right above that
        // floor's own thickness
        translate([cavity_x, cavity_y, thickness])
            cube([cavity_w, cavity_d, thickness]);
    }
