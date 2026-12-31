#pragma once
#if __has_include("local_config.h")
#include "local_config.h"
#endif
#ifndef GENREADY_DISPLAY_SSID
#define GENREADY_DISPLAY_SSID ""
#endif
#ifndef GENREADY_DISPLAY_PASSWORD
#define GENREADY_DISPLAY_PASSWORD ""
#endif
#ifndef GENREADY_DISPLAY_HOST
#define GENREADY_DISPLAY_HOST ""
#endif
#ifndef GENREADY_DISPLAY_PORT
#define GENREADY_DISPLAY_PORT 80
#endif
#ifndef GENREADY_DISPLAY_TOKEN
#define GENREADY_DISPLAY_TOKEN ""
#endif
// ESP32-S3-DevKitC-1 with a separate 240x320 ST7789 SPI TFT module.
// Confirm module pinout, voltage and backlight supply before bench connection.
constexpr int TFT_SCK=12, TFT_MOSI=11, TFT_CS=10, TFT_DC=9, TFT_RST=8;
constexpr int PAGE_BUTTON=15, ACTION_BUTTON=16;
constexpr unsigned long POLL_MS=2000, STALE_MS=6000, ROTATE_MS=10000;
