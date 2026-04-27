#include "device_state.h"

MonitorStateMachine::MonitorStateMachine(std::uint8_t max_consecutive_errors)
    : max_consecutive_errors_(max_consecutive_errors == 0 ? 1 : max_consecutive_errors) {}

void MonitorStateMachine::handle(MonitorEvent event) {
  switch (event) {
    case MonitorEvent::StartupComplete:
      if (state_ == MonitorState::Booting) {
        state_ = MonitorState::Measuring;
      }
      break;

    case MonitorEvent::SensorOk:
      consecutive_errors_ = 0;
      state_ = MonitorState::Measuring;
      break;

    case MonitorEvent::SensorError:
      if (consecutive_errors_ < 255) {
        ++consecutive_errors_;
      }
      if (consecutive_errors_ >= max_consecutive_errors_) {
        state_ = MonitorState::Degraded;
      }
      break;

    case MonitorEvent::ManualReset:
      reset();
      break;
  }
}

void MonitorStateMachine::reset() {
  state_ = MonitorState::Booting;
  consecutive_errors_ = 0;
}

MonitorState MonitorStateMachine::state() const {
  return state_;
}

std::uint8_t MonitorStateMachine::consecutiveErrors() const {
  return consecutive_errors_;
}

const char* monitorStateToString(MonitorState state) {
  switch (state) {
    case MonitorState::Booting:
      return "booting";
    case MonitorState::Measuring:
      return "measuring";
    case MonitorState::Degraded:
      return "degraded";
  }

  return "unknown";
}
