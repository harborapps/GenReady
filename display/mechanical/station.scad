// GenReady Station — parameterized enclosure study, mm.
// Measure the actual TFT breakout, board, buttons, connector and fasteners.
// part: "front", "back", "stand", "assembly"
part = "assembly";
$fn=48;
width=82; height=112; depth=29; wall=2.2;
front_thickness=2.4; back_thickness=3.8;
corner=6;
screen_w=44; screen_h=59; screen_y=11; // relative to case center
button_d=7.2; button_spacing=24; button_y=-39;
usb_w=15; usb_h=10; usb_x=0;
boss_d=8; screw_clear=3.3; pilot_d=2.5;
boss_x=width/2-8; boss_y=height/2-8;
magnet_d=12.5; magnet_depth=2.6;
magnet_x=width/2-16; magnet_y=height/2-18;
stand_depth=66; tilt=12; clearance=0.6;
eps=0.05;

module rounded(w,h,r) {
    offset(r=r) square([w-2*r,h-2*r],center=true);
}
module at_bosses() {
    for(x=[-boss_x,boss_x], y=[-boss_y,boss_y]) translate([x,y,0]) children();
}
module body_outline(d) {
    linear_extrude(d) rounded(width,height,corner);
}
// Front face at z=0, interior opens to positive z.
module front() {
  difference() {
    union() {
      difference() {
        body_outline(depth);
        translate([0,0,front_thickness]) linear_extrude(depth-front_thickness+eps)
          rounded(width-2*wall,height-2*wall,max(corner-wall,1));
      }
      at_bosses() translate([0,0,front_thickness]) cylinder(d=boss_d,h=depth-front_thickness);
      // Internal support ledges for a removable custom board carrier/panel.
      // Intentionally generic: mount actual boards on insulated standoffs.
      for(x=[-width/2+wall+1.6,width/2-wall-1.6])
        translate([x,0,front_thickness+5]) cube([4,height-32,3],center=true);
    }
    translate([0,screen_y,-eps]) linear_extrude(front_thickness+2*eps) rounded(screen_w,screen_h,2);
    for(x=[-button_spacing/2,button_spacing/2]) translate([x,button_y,-eps])
      cylinder(d=button_d,h=front_thickness+2*eps);
    // USB opening in the bottom wall, align to real board or panel extension.
    translate([usb_x,-height/2,depth/2]) cube([usb_w,wall*4,usb_h],center=true);
    // Blind pilots into the rear bosses: must use screws matched to material.
    at_bosses() translate([0,0,depth-9]) cylinder(d=pilot_d,h=9+eps);
  }
}
// Printed flat. Outer surface is z=0; shallow magnet sockets from the outside.
// Use only covered/captured/securely bonded magnets after retention validation.
module back(){
  difference(){
    body_outline(back_thickness);
    at_bosses() translate([0,0,-eps]) cylinder(d=screw_clear,h=back_thickness+2*eps);
    for(x=[-magnet_x,magnet_x],y=[-magnet_y,magnet_y])
      translate([x,y,-eps]) cylinder(d=magnet_d,h=magnet_depth+eps);
    // Two wall screw clearance holes (through); actual mounting method TBD.
    // Install with enclosure detached and appropriate standoffs / fasteners.
    for(y=[-height/2+14,height/2-14])
      translate([0,y,-eps]) cylinder(d=4.5,h=back_thickness+2*eps);
    // Vent field center back, away from magnets and screw positions.
    for(x=[-22:11:22],y=[-20:10:20])
      translate([x,y,-eps]) linear_extrude(back_thickness+2*eps) rounded(6,3,1.4);
  }
}
// Desktop cradle: rear-leaning open slot, print flat and test retention.
// Does not lock to case; add rubber pads and route cable out of bottom opening.
module stand(){
  total_depth=depth+back_thickness+clearance;
  assert(stand_depth > total_depth + 12);
  difference(){
    union(){
      translate([0,0,3]) cube([width+12,stand_depth,6],center=true);
      translate([0,0,15]) cube([width+12,stand_depth,24],center=true);
    }
    // Tilted cavity open at top, leave base underneath.
    translate([0,-4,40]) rotate([tilt,0,0])
      cube([width+2*clearance,total_depth,66],center=true);
    // Cable relief at center front/bottom.
    translate([0,-stand_depth/2,9]) cube([usb_w+6,stand_depth/2,14],center=true);
  }
}

if(part=="front") front();
else if(part=="back") back();
else if(part=="stand") stand();
else if(part=="assembly"){
  color("#273438") front();
  color("#52666b") translate([0,0,depth+back_thickness]) rotate([180,0,0]) back();
  // Stand shown separately to inspect clearances; assembly not collision-validated.
  translate([width+26,0,0]) color("#273438") stand();
}
else assert(false,"Unknown part");
