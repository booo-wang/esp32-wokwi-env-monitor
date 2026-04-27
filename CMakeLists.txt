cmake_minimum_required(VERSION 3.16)

project(esp32_wokwi_env_monitor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(env_monitor_core
  src/core/comfort.cpp
  src/core/device_state.cpp
  src/core/filter.cpp
  src/core/telemetry.cpp
)

target_include_directories(env_monitor_core PUBLIC include)

add_executable(env_monitor_host_tests
  test/host/test_core.cpp
)

target_link_libraries(env_monitor_host_tests PRIVATE env_monitor_core)

enable_testing()
add_test(NAME env_monitor_host_tests COMMAND env_monitor_host_tests)
