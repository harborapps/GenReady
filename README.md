# GenReady

**Ready before you need it.**

An open-source, local-first ESP32 standby generator monitor for real-time diagnostics, battery condition trends, generator runtime, and preventative maintenance.

> **v0.2.0 — development/bench prototype.** GenReady does not start or stop a real engine, operate a fuel valve, control excitation, switch mains power, or replace an independent safety controller. Do not use this prototype for unattended operation or direct connections to generator, battery, or utility circuits.

## Companion devices

| Interface | Hardware | Status |
| --- | --- | --- |
| GenReady Monitor | Browser | Local web dashboard |
| [GenReady Connect](mobile/README.md) | Android/iOS phone | Flutter app; Android APK build in CI |
| [GenReady Station](display/README.md) | ESP32-S3 + ST7789 TFT | Desk, fridge or wall display firmware |

Both companions retrieve the same telemetry directly from the genset ESP32. Authenticated, explicitly confirmed start/stop/exercise requests work **only on demo firmware** after its simulator prechecks. Live control remains locked; see [local control protocol and commissioning gates](docs/local-control.md). No cloud runtime server is required.

## Current features

- ESP32-S3 Arduino firmware with a clearly labeled simulation mode and a separately enabled, calibrated sensor mode.
- Responsive read-only dashboard and JSON API, served locally by the ESP32; no cloud account required.
- Observed engine status and persistent accumulated runtime (not historical engine hours).
- Separate starting-battery and buffer-bank voltage, observed minimum and in-session trend; independent AC L1/L2 voltage inputs.
- 14-day exercise reminders and explicitly operator-confirmed exercise records. Unknown time or missing measurements are not reported as healthy.
- Native unit tests, dashboard JavaScript syntax check and CI definition for both firmware builds.
- Standby architecture, preliminary BOM, commissioning checklist and roadmap.

## Start here

**Preview without hardware:** run `python3 scripts/demo_server.py` and visit `http://127.0.0.1:8080` on the same computer. The simulated engine alternates between stopped/running each minute. The preview stores nothing and is explicitly labeled simulation.

1. Read [SAFETY.md](SAFETY.md) before connecting hardware.
2. Install [PlatformIO](https://platformio.org/install) and use an ESP32-S3-DevKitC-1.
3. Copy `include/local_config.example.h` to `include/local_config.h`; optionally enter the Wi-Fi network and password locally. This file is ignored by Git. Never commit credentials.
4. Build and flash **the simulation environment**:
   ```sh
   pio run -e esp32s3-demo
   pio run -e esp32s3-demo -t upload
   pio device monitor -b 115200
   ```
5. If Wi-Fi is configured, open the IP address printed to the serial monitor in a browser on the same trusted LAN. Otherwise use USB serial and type `status` followed by newline.
6. Run host-side tests with `bash scripts/test.sh` (C++ compiler, Python 3 and optional Node.js).
7. Only after professional interface selection and bench calibration, see [hardware/README.md](hardware/README.md) for the monitor environment.

The dashboard's **simulation** label is intentional. The monitor build defaults to uncalibrated; it does not invent hardware data.

## Planned controller configurations

GenReady will support **Retrofit** (existing compatible genset controller retained) and **Standalone** (purpose-built sequencer, no factory/general-purpose controller). See [Standalone architecture proposal](docs/standalone-controller.md). Both require independent protective functions and compatible listed transfer equipment; live commands remain locked.

## Reference architecture

The first candidate system is a Generac Guardian 005242-0 engine/enclosure reused with a Prestolite/Leece-Neville A0014743JB ignition-excited 24 V/200 A alternator, a suitably protected 24 V battery/inverter system and a compatible listed transfer/standby controller. It is a **proposed**, not commissioned, conversion. Other generator heads can be monitored through equivalent isolated interfaces.

| Module | Role |
| --- | --- |
| GenReady Core | Observation, runtime persistence and exercise reminder |
| GenReady Monitor | Local dashboard and telemetry API |
| GenReady Health | Battery voltage/condition trends; actual health estimates planned |
| GenReady AutoTest | Exercise tracking now, approved controller integration planned |

- [Architecture and reference build](docs/architecture.md)
- [Hardware and calibration](hardware/README.md)
- [Bill of materials](hardware/bom.csv)
- [Commissioning and test plan](docs/commissioning.md)
- [Telemetry API](docs/api.md)
- [Local command protocol](docs/local-control.md)
- [Development roadmap](ROADMAP.md)
- [Security](SECURITY.md)

GPL-3.0 license. Contributions are welcome, especially validated sensor drivers and hardware-in-the-loop tests. See [CONTRIBUTING.md](CONTRIBUTING.md).
