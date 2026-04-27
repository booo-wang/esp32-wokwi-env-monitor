#pragma once

#include "env_sample.h"

enum class ComfortBand {
  SensorFault,
  Cold,
  Dry,
  Comfortable,
  Humid,
  Hot
};

ComfortBand classifyComfort(const EnvSample& sample);
const char* comfortBandToString(ComfortBand band);
float estimateDewPointC(float temperature_c, float humidity_pct);
