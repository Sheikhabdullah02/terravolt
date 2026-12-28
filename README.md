# Terravolt: an energy meter and a smart irrigation system

Two small devices that cut waste at home: a meter that shows what your electricity costs, and a watering system that only runs when the soil is dry.

[![The energy meter running, showing 189 V and 1.14 A](energy-meter/meter-running.jpg)](energy-meter/meter-running.mp4)

The meter on its board. [Watch it start up and take readings](energy-meter/meter-running.mp4) (25 seconds).

| | Energy meter | Irrigation |
|---|---|---|
| Board | ESP32 | Arduino Uno |
| Sensors | ZMPT101B voltage, SCT-013 (5 A) current | Soil moisture |
| Output | 16x2 display and serial log | Relay and water pump |
| Code | [`energy-meter/`](energy-meter/) | [`irrigation/`](irrigation/) |

Read the [case study](https://sheikhabdullah-dev.github.io/work/terravolt/).

## Energy meter

Students built this meter under my supervision.

Mains voltage rises and falls 50 times a second, so one sensor reading says very little. The meter samples both sensors for a full second, then works out the true voltage, current, power and power factor. It adds up energy as the load changes and shows the cost.

The finished meter also had a phone app, made with Blynk. It showed the readings, sent alerts and could switch a load off from a distance. The app and switch-off code are not in this repository.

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

## Status and limits

- **Calculations and pump logic:** pass the tests above.
- **Energy meter:** built by students under my supervision, and running, as the video shows. The video uses an earlier version of the sketch, with a different screen layout. Its readings jump (102 V, then 189 V), so it still needs calibrating against a multimeter.
- **Current meter sketch:** not yet compiled for the ESP32 or run on the board.
- **Watering sketch:** compiles for the Arduino Uno and fills about a tenth of its memory. Not yet tried on hardware.
