// p-ap-button.scad - one arcade pushbutton cap, captive in its hole:
// same captive shaft-plus-plate pattern as p-mpp-round-button.scad, just
// sized for AP-F/AP-ABC/AP-ABCD's own 40mm-radius button hole, with a
// real domed pressable top (common.scad's dome(), not a flat cap) rather
// than a flat disc. Authored already resting on the floor (plate down,
// dome up), not rotated/mirrored into place like the smaller buttons.
include <common.scad>

hole_radius = 40;      // PA_F_BUTTON_RADIUS / button_hole_radius, p-ap-*-top.scad
panel_thickness = 2;   // p-ap-*-top.scad's own wall/top thickness

clearance = 0.25;      // so the shaft fits through the hole freely
inner_overlap = 1;     // how far the shaft continues inside before the plate starts
dome_height = 15;      // placeholder rise for the visible pressable dome, half of
                        // the old pre-hole solid dome's PA_F_BUTTON_HEIGHT (30)

plate_margin = 1;      // plate is this much bigger than the hole, all around
plate_thickness = 1;

shaft_radius = hole_radius - clearance;
shaft_height = inner_overlap + panel_thickness;
plate_radius = hole_radius + plate_margin;

union() {
    translate([0, 0, 0])
        cylinder(r=plate_radius, h=plate_thickness, $fn=64);
    translate([0, 0, plate_thickness])
        cylinder(r=shaft_radius, h=shaft_height, $fn=64);
    dome(0, 0, shaft_radius, dome_height, plate_thickness + shaft_height, $fn=64);
}
