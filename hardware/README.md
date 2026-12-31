# Hardware starting point

Only the ESP32 development board and USB cable are necessary for simulation. All other components are proposed pending component-specific selection, installation review and calibration. See [SAFETY](../SAFETY.md).

## Low-voltage bench interface (ESP32-S3 DevKitC-1)
| ESP32 pin | Proposed input |
| --- | --- |
| GPIO4 / ADC1 | Conditioned, isolated starter battery measurement |
| GPIO5 / ADC1 | Conditioned, isolated buffer bank measurement |
| GPIO6 / ADC1 | Isolated AC RMS transducer L1-N measurement |
| GPIO7 / ADC1 | Isolated AC RMS transducer L2-N measurement |
| GPIO15 | Isolated run dry-contact status, active low |
| GPIO16 | Isolated stopped dry-contact status, active low |

The example mapping in config.h uses **300–2400 mV** input for each channel, not raw source voltage. This is a hypothetical conditioned transducer signal for a safe bench source, not a recommendation for connecting to live equipment. Choose devices with the correct measurement, installation category, insulation and environmental ratings. An engineer should design input conditioning, line-fault detection and surge/ESD protection; the example cannot substitute for that design. Some faults can still look like a valid reading.

Check the exact board pinout and [Espressif ADC documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html) and [hardware design guidance](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html). In particular, implement required ADC pin startup sequencing. Use only a current-limited, isolated, low-voltage bench source until professionally reviewed.

## Calibration
1. Leave `GENREADY_CALIBRATED` disabled until the isolated interfaces have been verified.
2. Select each source/output range; verify all output extremes and startup/transient behavior against the ESP32 electrical limits.
3. With low-voltage test signal only, check two or more reference points and adjust each Channel's low/high mV and corresponding engineering values in include/config.h.
4. Verify sensor disconnect and out-of-range handling and both status-contact fault combinations.
5. In ignored local_config.h, set `GENREADY_CALIBRATED 1` only after configuration and test. Build/flash `pio run -e esp32s3-monitor -t upload`.
6. Compare measured values against independent calibrated instruments when installed by qualified personnel. Never use these readings for safety decisions.

## Future sensor modules
An isolated Modbus AC power meter (voltage, watts, Hz and current), rated precision isolated Hall DC current transducers or engineered shunts for both banks, isolated RPM/status interface, oil pressure and temperature sensors, DS3231 RTC, external FRAM/log storage. Validate requirements and isolation before developing schematics. No high-current PCB or fuel/transfer control circuit is supplied.
