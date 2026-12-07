// ap-f.scad - AP-F: one arcade button base, with a real dome button
// (spherical cap, not an approximated squashed sphere).
include <common.scad>

cell_w = 100;    // PA_F_WIDTH
cell_d = 100;    // PA_F_DEPTH
height = 50;     // PA_F_HEIGHT
button_radius = 40;
button_cap_h = 30;

union() {
    rounded_box(cell_w, cell_d, height, CORNER_RADIUS);
    dome(cell_w / 2, cell_d / 2, button_radius, button_cap_h, height);
}
