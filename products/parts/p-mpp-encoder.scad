// p-mpp-encoder.scad - one MPP-EE rotary-encoder knob: for now just a
// solid cylinder, same r=20/h=8 already settled for this knob in
// mpp-ee.scad/c1.scad (the fused product-level meshes) - not a new
// guess, the real design (grip texture, D-shaft bore to mount on the
// encoder's own shaft) comes later.
// standing on the floor (default cylinder placement: base at z=0).
cylinder(r=20, h=8, $fn=64);
