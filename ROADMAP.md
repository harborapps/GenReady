# Roadmap
- **v0.1 — starter:** read-only simulation and calibrated input prototype, runtime, biweekly reminder, battery voltage and AC leg monitoring.
- **v0.2 — robust hardware:** validated isolated DC/AC transducers, fault diagnostics, RTC, monotonic log retention, bench and HIL tests.
- **v0.3 — battery health:** chemistry-specific SOC and charge tracking (calibrated current), crank sag capture with adequate sample rate, capacity/condition evidence, temperature, separate starting and buffer banks.
- **v0.4 — maintenance:** configurable service intervals and runtime reminders, persistent timestamped history/events, CSV export, exercise reports.
- **v0.5 — generator diagnostics:** RPM, frequency, current, power, kWh, temperatures, oil-pressure status and optional independently measured fuel consumption.
- **v0.6 — standby integration:** after professional design review, an approved controller interface for scheduled requests and exercise results. No direct ESP32 start/fuel/transfer control. Validate fail-safe behavior and local lockout.
- **v0.7 — integrations:** authenticated local API, encrypted communications, MQTT/Home Assistant, optional notifications and safe signed updates.
- **v0.8 — hardware:** reviewed interface-board design and environmental/EMC testing.
- **v1.0:** validated reference installations with documented limitations. Not a certification claim.
