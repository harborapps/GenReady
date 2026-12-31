# GenReady Station — indoor display

A separate ESP32-S3 Wi-Fi client with a 240 × 320 portrait ST7789 color display and two momentary buttons. It does not need generator wiring or sensors. All 21 current telemetry points (including command metadata) are shown across six display pages.

## Reference parts
- ESP32-S3-DevKitC-1
- Separate 2.4–2.8-inch 240 × 320 SPI ST7789 TFT breakout, 3.3 V-compatible logic
- Two normally open momentary pushbuttons
- Enclosed USB 5 V power supply and cable, appropriate for the board
- Nonconductive desktop/wall enclosure; optional removable magnetic backing or adhesive mounting

Verify the exact display module's power, pinout and backlight current requirements; use an approved supply and appropriate driver where required. These pins are for a **separate indoor low-voltage board** and never connect to the genset. No battery charging circuit or mains connection is designed.

| ESP32-S3 GPIO | Signal |
| --- | --- |
| 12 | TFT SPI clock |
| 11 | TFT MOSI |
| 10 | TFT CS |
| 9 | TFT DC |
| 8 | TFT reset |
| 15 | PAGE button (to GND, internal pull-up) |
| 16 | ACTION button (to GND, internal pull-up) |

Configure orientation/module as required; the reference module uses Adafruit ST7789 Arduino library. Backlight and module supply must follow the module datasheet; do not power a backlight from an arbitrary GPIO. A common signal ground is required on the low-voltage bench setup.

## Build and setup
```sh
cp display/include/local_config.example.h display/include/local_config.h
# Edit private Wi-Fi credentials, IPv4, optional port and simulation token.
pio run -d display
pio run -d display -t upload
```
The local config is ignored by Git. The token is compiled into the local firmware and can be extracted by someone with device access. Do not share compiled firmware with private credentials; never reuse an account password as a token. The public CI artifact has no credentials, so it is an unconfigured bench build.

- PAGE cycles Overview → Batteries → AC → Exercise → Diagnostics → Commands.
- ACTION toggles auto-rotation on telemetry pages, or selects Start/Stop/Exercise on Commands with a short press. Hold ACTION for 2 seconds to confirm the selected request. A fresh, compatible demo status and token are required. The device must see a release before another long press; no auto retry.
- Auto rotation cycles only telemetry pages (not Commands) every 10 seconds.
- Offline/missing readings are explicitly unavailable. The display is not a life-safety or flood-warning alarm.
- The unit uses Wi-Fi only; no cloud and no additional server.

## Mounting concept
Use a vented nonconductive enclosure with captive board mounts and strain relief, accessible USB port, front screen window and buttons. For a desk choose a removable kickstand; for walls use a screw/keyhole or removable adhesive mount; for suitable magnetic surfaces use magnets secured in a covered rear plate. Secure the cable and verify retention, heat, and clearances. Do not put an unsealed display in a wet area or near the outdoor generator. See the [parametric OpenSCAD enclosure study](mechanical/README.md) for the housing, magnetic/wall rear cover and desk cradle. Dimensions depend on actual TFT breakout and board revision; physical fit is not yet validated.

## Firmware limitations
The display firmware is a starter reference design, not a finished commercial device. Exact display module and button wiring need bench validation, and mounting hardware must be measured. Every current API field is represented; future sensor keys require new display rows/pages. The app's raw data panel automatically exposes additional keys.
