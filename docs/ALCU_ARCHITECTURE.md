# ALCU Firmware Architecture

**Status:** Architecture baseline  
**Target:** ESP32-WROOM-32  
**Base firmware:** WLED (this repository is a WLED fork)  
**Development branch:** `alcu-dev`

## 1. Project goals

ALCU (Ambient Lighting Control Unit) extends WLED into a two-zone ambient-light controller while preserving the original WLED interface as a fallback and maintenance UI.

The initial hardware target is:

| Zone | LEDs | Purpose |
|---|---:|---|
| TV | 180 WS2812B | Screen-synchronised ambient lighting |
| Ceiling | 300 WS2812B | Independent effects and adaptive room lighting |
| Total | 480 | Two independent outputs from one ESP32 |

The ESP32 must retain useful local lighting control when the Raspberry Pi or network coordinator is unavailable.

## 2. Locked architecture decisions

- **Firmware strategy:** Custom WLED fork.
- **WLED interface:** Preserve the original WLED UI for fallback and administration.
- **ALCU client communication:** Custom ALCU API; do not repurpose or break the WLED JSON API.
- **Settings storage:** Hybrid. ESP32 stores operational state and recovery-critical settings locally; the Raspberry Pi stores backups and broader scene/automation data.
- **Audio input:** Support both a future local microphone input and network-delivered audio data. Audio hardware is not assumed to be installed in V1.
- **Network for V1:** Wi-Fi only on the ESP32. Ethernet hardware is deferred.
- **Coordinator:** Raspberry Pi runs HyperHDR and higher-level coordination. The ESP32 remains capable of standalone lighting operation.
- **TV zone:** Receives realtime screen-colour data from HyperHDR.
- **Ceiling zone:** Can run independent effects or an ALCU Adaptive mode derived from TV-zone colour information. It must not simply mirror the TV strip by default.
- **Peripheral roles:** ESP8266 is reserved for IR CORE/peripheral duties; Arduino Uno is reserved for sensors and auxiliary functions.

## 3. Logical firmware layers

1. **WLED compatibility layer** — retain WLED's existing UI, settings behaviour, effect engine and supported integrations wherever practical.
2. **ALCU API layer** — custom versioned HTTP/JSON API for commands and state; WebSocket for live state/events.
3. **ALCU control layer** — zone state, mode arbitration, scenes, colour controls, adaptive behaviour and automation hooks.
4. **Realtime input layer** — receive HyperHDR LED data using a supported WLED-compatible realtime protocol (DDP is the initial candidate); arbitrate realtime input against normal effects.
5. **Audio layer** — common interface for local microphone processing and network audio input.
6. **Hardware/output layer** — two independently configured LED outputs, with board-specific GPIO and LED-driver configuration.

This is a target architecture, not a claim that these modules are already implemented.

## 4. Zone model

Each zone must have independent:

- LED count and output configuration
- Power/brightness limit
- On/off state
- Colour and palette
- Effect, speed and intensity
- Transition settings
- Current operating mode

Initial logical zone identifiers:

- `tv`
- `ceiling`

The TV zone should yield to valid HyperHDR realtime frames while realtime mode is active. When realtime input stops or times out, the firmware must follow a defined fallback policy rather than leaving stale frames indefinitely.

The ceiling zone must have its own mode arbitration. Adaptive mode may consume TV colour samples but must render independently and must not block TV realtime output.

## 5. Proposed ALCU API namespace

The following routes are a design contract for the ALCU client. They are not existing WLED endpoints and are not implemented yet.

- `/api/v1/system/status`
- `/api/v1/system/information`
- `/api/v1/zones`
- `/api/v1/zones/{zone}/state`
- `/api/v1/zones/{zone}/brightness`
- `/api/v1/zones/{zone}/colour`
- `/api/v1/zones/{zone}/effect`
- `/api/v1/effects`
- `/api/v1/scenes`
- `/api/v1/audio/status`
- `/api/v1/audio/configuration`

Use HTTP/JSON for commands and snapshots. Use WebSocket for state changes, telemetry and notifications. Keep the existing WLED JSON API available for WLED UI compatibility.

## 6. Settings and synchronisation

**ESP32 local authority:** immediate zone state, active mode, LED/output configuration, essential presets, Wi-Fi configuration and safe recovery defaults.

**Raspberry Pi archive/coordinator:** full backups, scene library, automation definitions, device profiles and historical system information.

When the Pi reconnects, synchronisation must be version-aware. It must not blindly overwrite the ESP32's current operational state with stale data.

## 7. Safety and reliability requirements

- Validate all API input, zone identifiers, LED counts and effect parameters.
- Start with a conservative brightness after reboot until configuration is loaded.
- Provide watchdog/recovery behaviour and network reconnection.
- Define explicit priority and timeout rules between realtime streams, audio modes and normal effects.
- Treat software brightness/current limits as supplementary safeguards only; they do not replace correctly rated power supplies, wiring, connectors, distribution and physical overcurrent protection.
- Do not enable high-current LED operation until the power distribution and protection design has been independently checked.
- Preserve WLED attribution, licence notices and applicable EUPL-1.2 obligations for modified WLED components.

## 8. Implementation sequence

1. Pin and document the exact WLED upstream baseline; keep upstream changes distinguishable from ALCU changes.
2. Reproduce an unmodified ESP32-WROOM-32 build before changing firmware behaviour.
3. Confirm two-output support, GPIO/RMT allocation, memory use and performance for the classic ESP32.
4. Implement and test independent TV and ceiling zone state.
5. Add the custom ALCU API and WebSocket events without breaking WLED compatibility.
6. Integrate and test HyperHDR realtime input for the TV zone.
7. Add independent Adaptive ceiling rendering and mode arbitration.
8. Add network audio, then local microphone input when suitable hardware is available.
9. Integrate Pi-side backups, scenes and automation.
10. Run reboot, offline, stream-timeout, recovery and long-duration tests.

## 9. Explicit non-goals for the first baseline

- No Ethernet module in V1.
- No assumption that every WLED effect is appropriate for a 1D strip or both zones.
- No assumption that the current 5 V LED supply can power all 480 LEDs at full output.
- No IR transmitter circuit or high-current power wiring changes in this firmware architecture commit.
