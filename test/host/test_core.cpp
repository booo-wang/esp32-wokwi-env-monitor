#include <cassert>
#include <cstring>
#include <iostream>

#include "comfort.h"
#include "device_state.h"
#include "filter.h"
#include "telemetry.h"

namespace {

void test_filter_accepts_and_smooths_valid_samples() {
  EnvironmentalFilter filter(0.5f);

  assert(filter.update(EnvSample{20.0f, 40.0f, 1000, true}));
  assert(filter.ready());
  assert(filter.value().temperature_c == 20.0f);
  assert(filter.value().humidity_pct == 40.0f);

  assert(filter.update(EnvSample{24.0f, 60.0f, 2000, true}));
  assert(filter.value().temperature_c == 22.0f);
  assert(filter.value().humidity_pct == 50.0f);
  assert(filter.acceptedSamples() == 2);
}

void test_filter_rejects_bad_samples_without_overwriting_last_value() {
  EnvironmentalFilter filter(0.5f);

  assert(filter.update(EnvSample{23.0f, 45.0f, 1000, true}));
  assert(!filter.update(EnvSample{23.0f, 125.0f, 2000, true}));
  assert(filter.value().temperature_c == 23.0f);
  assert(filter.value().humidity_pct == 45.0f);
  assert(filter.acceptedSamples() == 1);
}

void test_comfort_classification() {
  assert(classifyComfort(EnvSample{17.5f, 50.0f, 0, true}) == ComfortBand::Cold);
  assert(classifyComfort(EnvSample{24.0f, 20.0f, 0, true}) == ComfortBand::Dry);
  assert(classifyComfort(EnvSample{24.0f, 55.0f, 0, true}) == ComfortBand::Comfortable);
  assert(classifyComfort(EnvSample{24.0f, 80.0f, 0, true}) == ComfortBand::Humid);
  assert(classifyComfort(EnvSample{33.0f, 55.0f, 0, true}) == ComfortBand::Hot);
  assert(classifyComfort(EnvSample{24.0f, 55.0f, 0, false}) == ComfortBand::SensorFault);
}

void test_state_machine_degrades_after_consecutive_errors_and_recovers() {
  MonitorStateMachine machine(3);

  assert(machine.state() == MonitorState::Booting);
  machine.handle(MonitorEvent::StartupComplete);
  assert(machine.state() == MonitorState::Measuring);

  machine.handle(MonitorEvent::SensorError);
  machine.handle(MonitorEvent::SensorError);
  assert(machine.state() == MonitorState::Measuring);
  machine.handle(MonitorEvent::SensorError);
  assert(machine.state() == MonitorState::Degraded);

  machine.handle(MonitorEvent::SensorOk);
  assert(machine.state() == MonitorState::Measuring);
  assert(machine.consecutiveErrors() == 0);
}

void test_telemetry_json_uses_null_for_invalid_sensor_values() {
  TelemetryFrame frame{};
  frame.raw = EnvSample{0.0f, 0.0f, 5000, false};
  frame.filtered = EnvSample{0.0f, 0.0f, 5000, false};
  frame.comfort = ComfortBand::SensorFault;
  frame.state = MonitorState::Degraded;
  frame.error_count = 3;

  char json[384]{};
  const std::size_t required = formatTelemetryJson(json, sizeof(json), frame);

  assert(required > 0);
  assert(std::strstr(json, "\"state\":\"degraded\"") != nullptr);
  assert(std::strstr(json, "\"sensor_ok\":false") != nullptr);
  assert(std::strstr(json, "\"temperature_c\":null") != nullptr);
  assert(std::strstr(json, "\"dew_point_c\":null") != nullptr);
}

void test_telemetry_json_contains_comfort_and_filtered_values() {
  TelemetryFrame frame{};
  frame.raw = EnvSample{24.5f, 55.0f, 6000, true};
  frame.filtered = EnvSample{24.0f, 54.5f, 6000, true};
  frame.comfort = classifyComfort(frame.filtered);
  frame.state = MonitorState::Measuring;
  frame.sample_count = 4;

  char json[384]{};
  const std::size_t required = formatTelemetryJson(json, sizeof(json), frame);

  assert(required > 0);
  assert(std::strstr(json, "\"comfort\":\"comfortable\"") != nullptr);
  assert(std::strstr(json, "\"sample_count\":4") != nullptr);
  assert(std::strstr(json, "\"temperature_c\":24.00") != nullptr);
}

}  // namespace

int main() {
  test_filter_accepts_and_smooths_valid_samples();
  test_filter_rejects_bad_samples_without_overwriting_last_value();
  test_comfort_classification();
  test_state_machine_degrades_after_consecutive_errors_and_recovers();
  test_telemetry_json_uses_null_for_invalid_sensor_values();
  test_telemetry_json_contains_comfort_and_filtered_values();

  std::cout << "All host-side core tests passed." << std::endl;
  return 0;
}
