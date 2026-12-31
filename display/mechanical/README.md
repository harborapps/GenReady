# Station enclosure study

OpenSCAD parametric, three printable candidate parts: front housing, removable perforated rear cover with magnet recesses/wall screw holes, and inclined desktop cradle. The default case dimensions are **82 × 112 × 32.8 mm assembled** (82 × 112 × 29 mm front plus 3.8 mm cover). These dimensions are illustrative and not a measured fit to a particular TFT or ESP32-S3.

- Adjust screen aperture, case depth, mounting boss/fastener sizes, control button holes, USB opening and board carrier to the exact board and TFT. Add an insulating board carrier and fastened standoffs; do not let PCBs or metal fasteners touch. Verify USB alignment, button actuator reach and display clearance.
- For a magnetic mounting installation, select a covered/captured magnet arrangement with sufficient retention; assess pull/shear, enclosure weight, fridge finish protection and cable strain relief. Avoid loose magnets and keep them away from magnet-sensitive equipment. The default recesses are only a geometry starting point.
- Wall: rear plate through holes are provided for candidate fasteners; choose safe anchoring and standoffs for the wall and cable path. Inspect the installation and confirm enclosure-to-back attachment.
- Desk: separate tilted cradle. Verify stability, USB cable routing and tip resistance. Do not assume the model is validated for a final part.
- Prototype print and test fits before using. Choose suitable nonconductive material and verify ventilation, temperatures, supply, clearance and mechanical strength. Indoor dry use only. Neither the dimensions nor fasteners constitute a certified product enclosure.

Examples (from repository root):
```sh
openscad -o station-front.stl -D 'part="front"' display/mechanical/station.scad
openscad -o station-back.stl -D 'part="back"' display/mechanical/station.scad
openscad -o station-stand.stl -D 'part="stand"' display/mechanical/station.scad
```
