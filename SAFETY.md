# Safety boundary

**Experimental monitor only, not a certified controller or a field-ready wiring design.**

A standby generator can kill through carbon monoxide, electrical shock/backfeed, fire, high-current battery arcs, moving parts and unexpected automatic starts. A modified generator may no longer meet its listing or local installation requirements.

- Keep fuel control, overspeed, oil pressure, engine temperature, emergency stops, overcurrent protection, battery protection, anti-islanding and transfer interlocks independent of GenReady. No GPIO is assigned to actuation. Companion command requests can change simulation state only; no live controller connection exists.
- Never connect the ESP32 directly to 12/24 V batteries, alternator output, starter circuits, generator AC or utility mains. Use professionally specified isolation, signal conditioning, fused feeds, transient protection and an enclosure. A generic voltage divider, breadboard or unverified hobby AC module is not a safe high-energy interface.
- Treat battery banks as high-energy sources even at low voltage; the rated alternator output can exceed 5 kW.
- Use a compatible, listed and independently controlled transfer arrangement. Never backfeed a building, parallel utility power or bypass original protective circuits. A qualified electrician must evaluate the entire conversion (including grounding, neutral bonding, leg capacity, transfer mode, conductor protection and permits).
- Fuel piping and combustion safety require qualified installation to manufacturer instructions and applicable codes. Keep exhaust and combustion away from occupied spaces; use outdoor installation and properly located CO alarms. Do not operate indoors, including garages.
- Disable automatic start and isolate all energy sources under the applicable service procedure before servicing. Preserve cooling, mounting, guarding and weather protection. No improvised spinning-motor or load-bank tests.
- An exercise reminder/observed runtime does not demonstrate adequate output, safe combustion or successful transfer. Automatic or loaded tests may be considered only after the independently controlled generator is commissioned and supervised.
- Do not use GenReady telemetry to override a safety device, or treat a normal display as proof of safety.

## Independent references
- [Generac guidance on automatic transfer switches](https://support.generac.com/s/article/Do-I-need-an-automatic-transfer-switch-to-be-installed-with-my-home-standby-generator)
- [Espressif ESP32-S3 design checklist](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html)
- [Original alternator manufacturer's product data](https://www.prestolite-eu.com/Category/A0014743JB)
