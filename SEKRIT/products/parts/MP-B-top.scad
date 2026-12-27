// p-mp-b-top.scad - MP-B's top cap: now that p-mp-b-bottom's wall runs
// the full height (no gap left for this lid to cap over from outside),
// this drops INTO the wall's own top opening instead - sized to match
// its inner cavity exactly (inset by `thickness` on every side, same
// radius reduction the wall's own inner cutout uses), flush with the
// wall's top rim rather than overlapping its outer footprint.
include <common.scad>

height = 10;    // PB_HEIGHT
thickness = 1;  // MP_B_TOP_THICKNESS

// screw holes, standard 2-stage counterbore: a narrow clearance hole
// through the full lid for the screw's shaft, and a wider, shallower
// recess on top for the head to sit sunk into rather than proud of the
// surface. Placeholder sizes, same as p-mp-b-bottom's bosses (same
// (radius, radius)-from-corner position, in absolute WIDTH/DEPTH terms,
// not relative to this lid's own inset/shifted footprint).
clearance_radius = 1.2;
counterbore_radius = 2.5;
counterbore_depth = 0.6;
screw_corners = [
    [CORNER_RADIUS, CORNER_RADIUS],
    [WIDTH - CORNER_RADIUS, CORNER_RADIUS],
    [CORNER_RADIUS, DEPTH - CORNER_RADIUS],
    [WIDTH - CORNER_RADIUS, DEPTH - CORNER_RADIUS],
];

// board-to-board connector: same 19 holes, same position, as
// p-mp-b-5c-top's own (that file's connector_y, worked out there from
// its own cavity position, happens to land at y=6 - copied here as the
// same fixed value, not re-derived, since this variant has no cavity to
// derive it from).
connector_pin_count = 19;
connector_pitch = 2.54;
connector_hole_radius = 0.5;
connector_y = 6;
connector_span = (connector_pin_count - 1) * connector_pitch;

// standing on the floor: this lid is authored at its assembled height
// (dropped into the wall's own top opening), so lowered here by that
// same offset to rest flat on z=0 as a standalone part.
translate([0, 0, -(height - thickness)])
    difference() {
        translate([thickness, thickness, height - thickness])
            rounded_box(WIDTH - 2 * thickness, DEPTH - 2 * thickness, thickness, CORNER_RADIUS - thickness);

        for (c = screw_corners) {
            translate([c[0], c[1], height - thickness - 1])
                cylinder(r=clearance_radius, h=thickness + 2, $fn=32);
            translate([c[0], c[1], height - counterbore_depth])
                cylinder(r=counterbore_radius, h=counterbore_depth + 1, $fn=32);
        }

        for (i = [0 : connector_pin_count - 1])
            translate([WIDTH / 2 - connector_span / 2 + i * connector_pitch, connector_y, height - thickness - 1])
                cylinder(r=connector_hole_radius, h=thickness + 2, $fn=16);
    }
