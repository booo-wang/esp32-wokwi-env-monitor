# Architecture

The project keeps hardware access separate from the logic that should be testable on a normal computer.

## Layers

```text
Arduino runtime
  |
  |-- src/main.cpp
  |     - samples DHT22
  |     - updates OLED and LED
  |     - handles reset button
  |     - prints JSON telemetry
  |
  |-- src/core
        - validates sensor samples
        - filters noisy readings
        - classifies comfort band
        - tracks device state
        - formats telemetry JSON
```

## Core Modules

`filter`

Validates temperature/humidity readings and applies an exponential moving average. Invalid samples are rejected without overwriting the last good filtered value.

`comfort`

Classifies the filtered reading into a simple comfort band and estimates dew point using the Magnus approximation.

`device_state`

Tracks the monitor state. The device enters `degraded` after repeated invalid sensor readings and returns to `measuring` after a good sample.

`telemetry`

Formats a compact JSON object for serial logging. Invalid numeric fields are emitted as `null`, keeping the output valid JSON.

## Why This Shape

Embedded projects often become hard to test because all behavior is tied directly to device APIs. This repository uses a small hardware boundary so state machines, data validation, and formatting can be tested before hardware is available.
