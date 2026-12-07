// mp-b-5c.scad - MP-B-5C: same box + buttons as mp-b, plus an open BL-5C
// battery cavity cut into the top (no lid, covered by the snap-on panel)
// and a USB-C slot cut through the back wall (y=depth, opposite the
// buttons - see mp-b.scad for why buttons are on y=0, not y=depth).
include <common.scad>

height = 10;        // PB_HEIGHT
button_width = 12;
button_height = 6;
button_protrusion = 2;
button_x = [10, 27, 77, 94, 111, 128];
button_z = (height - button_height) / 2;

cavity_w = 55;
cavity_d = 36;
cavity_h = 6;
cavity_x = (WIDTH - cavity_w) / 2;
cavity_y = (DEPTH - cavity_d) / 2;
cavity_z = height - cavity_h;

usb_w = 10;
usb_h = 4;
// centered between the board's left edge and the cavity's own left edge
usb_x = ((0) + cavity_x) / 2 - usb_w / 2;
usb_z = (height - usb_h) / 2;

difference() {
    union() {
        rounded_box(WIDTH, DEPTH, height, CORNER_RADIUS);
        for (bx = button_x)
            translate([bx, -button_protrusion, button_z])
                cube([button_width, button_protrusion, button_height]);
    }

    translate([cavity_x, cavity_y, cavity_z])
        cube([cavity_w, cavity_d, cavity_h + 1]);

    translate([usb_x, DEPTH - 3, usb_z])
        cube([usb_w, 3 + 1, usb_h]);
}
