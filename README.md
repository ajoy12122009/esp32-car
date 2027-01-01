# ESP32 Web Controlled Car

An ESP32 hosts a web page to drive a car forward, backward and rotate it, using an L298N and two motors.

![Circuit diagram](circuit.svg)

## Parts
- ESP32 Dev Module
- L298N motor driver
- 2 DC motors (left and right)
- 7.4 V battery (2 x 18650)

## Wiring
| L298N | Connect to |
|---|---|
| ENA | GPIO 14 |
| IN1 | GPIO 27 |
| IN2 | GPIO 26 |
| IN3 | GPIO 25 |
| IN4 | GPIO 33 |
| ENB | GPIO 32 |
| OUT1, OUT2 | Motor 1 (left) |
| OUT3, OUT4 | Motor 4 (right) |
| 12V | Battery + |
| GND | Battery - and ESP32 GND |
| 5V | ESP32 VIN |

Remove the ENA and ENB jumpers. Keep the 5V regulator jumper on. Disconnect the 5V to VIN wire while USB is plugged in.

## Usage
1. Open `esp32_car/esp32_car.ino` in Arduino IDE and upload it to **ESP32 Dev Module**.
2. Connect your phone to the Wi-Fi `ESP32-Car` (password `12345678`).
3. Open `http://192.168.4.1`.
