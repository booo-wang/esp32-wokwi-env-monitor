#pragma once

#include <cstdint>

struct EnvSample {
  float temperature_c = 0.0f;
  float humidity_pct = 0.0f;
  std::uint32_t uptime_ms = 0;
  bool valid = false;
};

constexpr float kMinTemperatureC = -40.0f;
constexpr float kMaxTemperatureC = 85.0f;
constexpr float kMinHumidityPct = 0.0f;
constexpr float kMaxHumidityPct = 100.0f;
