#pragma once
#include <stdint.h>

#if __has_include("local_config.h")
#include "local_config.h"
#endif
#ifndef GENREADY_WIFI_SSID
#define GENREADY_WIFI_SSID ""
#endif
#ifndef GENREADY_WIFI_PASSWORD
#define GENREADY_WIFI_PASSWORD ""
#endif
#ifndef GENREADY_NTP
#define GENREADY_NTP "pool.ntp.org"
#endif
#ifndef GENREADY_DEMO
#define GENREADY_DEMO 1
#endif
#ifndef GENREADY_CALIBRATED
#define GENREADY_CALIBRATED 0
#endif

#ifndef GENREADY_COMMAND_TOKEN
#define GENREADY_COMMAND_TOKEN ""
#endif

namespace config {
struct Channel {
  uint8_t pin;
  float lowMv, highMv, lowValue, highValue;
};
// EXAMPLE mapping for isolated, conditioned low-voltage transducer output ONLY.
// Replace all four mappings with measured calibration before enabling monitor.
constexpr Channel startBattery{4, 300, 2400, 0, 18};
constexpr Channel bufferBattery{5, 300, 2400, 0, 36};
constexpr Channel acL1{6, 300, 2400, 0, 150};
constexpr Channel acL2{7, 300, 2400, 0, 150};
constexpr uint8_t runContact = 15;
constexpr uint8_t stoppedContact = 16;
constexpr uint32_t exerciseDays = 14;
constexpr uint32_t checkpointMs = 60000;
constexpr uint32_t sampleMs = 1000;
}
