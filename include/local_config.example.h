#pragma once
// Copy to local_config.h (ignored by Git) and edit.
// Leave blank to run standalone over USB serial.
#define GENREADY_WIFI_SSID ""
#define GENREADY_WIFI_PASSWORD ""
#define GENREADY_NTP "pool.ntp.org"
// Enable only AFTER selecting and calibrating isolated transducers
// and verifying the run/stop contact interface on a low-voltage bench.
// #define GENREADY_CALIBRATED 1

// Optional simulation-only command token; use 32–96 random URL-safe characters.
// Never commit a real token. Blank disables commands.
#define GENREADY_COMMAND_TOKEN ""
