// mp-b.scad - MP-B: plain rounded-corner box, 6 system button bumps on
// the long wall facing the player (y=0 face - OpenSCAD is Z-up, and the
// viewer's Z-up-to-Y-up conversion flips front/back, so this is the wall
// that actually faces the viewer's +Z/"front" once loaded). Same values
// as generate.py's PB_HEIGHT/MP_B_BUTTON_* constants.
include <common.scad>

height = 10;       // PB_HEIGHT
button_width = 12;
button_height = 6;
button_protrusion = 2;
// left to right: POWER, BT, (gap), MENU, PREV, NEXT, PAUSE
button_x = [10, 27, 77, 94, 111, 128];
button_z = (height - button_height) / 2;

union() {
    rounded_box(WIDTH, DEPTH, height, CORNER_RADIUS);
    for (bx = button_x)
        translate([bx, -button_protrusion, button_z])
            cube([button_width, button_protrusion, button_height]);
}
