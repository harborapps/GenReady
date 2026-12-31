# System architecture

## Candidate power system (not yet engineered)
```mermaid
flowchart LR
  E[Guardian donor engine] --> A[24 V alternator]
  A --> B[Protected DC battery system]
  B --> I[Compatible split-phase inverter]
  I --> T[Independent listed transfer equipment]
  T --> H[Essential circuits]
  C[Independent standby controller] --> E
  C --> T
  S[Isolated measurement interfaces] -.-> M[ESP32 GenReady]
  A -.-> S
  B -.-> S
  I -.-> S
  C -. monitored status only .-> S
  M --> D[Read-only local dashboard]
```

The candidate alternator A0014743JB has ignition excitation, integral regulator, brushes, clockwise rotation, grounded return and J-180 long mounting, per [Prestolite/Leece-Neville](https://www.prestolite-eu.com/Category/A0014743JB). Nominal system rating is 24 V/200 A; at an assumed 28 V charge voltage, theoretical maximum is 5.6 kW DC or 5.15 kW AC with assumed 92% inverter efficiency. These are not verified continuous values. Obtain the speed/output curve, regulator documentation and thermally stabilized output test before specifying drive and duty cycle. The ignition-fed field addresses residual-magnetism dependence but still needs a functional excitation supply.

Keep the donor's existing 12 V engine starting battery distinct from the 24 V proposed buffer bank. Validate charging voltage, battery chemistry, BMS behavior, permissible current and battery disconnect behavior with vendors. Do not series-stack grounded alternators or connect raw alternator output to an incompatible inverter.

The failed Guardian stator is a reported problem, not a confirmed diagnosis. Verify donor condition and exact serial-specific documentation. Its original controller may rely on generator-specific sensing, charging and protection. Never defeat these interlocks to adapt it; the appropriate separately approved controller and transfer equipment must be selected with a qualified installer.

## Preliminary household load budget

| Load | Approximate running W | Approximate starting W |
| --- | ---: | ---: |
| Gas furnace | 800 | 2400 |
| Refrigerator | 200 | 1200 |
| Sump pump | 1000 | 3000 |
| Gas power-vent water heater | 150 | 400 |
| Total | 2150 | 7000 |

These are estimates; verify appliance labels, measured inrush and power factor before sizing. One motor's surge with the remaining loads running can exceed 4 kW. Split-phase 120 V load balance and independent per-leg inverter ratings matter. A single alternator plus compatible battery buffer might cover the essential loads; continuous output, battery fault current and starting surge are not established. A true 10 kW system is a later design target, not the rating of this build.

## Monitoring architecture
- ESP32 is read-only with no relay or control outputs.
- Complementary isolated running/stopped status contacts; both asserted or both released are unknown. The interface must be validated to avoid interpreting a broken conductor as a valid status.
- Separate calibrated DC and AC RMS transducer channels. L1/N and L2/N are measured individually; no inferred line-to-line voltage or frequency.
- Runtime is accumulated only across consecutive observed running samples; gaps >3 s and unknown state not counted. A power loss may lose up to about one minute of active accumulated data during healthy persistence; other gaps or hardware failure can cause larger losses.
- NVS stores runtime and most recent operator-confirmed exercise in different namespaces for demo and monitor. Clock uses network time; no valid time means reminders are unknown. RTC integration is planned.
- Dashboard uses HTTP GET only; local LAN, no cloud, currently no authentication or TLS. Never expose it publicly.
