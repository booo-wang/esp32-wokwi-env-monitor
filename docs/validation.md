# Validation

This project is simulation-first and host-tested. It is not yet physically validated on real ESP32 hardware.

## Host Tests

The host test binary is built with CMake and runs on a normal development machine.

```bash
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Covered behavior:

- valid samples are accepted
- invalid samples are rejected
- filtered values are smoothed correctly
- comfort bands are classified correctly
- repeated sensor errors move the device into `degraded`
- telemetry remains valid JSON-style output when sensor values are invalid

## Firmware Build

The ESP32 firmware is built with PlatformIO:

```bash
platformio run -e esp32dev
```

The build verifies that the Arduino-facing firmware compiles with the selected ESP32 board, framework, and libraries.

## Continuous Integration

GitHub Actions runs two checks:

- `Host unit tests`
- `ESP32 firmware build`

This catches both portable logic regressions and firmware integration failures.

## Wokwi Simulation

The repository includes:

- `diagram.json`: virtual ESP32 circuit
- `wokwi.toml`: firmware and ELF paths for Wokwi

Wokwi can exercise the firmware with virtual GPIO, DHT22 sensor data, I2C OLED display, LED, and serial monitor.

## Not Yet Validated

The following require real hardware:

- sensor timing under real electrical conditions
- I2C wiring and pull-up behavior
- ESP32 boot behavior with attached peripherals
- long-running stability
- actual enclosure or deployment environment
