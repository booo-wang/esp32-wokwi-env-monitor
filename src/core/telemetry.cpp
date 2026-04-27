#include "telemetry.h"

#include <cmath>
#include <cstdio>

namespace {

void formatFloatOrNull(char* buffer, std::size_t length, float value, bool valid) {
  if (length == 0) {
    return;
  }

  if (valid && std::isfinite(value)) {
    std::snprintf(buffer, length, "%.2f", value);
  } else {
    std::snprintf(buffer, length, "null");
  }
}

const char* boolToJson(bool value) {
  return value ? "true" : "false";
}

}  // namespace

std::size_t formatTelemetryJson(char* buffer, std::size_t length, const TelemetryFrame& frame) {
  if (length == 0) {
    return 0;
  }

  char raw_temperature[16]{};
  char raw_humidity[16]{};
  char filtered_temperature[16]{};
  char filtered_humidity[16]{};
  char dew_point[16]{};

  formatFloatOrNull(raw_temperature, sizeof(raw_temperature), frame.raw.temperature_c, frame.raw.valid);
  formatFloatOrNull(raw_humidity, sizeof(raw_humidity), frame.raw.humidity_pct, frame.raw.valid);
  formatFloatOrNull(
      filtered_temperature, sizeof(filtered_temperature), frame.filtered.temperature_c, frame.filtered.valid);
  formatFloatOrNull(filtered_humidity, sizeof(filtered_humidity), frame.filtered.humidity_pct, frame.filtered.valid);
  formatFloatOrNull(
      dew_point,
      sizeof(dew_point),
      estimateDewPointC(frame.filtered.temperature_c, frame.filtered.humidity_pct),
      frame.filtered.valid);

  const int written = std::snprintf(
      buffer,
      length,
      "{\"uptime_ms\":%lu,\"state\":\"%s\",\"sensor_ok\":%s,"
      "\"sample_count\":%lu,\"error_count\":%lu,"
      "\"raw\":{\"temperature_c\":%s,\"humidity_pct\":%s},"
      "\"filtered\":{\"temperature_c\":%s,\"humidity_pct\":%s},"
      "\"comfort\":\"%s\",\"dew_point_c\":%s}",
      static_cast<unsigned long>(frame.raw.uptime_ms),
      monitorStateToString(frame.state),
      boolToJson(frame.raw.valid),
      static_cast<unsigned long>(frame.sample_count),
      static_cast<unsigned long>(frame.error_count),
      raw_temperature,
      raw_humidity,
      filtered_temperature,
      filtered_humidity,
      comfortBandToString(frame.comfort),
      dew_point);

  if (written < 0) {
    buffer[0] = '\0';
    return 0;
  }

  return static_cast<std::size_t>(written);
}
