# GenReady Standalone — initial architecture proposal

Status: design requirements only. The current code remains a monitor and demonstration system. There is no live engine, fuel, starter, excitation, governor or transfer-switch actuation. No profile setting can enable it. This is not a wiring schematic, equipment listing or certified safety design.

## Two supported configurations

| Configuration | Responsibilities |
|---|---|
| **Retrofit** | GenReady Core provides monitoring, local UI/API, maintenance, scheduling and authenticated requests to an existing compatible, independently commissioned genset controller. |
| **Standalone** | A purpose-built GenReady Engine module would implement ordinary engine sequencing for a clean-sheet genset; a separate GenReady Core ESP32 handles Wi-Fi, local commands, logs, scheduling and telemetry. An independent protective system and listed transfer equipment remain required. |

The Standalone configuration eliminates the need to buy a separate *general-purpose* genset-control module, not the need for an independently designed and validated safety architecture. The engine module and network module may occupy a common enclosure or reviewed carrier but must have appropriate separation, independent power/reset supervision and defined failure behavior. The network processor, phone, indoor display and Internet must never be dependencies for protection or routine recovery. The original factory controller should remain on a retrofit until its complete functions and protections are identified and a qualified redesign is commissioned.

```mermaid
flowchart TD
  P[Phone / Station / browser] <-->|Local telemetry and requests| CORE[GenReady Core ESP32]
  CORE <-->|Reviewed request and feedback interface| ENGINE[GenReady Engine supervisory controller]
  S[Isolated machine status and measurements] --> ENGINE
  SAFETY[Independent protective system and physical lockout] --> ENGINE
  SAFETY --> PLANT[Engine and generating equipment]
  ENGINE --> PLANT
  ENGINE <-->|Status and permitted requests only| ATS[Compatible listed automatic transfer equipment]
  ATS --> LOAD[Building loads]
```

The independent protective system must retain authority even if either processor, shared bus, firmware or network is unresponsive. Assume a software fault, stuck output, failed sensor, loss of supply, brownout during cranking and unexpected reboot are possible. Use reviewed, appropriately rated protections and interfaces; do not substitute an ESP32 pin, hobby relay, software check or watchdog for protective hardware. No automatic or remote release of a service lockout or safety shutdown.

## Functional requirements

- **Local operations:** physical OFF/service lockout, AUTO and manual request handling; authorization and explicit confirmation of companion commands; persistent audit log; RTC-assisted biweekly exercise schedule, with no dependency on external network time or a phone.
- **Monitoring:** independent starting and buffer battery observations, charge current/SOC estimates appropriate to chemistry, engine RPM and running status, temperature, oil status, alternator and inverter condition, output voltage/frequency/current, energy, utility availability and transfer position. Treat missing, stale or conflicting readings as unknown, not safe.
- **Ordinary sequence supervision:** model standby, request/precheck, starting, stabilizing, available, loaded, unload/cooldown, stopped and fault/lockout states. These are simulation requirements, not a live startup recipe. The specific timeouts, permissible operating conditions and recovery decisions require engine/controller manuals, measurements and professional review. An acknowledged request is not a confirmed start.
- **Exercise:** distinguish manual exercise, scheduled exercise and real outage. Record independently observed results, not just successful command transport. Do not report a run as a successful maintenance exercise without the required evidence.
- **Supply:** maintain independent starting battery and approved charging arrangement; protect the separate DC buffer architecture if fitted. Characterize cranking brownout, alternator transients, inverter/BMS faults and electrical noise before final design.
- **Transfer:** use separately listed, inherently interlocked transfer equipment sized and installed by qualified personnel. The controller may receive status and request permitted operations through an approved interface; never implement utility isolation by software or general-purpose relays.
- **Offline behavior:** normal control and protection remain functional without Internet or companions. Loss of a communications path cannot initiate an arbitrary start, stop, transfer or reset. Define a safe response to processor reboot and to communications loss with the plant in each state, including when serving connected loads. Do not blindly replay a lost request or automatically clear a protective trip.

## Modular electrical generation profiles

1. **DC alternator + inverter:** candidate Leece-Neville A0014743JB 24 V nominal alternator, separately protected buffer bank and suitable inverter. The inverter supplies its own regulated AC voltage/frequency; the engine controller monitors charging and engine operation. An independently validated battery protection and inverter architecture is required.
2. **Direct AC generator head:** compatible synchronous head and approved voltage regulator/excitation system; the speed governor and electrical output quality must be managed by appropriate independent controls. Different engine and excitation types require separate validated profiles.

Do not infer continuous power or compatibility from nameplate ratings alone. The engine's available continuous shaft output and head thermal limits must be measured; verify motor starting surge capability and both AC leg ratings. Fuel piping, ventilation, exhaust/CO safety, moving equipment guarding, grounding/bonding, code compliance and transfer installation must be evaluated for the whole genset.

## Design and validation milestones

| Stage | Deliverable and acceptance boundary |
|---|---|
| S0 | Requirements, engine profile and independent safety/transfer design review; no actuators |
| S1 | Deterministic state-machine simulation; fault injection, stale/invalid sensors, loss of communications, reboot and duplicate request tests; no physical actuation |
| S2 | Proposed supervised low-voltage control electronics, interface review and bench test using dummy loads only; temperature/transient/EMC and brownout testing |
| S3 | Equipment-specific professional mechanical, electrical and combustion review; select protective hardware, establish acceptance criteria, validate local service lockout |
| S4 | Qualified supervised commissioning and independent validation of safety functions on specific equipment; live control stays disabled until the requirements are satisfied |
| S5 | Validated release for documented equipment profile, maintenance procedures and limitations; no claim of regulatory or safety certification |

## References
- [Deep Sea Electronics DSE7320 MKII functions](https://www.deepseaelectronics.com/genset/auto-mains-utility-failure-control-modules/dse7320-mkii)
- [Generac ATS guidance](https://support.generac.com/s/article/Do-I-need-an-automatic-transfer-switch-to-be-installed-with-my-home-standby-generator)
- [Existing GenReady safety boundary](../SAFETY.md)
