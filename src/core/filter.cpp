#include "filter.h"

#include <algorithm>
#include <cmath>

namespace {

float clampAlpha(float alpha) {
  if (!std::isfinite(alpha)) {
    return 0.25f;
  }
  return std::max(0.01f, std::min(alpha, 1.0f));
}

}  // namespace

EnvironmentalFilter::EnvironmentalFilter(float alpha) : alpha_(clampAlpha(alpha)) {}

bool EnvironmentalFilter::update(const EnvSample& raw) {
  if (!isValidEnvironmentalSample(raw)) {
    return false;
  }

  if (!ready_) {
    value_ = raw;
    ready_ = true;
  } else {
    value_.temperature_c = alpha_ * raw.temperature_c + (1.0f - alpha_) * value_.temperature_c;
    value_.humidity_pct = alpha_ * raw.humidity_pct + (1.0f - alpha_) * value_.humidity_pct;
    value_.uptime_ms = raw.uptime_ms;
    value_.valid = true;
  }

  ++accepted_samples_;
  return true;
}

void EnvironmentalFilter::reset() {
  ready_ = false;
  value_ = {};
  accepted_samples_ = 0;
}

bool EnvironmentalFilter::ready() const {
  return ready_;
}

EnvSample EnvironmentalFilter::value() const {
  return value_;
}

std::uint32_t EnvironmentalFilter::acceptedSamples() const {
  return accepted_samples_;
}

float EnvironmentalFilter::alpha() const {
  return alpha_;
}

bool isValidEnvironmentalSample(const EnvSample& sample) {
  return sample.valid &&
         std::isfinite(sample.temperature_c) &&
         std::isfinite(sample.humidity_pct) &&
         sample.temperature_c >= kMinTemperatureC &&
         sample.temperature_c <= kMaxTemperatureC &&
         sample.humidity_pct >= kMinHumidityPct &&
         sample.humidity_pct <= kMaxHumidityPct;
}
