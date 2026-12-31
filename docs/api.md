# HTTP / serial telemetry API v0.2

GET /api/status returns JSON; GET / serves the local dashboard. Simulation-only authenticated POST /api/command; live commands locked. USB serial `status` prints the same JSON. All voltages are V, unavailable measurements null, epochs UTC seconds (0 unavailable/not recorded).

| Field | Meaning |
|---|---|
| version, source | Firmware version; simulation/monitor |
| calibrated | Physical inputs explicitly enabled |
| boot_id | Volatile random session identifier |
| engine | running/stopped/unknown |
| runtime_seconds | Observed lifetime runtime (not true engine historical hours) |
| starter_v, buffer_v | Measured or simulated separate DC banks |
| l1_v, l2_v | Individual RMS L-N voltage channels |
| starter_min_v, buffer_min_v | Minimum observed since current boot, not cranking-specific |
| clock_epoch | Current valid clock or 0 |
| last_exercise_epoch | Last operator-confirmed run |
| exercise_days | Reminder interval |
| exercise_status | due/scheduled/clock_unknown |
| storage_ok | Most recent persistence operation result |
| observed_run | Completed run observed; eligible for operator review |
| command_mode | simulation/locked |
| commands_enabled | Token-configured demo accepts requests |
| start_precheck | Current start gate summary; not approval for real equipment |
| last_command | Last accepted simulated request or none |

The dashboard polls every 2 seconds and clears displayed readings on request failure. Trend samples are transient in the browser, not a persistent data logger. The latest input sample is at most roughly one second old in the normal loop; this monitor does not implement deterministic sampling. The serial command `record-exercise` changes only local maintenance records and never drives outputs.

See [local command protocol](local-control.md) for the POST request, response codes and safety boundary.
