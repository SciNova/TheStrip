// p-mpp-round-button.scad - one MPP-X round-button cap (the 2 fire
// buttons), captive in its hole: same captive box-plus-plate pattern as
// p-mpp-square-button.scad, just round instead of square. Same hole
// size as both of p-mpp-x-top's own fire buttons (r=8), so one design
// serves both.
include <common.scad>

hole_radius = 8;        // fire_radius, p-mpp-x-top.scad
panel_thickness = 1;    // thickness, p-mpp-x-top.scad

clearance = 0.25;       // so the cap fits through the hole freely
outer_protrusion = 2;   // how far the cap pokes out past the panel's outer face
inner_overlap = 1;      // how far the cap continues inside before the plate starts

plate_margin = 1;       // plate is this much bigger than the hole, all around
plate_thickness = 1;

cap_radius = hole_radius - clearance;
cap_length = outer_protrusion + panel_thickness + inner_overlap;
plate_radius = hole_radius + plate_margin;

// standing on the floor: flipped upside down (plate down, pressable cap
// up, matching p-mp-b-button's own resting orientation) and lifted so
// the plate's own bottom face sits at z=0.
lift = panel_thickness + inner_overlap + plate_thickness;

translate([0, 0, lift])
    mirror([0, 0, 1])
    union() {
        translate([0, 0, -outer_protrusion])
            cylinder(r=cap_radius, h=cap_length, $fn=64);
        translate([0, 0, panel_thickness + inner_overlap])
            cylinder(r=plate_radius, h=plate_thickness, $fn=64);
    }
