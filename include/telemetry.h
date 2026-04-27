#pragma once

#include <cstddef>
#include <cstdint>

#include "comfort.h"
#include "device_state.h"
#include "env_sample.h"

struct TelemetryFrame {
  EnvSample raw{};
  EnvSample filtered{};
  ComfortBand comfort = ComfortBand::SensorFault;
  MonitorState state = MonitorState::Booting;
  std::uint32_t sample_count = 0;
  std::uint32_t error_count = 0;
};

std::size_t formatTelemetryJson(char* buffer, std::size_t length, const TelemetryFrame& frame);
