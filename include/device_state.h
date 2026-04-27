#pragma once

#include <cstdint>

enum class MonitorState {
  Booting,
  Measuring,
  Degraded
};

enum class MonitorEvent {
  StartupComplete,
  SensorOk,
  SensorError,
  ManualReset
};

class MonitorStateMachine {
 public:
  explicit MonitorStateMachine(std::uint8_t max_consecutive_errors = 3);

  void handle(MonitorEvent event);
  void reset();

  MonitorState state() const;
  std::uint8_t consecutiveErrors() const;

 private:
  MonitorState state_ = MonitorState::Booting;
  std::uint8_t consecutive_errors_ = 0;
  std::uint8_t max_consecutive_errors_ = 3;
};

const char* monitorStateToString(MonitorState state);
