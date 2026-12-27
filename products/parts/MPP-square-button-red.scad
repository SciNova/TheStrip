// p-mpp-square-button.scad - one MPP-X square-button cap (the 8
// D-pad/ABCD buttons), captive in its hole: same captive box-plus-plate
// pattern as p-mp-b-button.scad, just reoriented for a hole through a
// top face (Z) instead of a side wall (Y). Same hole size as all 8 of
// p-mpp-x-top's own square buttons (14x14mm, r=2 corners), so one
// design serves all of them.
include <common.scad>

hole_size = 14;         // button_size, p-mpp-x-top.scad
hole_radius = 2;        // button_radius, p-mpp-x-top.scad
panel_thickness = 1;    // thickness, p-mpp-x-top.scad

clearance = 0.25;       // per side, so the box fits through the hole freely
outer_protrusion = 2;   // how far the box pokes out past the panel's outer face
inner_overlap = 1;      // how far the box continues inside before the plate starts

plate_margin = 1;       // plate is this much bigger than the hole, per side
plate_thickness = 1;

box_size = hole_size - 2 * clearance;
box_radius = hole_radius - clearance;
box_length = outer_protrusion + panel_thickness + inner_overlap;
plate_size = hole_size + 2 * plate_margin;
plate_radius = hole_radius + plate_margin;

// standing on the floor: flipped upside down (plate down, pressable cap
// up, matching p-mp-b-button's own resting orientation) and lifted so
// the plate's own bottom face sits at z=0.
lift = panel_thickness + inner_overlap + plate_thickness;

translate([0, 0, lift])
    mirror([0, 0, 1])
    union() {
        translate([-box_size / 2, -box_size / 2, -outer_protrusion])
            rounded_box(box_size, box_size, box_length, box_radius);
        translate([-plate_size / 2, -plate_size / 2, panel_thickness + inner_overlap])
            rounded_box(plate_size, plate_size, plate_thickness, plate_radius);
    }
