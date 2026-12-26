// Runs both sketches' logic on a computer with simulated sensors.
#include <cassert>
#include <cstdio>
#include "energy-meter/power.h"

int reading = 0, relay = 0;
unsigned long clock_ms = 0;
enum { LOW, HIGH, OUTPUT, A0 };
struct { void begin(int) {} template <class T> void println(T) {} } Serial;
unsigned long millis() { return clock_ms; }
void delay(int ms) { clock_ms += ms; }
int analogRead(int) { return reading; }
void digitalWrite(int, int v) { relay = v; }
void pinMode(int, int) {}
void setPump(bool);
#include "irrigation/irrigation.ino"

bool near(double a, double b, double tolerance) { return std::fabs(a - b) <= tolerance; }
void run(int soil, int seconds) { reading = soil; while (seconds--) loop(); }

int main() {
  // 230 V and 0.43 A for one second, with the current 60 degrees behind and both sensors resting at an offset
  PowerWindow w;
  for (int k = 0; k < 10000; k++) {
    double a = 2 * M_PI * 50 * k / 10000;
    w.add(825 + 230 * M_SQRT2 * std::sin(a), 8 + 0.43 * M_SQRT2 * std::sin(a - M_PI / 3));
  }
  Reading r = w.finish();
  assert(near(r.volts, 230, 0.1) && near(r.amps, 0.43, 0.001));
  assert(near(r.watts, 230 * 0.43 / 2, 0.1) && near(r.powerFactor, 0.5, 0.001));
  assert(w.finish().watts == 0);
  assert(near(kilowattHours(98.9, 3600000), 0.0989, 1e-9));

  setup();
  run(380, 5);   assert(relay == HIGH);  // damp: stays off
  run(450, 3);   assert(relay == LOW);   // dry: on
  run(380, 5);   assert(relay == LOW);   // between the thresholds: keeps watering
  run(300, 1);   assert(relay == HIGH);  // wet: off
  run(1023, 70); assert(relay == HIGH);  // sensor fell out: stops after a minute
  run(1023, 500); assert(relay == HIGH); // and rests
  run(1023, 100); assert(relay == LOW);   // then tries again
  std::puts("All checks passed");
}
