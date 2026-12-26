// Turns pairs of voltage and current samples into power and energy. Kept free of Arduino code so it can be tested on a computer.
#pragma once
#include <cmath>

struct Reading { double volts, amps, watts, powerFactor; };

class PowerWindow {
  double v = 0, i = 0, vv = 0, ii = 0, vi = 0;
  long n = 0;
public:
  void add(double volts, double amps) { v += volts; i += amps; vv += volts * volts; ii += amps * amps; vi += volts * amps; n++; }

  // Subtracting the averages removes the sensors' resting voltage.
  Reading finish() {
    Reading r{0, 0, 0, 0};
    if (n) {
      double mv = v / n, mi = i / n;
      r.volts = std::sqrt(std::fmax(0, vv / n - mv * mv));
      r.amps = std::sqrt(std::fmax(0, ii / n - mi * mi));
      r.watts = vi / n - mv * mi;
      double apparent = r.volts * r.amps;
      r.powerFactor = apparent > 0 ? r.watts / apparent : 0;
    }
    *this = PowerWindow();
    return r;
  }
};

// Energy is power added up over time, so changes in load are counted correctly.
inline double kilowattHours(double watts, double milliseconds) { return watts * milliseconds / 3.6e9; }
