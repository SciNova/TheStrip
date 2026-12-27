// p-mp-b-button.scad - one system-button cap, captive in its hole:
// a narrow box that fits through the hole (with clearance) to be the
// pressable face from outside, and a wider plate behind it (inside the
// shell) too large to pass back through the hole - the wall's own
// inner face stops it there, so it can't fall out, without glue or a
// snap-fit of its own. Assembled from the inside before the lid goes on.
// Same hole size as all 6 of p-mp-b-bottom's own buttons (uniform
// 12x4mm), so one design serves all of them.
include <common.scad>

hole_width = 12;     // button_width, p-mp-b-bottom.scad
hole_height = 4;     // button_height, p-mp-b-bottom.scad
wall_thickness = 1;  // p-mp-b-bottom.scad's own wall thickness

clearance = 0.25;       // per side, so the box fits through the hole freely
outer_protrusion = 2;   // how far the box pokes out past the wall's outer face
inner_overlap = 1;      // how far the box continues inside before the plate starts

plate_margin = 1;       // plate is this much bigger than the hole, per side
plate_thickness = 1;

box_width = hole_width - 2 * clearance;
box_height = hole_height - 2 * clearance;
box_length = outer_protrusion + wall_thickness + inner_overlap;
plate_width = hole_width + 2 * plate_margin;
plate_height = hole_height + 2 * plate_margin;

// standing on the floor: rotated so the insertion axis (originally Y)
// becomes vertical, back plate down, pressable cap up; lifted so the
// plate's own bottom face (now the lowest point) sits at z=0.
lift = wall_thickness + inner_overlap + plate_thickness;

translate([0, 0, lift])
    rotate([-90, 0, 0])
    union() {
        translate([-box_width / 2, -outer_protrusion, -box_height / 2])
            cube([box_width, box_length, box_height]);
        translate([-plate_width / 2, wall_thickness + inner_overlap, -plate_height / 2])
            cube([plate_width, plate_thickness, plate_height]);
    }
