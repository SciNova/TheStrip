// c2.scad - MP-B + MPP-X stacked (the assembled combo): one continuous
// box, mp-b's height then mpp-x's, with mpp-x's buttons on top. No
// system buttons on this combo (the original build_pbpn doesn't add them
// either).
include <common.scad>

mp_b_height = 10;   // PB_HEIGHT
mpp_x_height = 7;   // PN_HEIGHT
button_size = 14;
button_radius = 2;
button_height = 2;
fire_radius = 8;
total_height = mp_b_height + mpp_x_height;

square_buttons = [
    [19, 25], [55, 25], [37, 11], [37, 39],
    [83, 35], [101, 35], [119, 35], [137, 35],
];
fire_buttons = [
    [98, 14], [124, 14],
];

union() {
    rounded_box(WIDTH, DEPTH, total_height, CORNER_RADIUS);
    for (p = square_buttons)
        translate([p[0] - button_size / 2, p[1] - button_size / 2, total_height])
            rounded_box(button_size, button_size, button_height, button_radius);
    for (p = fire_buttons)
        translate([p[0], p[1], total_height])
            cylinder(r=fire_radius, h=button_height, $fn=32);
}
