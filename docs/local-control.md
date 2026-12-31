# Local companion command protocol

## Runtime architecture
```mermaid
flowchart LR
  P[GenReady Connect phone] <-->|Local Wi-Fi HTTP| G[GenReady Core ESP32]
  D[GenReady Station indoor display] <-->|Local Wi-Fi HTTP| G
  W[Browser monitor] <-->|Local Wi-Fi GET| G
  G -. Future approved request interface .-> C[Independent standby controller]
  C --> E[Engine and transfer protection]
```
The Core ESP32 is the local host. No hosted service or cloud account is required. Normal operation never relies on phone or Station availability. API reads are unauthenticated on a trusted, restricted LAN. The prototype command token provides application-level access control, **not encryption or network authentication**; HTTP can be observed or spoofed by an attacker on the LAN. Do not expose this to the Internet or use it on a shared wireless network. No real actuator is present.

## Implemented in v0.2
- `GET /api/status` for telemetry and command availability.
- `POST /api/command` with JSON `{"action":"start"}`, `{"action":"stop"}`, or `{"action":"exercise"}` and header `Authorization: Bearer <token>`.
- Only the demo ESP32 accepts requests, after `GENREADY_COMMAND_TOKEN` is set in ignored `include/local_config.h` to a random 32–96 character URL-safe token. Blank disables commands. Generate a token locally, e.g. `python3 -c "import secrets; print(secrets.token_urlsafe(32))"`. Never share it publicly.
- Precheck is performed by the genset, not trusted from companions: simulation mode, token configured/correct, valid action, fresh known engine status, stopped before start/exercise, persistent store available, and illustrative battery checks. Stop requires observed simulated running status. Simulated voltage limits are fixtures only and must not be used as equipment thresholds.
- "Start" overrides the repeating demo and runs the simulated engine; "Stop" stops it; "Exercise" runs for 30 simulated seconds and stops. No automatic maintenance confirmation is made. Responses explicitly say `simulated_start`, `simulated_stop`, or `simulated_exercise`.
- 400 malformed, 401 unauthorized, 403 disabled/live locked, 409 precheck rejected, 200 accepted simulation. A client timeout is an unknown outcome, not a failure confirmation; never auto retry. Clients require local explicit confirmation.
- The companion display and phone have read-only/live-locked behavior when connected to a monitor build. Live control cannot be enabled merely by setting a token.

## Gate for any future LIVE request interface
The exact standby controller, its documented approved remote start/stop/exercise input and status interface, OEM procedures, mechanical and electrical commissioning, and professional assessment must be known. A separately commissioned controller must own the complete startup/transfer/shutdown sequence, protect against unexpected starts, validate all permissives, and report observed states. It must remain safe when GenReady or its network is offline. A controller-issued start request is not a command to energize a starter directly.

A future implementation must independently verify local AUTO/REMOTE mode; physical service lockout absent; maintenance, emergency stop and independent safety controller fault status; valid and fresh battery/engine conditions appropriate to the actual equipment; control readiness and feedback; utility/transfer state and protection; accepted command identity, time limits and deduplication. Missing/stale/contradictory inputs must reject a request. Approach safe transfer and stop behavior only via the compatible independent controller; no forced transfer, disabling protections, raw GPIO fuel, ignition, starter or breaker outputs, or remotely clearing safety lockouts. Add authenticated encrypted transport, commissioning authorization and audit records before any real command transport. Exact permissives must come from the actual equipment's documentation and qualified design review.

## Standalone option (proposal only)
A clean-sheet generator can use a purpose-built GenReady Engine sequencing module instead of a factory/general-purpose controller. It must be independently commissioned and operate under independent protective hardware; the network-facing Core ESP32 remains supervisory. See [Standalone requirements and validation gates](standalone-controller.md). This does not change the current locked live-control boundary.
