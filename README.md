# Terravolt

Two small devices that cut waste at home: a meter that shows what your electricity costs, and a watering system that only runs when the soil is dry.

| | Energy meter | Irrigation |
|---|---|---|
| Board | ESP32 | Arduino Uno |
| Sensors | ZMPT101B voltage, SCT-013 (5 A) current | Soil moisture |
| Output | 16x2 display and serial log | Relay and water pump |
| Code | [`energy-meter/`](energy-meter/) | [`irrigation/`](irrigation/) |

## Energy meter

Mains voltage rises and falls 50 times a second, so one sensor reading says very little. The meter samples both sensors for a full second, then works out the true voltage, current, power and power factor. It adds up energy as the load changes and shows the cost.

> **Mains voltage can kill.** Have the wiring done or checked by a qualified person.

| Part | ESP32 pin |
|---|---|
| ZMPT101B output | 34 |
| SCT-013, with a 1.65 V bias circuit | 35 |
| Display SDA, SCL | 21, 22 |

Calibrate it before trusting a number: compare voltage and current with a multimeter, then change the two values at the top of the sketch.

## Irrigation

The pump starts above one dryness level and stops below another, so it doesn't flicker on and off. It never runs for more than a minute at a time. If the soil still reads dry, for example because the sensor fell out, it rests for 10 minutes before trying again.

| Part | Arduino pin |
|---|---|
| Moisture sensor output | A0 |
| Relay input | 8 |

Power the pump from its own battery through the relay, not from an Arduino pin.

## Install

Open a sketch in the Arduino IDE, choose your board and upload it. The meter also needs the `LiquidCrystal I2C` library.

## Test without hardware

```bash
g++ -std=c++17 test_firmware.cpp -o test_firmware && ./test_firmware
```

This feeds in simulated mains signals and soil readings, including a sensor that falls out.

## Status

The calculations and the pump logic pass these tests. The watering sketch also compiles for the Arduino Uno and fills about a tenth of its memory. The meter sketch has not been compiled for the ESP32, and neither device has been measured on real hardware.
