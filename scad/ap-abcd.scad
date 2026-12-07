// ap-abcd.scad - AP-ABCD: 4 of AP-F's own cells side by side, one shared box.
include <common.scad>

cell_w = 100;    // PA_F_WIDTH
cell_d = 100;    // PA_F_DEPTH
height = 50;     // PA_F_HEIGHT
button_radius = 40;
button_cap_h = 30;
count = 4;
width = cell_w * count;

union() {
    rounded_box(width, cell_d, height, CORNER_RADIUS);
    for (i = [0 : count - 1])
        dome(cell_w * (i + 0.5), cell_d / 2, button_radius, button_cap_h, height);
}
