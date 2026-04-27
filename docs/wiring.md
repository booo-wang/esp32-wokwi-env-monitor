# Wiring

The Wokwi virtual circuit uses the following connections.

## ESP32 Pins

| Function | ESP32 Pin | Notes |
| --- | --- | --- |
| DHT22 data | GPIO 15 | Temperature/humidity sensor |
| OLED SDA | GPIO 21 | I2C data |
| OLED SCL | GPIO 22 | I2C clock |
| Status LED | GPIO 2 | On after first valid sample, blinks in degraded state |
| Reset button | GPIO 13 | Uses internal pull-up, active low |

## DHT22

| DHT22 Pin | ESP32 |
| --- | --- |
| VCC | 3V3 |
| SDA/Data | GPIO 15 |
| GND | GND |

## SSD1306 OLED

| OLED Pin | ESP32 |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

## LED

GPIO 2 drives the LED through a 220 ohm resistor.

## Reset Button

One side of the button connects to GPIO 13 and the other side connects to GND. The firmware enables `INPUT_PULLUP`, so pressing the button reads LOW.
