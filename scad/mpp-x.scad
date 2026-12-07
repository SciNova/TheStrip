// mpp-x.scad - MPP-X (PN): box + D-pad/ABCD/fire buttons on top, each a
// small raised block. Colors stay a separate concern (no material/texture
// support here) - this is geometry only, same as every other .scad part.
include <common.scad>

height = 7;          // PN_HEIGHT
button_size = 14;
button_radius = 2;
button_height = 2;
fire_radius = 8;

// (center_x, center_y) converted from generate.py's centered coordinates
// (cx, cz) via +WIDTH/2, +DEPTH/2
square_buttons = [
    [19, 25],   // L
    [55, 25],   // R
    [37, 11],   // U
    [37, 39],   // D
    [83, 35],   // BA
    [101, 35],  // BB
    [119, 35],  // BC
    [137, 35],  // BD
];
fire_buttons = [
    [98, 14],   // F1
    [124, 14],  // F2
];

union() {
    rounded_box(WIDTH, DEPTH, height, CORNER_RADIUS);
    for (p = square_buttons)
        translate([p[0] - button_size / 2, p[1] - button_size / 2, height])
            rounded_box(button_size, button_size, button_height, button_radius);
    for (p = fire_buttons)
        translate([p[0], p[1], height])
            cylinder(r=fire_radius, h=button_height, $fn=32);
}
