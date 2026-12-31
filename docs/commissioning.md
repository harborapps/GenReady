# Commissioning checklist

## Development bench (no power system connection)
- [ ] Run native tests and compile both PlatformIO environments.
- [ ] Flash demo over USB; verify mode is clearly marked and telemetry changes.
- [ ] Reboot and verify accumulated runtime survives a checkpoint.
- [ ] Stop Wi-Fi and confirm displayed values clear; no actuation should occur.
- [ ] Validate 14-day scheduling, missing/rolled-back clock, and confirmation refusal without a completed observed run.
- [ ] Check the monitor build with calibration disabled: all values unavailable and engine unknown.
- [ ] Test professionally specified isolated interfaces with current-limited low-voltage bench signals across their calibrated range.
- [ ] Verify status contacts separately and both ambiguous combinations.
- [ ] Check NVS failure and power-cycle behavior; do not report an unsaved confirmation as successful.

## Installation and supervised trials (qualified personnel)
- [ ] Diagnose donor stator, rotor, regulator and engine; confirm mechanical and fuel suitability.
- [ ] Verify alternator documentation, ratings, cooling, drive/guard and fault behavior.
- [ ] Verify compatible battery chemistry, charger, independent protection, inverter surge and transfer controller.
- [ ] Install and commission code-compliant gas and electrical equipment; no dependency on GenReady.
- [ ] Independently measure start, steady load and transient response under a supervised approved test.
- [ ] Test independent shutdown, transfer interlocks and loss of monitor power/network.
- [ ] Validate all sensors against independent instruments.
- [ ] Set maintenance intervals according to equipment-specific manuals; 14 days is a user-selected reminder, not a manufacturer requirement.

## Exercise records
Run the appropriate manufacturer/controller exercise procedure under the required supervision. Inspect results; only after successful completion use USB serial `record-exercise` (newline). The prototype requires a valid clock, a stopped status and at least 15 seconds observed running in a completed run since boot or the preceding confirmation. This is evidence that some run occurred, **not** an automatic test pass or minimum exercise duration. The operator verifies the complete prescribed test and load response. The next reminder is due 14 days after confirmation. A reboot before recording may require another inspected exercise. No automatic start occurs.
