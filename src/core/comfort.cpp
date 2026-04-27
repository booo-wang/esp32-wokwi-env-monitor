#include "comfort.h"

#include <cmath>

#include "filter.h"

ComfortBand classifyComfort(const EnvSample& sample) {
  if (!isValidEnvironmentalSample(sample)) {
    return ComfortBand::SensorFault;
  }

  if (sample.temperature_c < 18.0f) {
    return ComfortBand::Cold;
  }

  if (sample.temperature_c > 30.0f) {
    return ComfortBand::Hot;
  }

  if (sample.humidity_pct < 35.0f) {
    return ComfortBand::Dry;
  }

  if (sample.humidity_pct > 70.0f) {
    return ComfortBand::Humid;
  }

  return ComfortBand::Comfortable;
}

const char* comfortBandToString(ComfortBand band) {
  switch (band) {
    case ComfortBand::SensorFault:
      return "sensor_fault";
    case ComfortBand::Cold:
      return "cold";
    case ComfortBand::Dry:
      return "dry";
    case ComfortBand::Comfortable:
      return "comfortable";
    case ComfortBand::Humid:
      return "humid";
    case ComfortBand::Hot:
      return "hot";
  }

  return "unknown";
}

float estimateDewPointC(float temperature_c, float humidity_pct) {
  if (!std::isfinite(temperature_c) || !std::isfinite(humidity_pct) ||
      humidity_pct <= 0.0f || humidity_pct > 100.0f ||
      temperature_c < kMinTemperatureC || temperature_c > kMaxTemperatureC) {
    return NAN;
  }

  constexpr float a = 17.62f;
  constexpr float b = 243.12f;
  const float gamma = std::log(humidity_pct / 100.0f) + (a * temperature_c) / (b + temperature_c);
  return (b * gamma) / (a - gamma);
}
