#pragma once

#include <cstdint>

#include "env_sample.h"

class EnvironmentalFilter {
 public:
  explicit EnvironmentalFilter(float alpha = 0.25f);

  bool update(const EnvSample& raw);
  void reset();

  bool ready() const;
  EnvSample value() const;
  std::uint32_t acceptedSamples() const;
  float alpha() const;

 private:
  float alpha_ = 0.25f;
  bool ready_ = false;
  EnvSample value_{};
  std::uint32_t accepted_samples_ = 0;
};

bool isValidEnvironmentalSample(const EnvSample& sample);
