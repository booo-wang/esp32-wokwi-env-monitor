#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <cmath>
#include <cstdint>

#include "comfort.h"
#include "device_state.h"
#include "filter.h"
#include "telemetry.h"

#ifndef ENV_MONITOR_FIRMWARE_VERSION
#define ENV_MONITOR_FIRMWARE_VERSION "dev"
#endif

namespace {

constexpr std::uint8_t kDhtPin = 15;
constexpr std::uint8_t kStatusLedPin = 2;
constexpr std::uint8_t kResetButtonPin = 13;
constexpr std::uint8_t kI2cSdaPin = 21;
constexpr std::uint8_t kI2cSclPin = 22;
constexpr std::uint32_t kSamplePeriodMs = 2000;
constexpr std::uint32_t kButtonDebounceMs = 500;
constexpr std::uint32_t kDegradedBlinkMs = 250;
constexpr int kScreenWidth = 128;
constexpr int kScreenHeight = 64;

DHT dht(kDhtPin, DHT22);
Adafruit_SSD1306 display(kScreenWidth, kScreenHeight, &Wire, -1);
EnvironmentalFilter filter(0.25f);
MonitorStateMachine state_machine(3);

bool display_available = false;
std::uint32_t last_sample_ms = 0;
std::uint32_t last_button_ms = 0;
std::uint32_t last_blink_ms = 0;
std::uint32_t sample_count = 0;
std::uint32_t error_count = 0;
bool degraded_led_on = false;

void resetMonitor() {
  filter.reset();
  state_machine.reset();
  state_machine.handle(MonitorEvent::StartupComplete);
  sample_count = 0;
  error_count = 0;
  digitalWrite(kStatusLedPin, LOW);
  Serial.println("{\"event\":\"manual_reset\"}");
}

void drawDisplay(const TelemetryFrame& frame) {
  if (!display_available) {
    return;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("ESP32 Env Monitor");
  display.setCursor(0, 12);
  display.print("State: ");
  display.print(monitorStateToString(frame.state));

  display.setCursor(0, 26);
  if (frame.filtered.valid) {
    display.print("Temp: ");
    display.print(frame.filtered.temperature_c, 1);
    display.print(" C");
    display.setCursor(0, 38);
    display.print("RH:   ");
    display.print(frame.filtered.humidity_pct, 1);
    display.print(" %");
  } else {
    display.print("Sensor data pending");
  }

  display.setCursor(0, 52);
  display.print("Comfort: ");
  display.print(comfortBandToString(frame.comfort));
  display.display();
}

void updateStatusLed() {
  if (state_machine.state() == MonitorState::Degraded) {
    const std::uint32_t now = millis();
    if (now - last_blink_ms >= kDegradedBlinkMs) {
      last_blink_ms = now;
      degraded_led_on = !degraded_led_on;
      digitalWrite(kStatusLedPin, degraded_led_on ? HIGH : LOW);
    }
    return;
  }

  digitalWrite(kStatusLedPin, filter.ready() ? HIGH : LOW);
}

void sampleEnvironment() {
  const std::uint32_t now = millis();
  const float humidity = dht.readHumidity();
  const float temperature = dht.readTemperature();

  EnvSample raw{
      temperature,
      humidity,
      now,
      !isnan(temperature) && !isnan(humidity),
  };

  const bool accepted = filter.update(raw);
  if (accepted) {
    ++sample_count;
    state_machine.handle(MonitorEvent::SensorOk);
  } else {
    ++error_count;
    state_machine.handle(MonitorEvent::SensorError);
  }

  const EnvSample filtered = filter.ready() ? filter.value() : EnvSample{0.0f, 0.0f, now, false};
  TelemetryFrame frame{
      raw,
      filtered,
      classifyComfort(filtered),
      state_machine.state(),
      sample_count,
      error_count,
  };

  char json[384]{};
  formatTelemetryJson(json, sizeof(json), frame);
  Serial.println(json);

  drawDisplay(frame);
}

void handleResetButton() {
  if (digitalRead(kResetButtonPin) == HIGH) {
    return;
  }

  const std::uint32_t now = millis();
  if (now - last_button_ms >= kButtonDebounceMs) {
    last_button_ms = now;
    resetMonitor();
  }
}

}  // namespace

void setup() {
  Serial.begin(115200);
  pinMode(kStatusLedPin, OUTPUT);
  pinMode(kResetButtonPin, INPUT_PULLUP);
  digitalWrite(kStatusLedPin, LOW);

  dht.begin();
  Wire.begin(kI2cSdaPin, kI2cSclPin);
  display_available = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  state_machine.handle(MonitorEvent::StartupComplete);

  Serial.println();
  Serial.println("{\"event\":\"boot\",\"firmware\":\"" ENV_MONITOR_FIRMWARE_VERSION "\"}");
}

void loop() {
  handleResetButton();
  updateStatusLed();

  const std::uint32_t now = millis();
  if (now - last_sample_ms >= kSamplePeriodMs) {
    last_sample_ms = now;
    sampleEnvironment();
  }
}
