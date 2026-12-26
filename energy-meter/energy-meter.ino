// Smart energy meter: ESP32, ZMPT101B voltage sensor, SCT-013 current sensor, 16x2 I2C display.
// WARNING: this measures mains voltage, which can kill. Have the wiring done or checked by a qualified person.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "power.h"

const int VOLTAGE_PIN = 34;  // ADC1 pins, which keep working if Wi-Fi is added later
const int CURRENT_PIN = 35;

// Calibrate both with a multimeter: new value = old value x (multimeter reading / displayed reading).
const double VOLTS_PER_PIN_VOLT = 500.0;
const double AMPS_PER_PIN_VOLT = 5.0;  // SCT-013-005: 1 V output at 5 A

const double PRICE_PER_KWH = 0.12;     // euros
const unsigned long WINDOW_MS = 1000;  // whole mains cycles at both 50 and 60 Hz

LiquidCrystal_I2C lcd(0x27, 16, 2);
PowerWindow samples;
double energyKwh = 0;  // shortcut: lost when power is cut, save it to flash before using this for real bills

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
}

void loop() {
  unsigned long start = millis();
  while (millis() - start < WINDOW_MS)
    samples.add(analogReadMilliVolts(VOLTAGE_PIN) / 1000.0 * VOLTS_PER_PIN_VOLT,
                analogReadMilliVolts(CURRENT_PIN) / 1000.0 * AMPS_PER_PIN_VOLT);
  Reading r = samples.finish();

  static unsigned long last = start;
  unsigned long now = millis();
  energyKwh += kilowattHours(fabs(r.watts), now - last);  // a reversed current clamp reads negative
  last = now;

  char line[17];
  snprintf(line, sizeof line, "%3.0fV %4.2fA %4.0fW", r.volts, r.amps, fabs(r.watts));
  lcd.setCursor(0, 0);
  lcd.print(line);
  snprintf(line, sizeof line, "%7.3fkWh E%5.2f", energyKwh, energyKwh * PRICE_PER_KWH);
  lcd.setCursor(0, 1);
  lcd.print(line);
  Serial.printf("%.1f V, %.3f A, %.1f W, power factor %.2f, %.4f kWh\n", r.volts, r.amps, r.watts, r.powerFactor, energyKwh);
}
