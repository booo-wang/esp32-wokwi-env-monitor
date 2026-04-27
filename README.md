# ESP32 Wokwi Environment Monitor

[![CI](https://github.com/booo-wang/esp32-wokwi-env-monitor/actions/workflows/ci.yml/badge.svg)](https://github.com/booo-wang/esp32-wokwi-env-monitor/actions/workflows/ci.yml)

An ESP32 environment monitor firmware project designed for simulation-first embedded practice. It reads a DHT22 temperature/humidity sensor, smooths the signal, classifies the comfort band, renders status on an SSD1306 OLED, and prints structured JSON telemetry over serial.

This project is intentionally built so the core firmware logic can be tested without physical hardware.

## Validation Status

- [x] Host-side C++ unit tests for filtering, comfort classification, state transitions, and JSON telemetry
- [x] GitHub Actions workflow for host tests
- [x] GitHub Actions workflow for ESP32 firmware build
- [x] Wokwi simulation files (`diagram.json`, `wokwi.toml`)
- [ ] Physical ESP32 hardware validation

## Features

- ESP32 + Arduino framework firmware
- DHT22 temperature/humidity sampling
- Exponential moving average filter
- Comfort classification: `cold`, `dry`, `comfortable`, `humid`, `hot`, `sensor_fault`
- Degraded state after repeated invalid sensor readings
- SSD1306 OLED status display
- LED status indicator
- Reset button with debounce
- JSON Lines serial telemetry
- Pure C++ core modules covered by local tests

## Repository Layout

```text
.
├── .github/workflows/ci.yml
├── docs/
│   ├── architecture.md
│   ├── validation.md
│   └── wiring.md
├── examples/
│   └── serial_log.jsonl
├── include/
├── src/
│   ├── core/
│   └── main.cpp
├── test/host/
├── CMakeLists.txt
├── diagram.json
├── platformio.ini
└── wokwi.toml
```

## Quick Start

Run host-side tests:

```bash
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Build ESP32 firmware:

```bash
python -m pip install --upgrade platformio
platformio run -e esp32dev
```

Open a serial monitor on real hardware:

```bash
platformio device monitor -b 115200
```

## Wokwi Simulation

1. Build the firmware with PlatformIO:

   ```bash
   platformio run -e esp32dev
   ```

2. Open the project with the Wokwi VS Code extension or import the repository into Wokwi.
3. Wokwi uses `diagram.json` for the virtual circuit and `wokwi.toml` for the firmware/ELF paths.

Virtual components:

- ESP32 DevKitC V4
- DHT22 sensor on GPIO 15
- SSD1306 OLED on I2C GPIO 21/22
- Status LED on GPIO 2
- Reset button on GPIO 13

## Example Serial Output

```json
{"event":"boot","firmware":"0.1.0"}
{"uptime_ms":2000,"state":"measuring","sensor_ok":true,"sample_count":1,"error_count":0,"raw":{"temperature_c":24.50,"humidity_pct":55.00},"filtered":{"temperature_c":24.50,"humidity_pct":55.00},"comfort":"comfortable","dew_point_c":14.86}
```

## Design Notes

The firmware is split into two layers:

- `src/main.cpp`: hardware-facing Arduino code
- `src/core/*`: portable C++ logic that can run in desktop tests

That separation makes it possible to verify important embedded behavior before physical hardware is available.

## Honest Limitations

This repository does not claim physical hardware validation yet. The following still require a real ESP32 setup:

- DHT22 timing reliability on real wiring
- OLED power and I2C signal integrity
- GPIO electrical behavior
- Long-running thermal and humidity drift
- Enclosure or deployment behavior

See [Validation](docs/validation.md) for the current test strategy.
