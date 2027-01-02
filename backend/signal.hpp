#pragma once

#include "event.hpp"
#include <span>
#include <stop_token>
#include <vector>

namespace showcase::backend {
struct Sample {
  double x;
  double y;
};

Sample sample(double time, double amplitude = 1.0, double frequency = 0.5);
std::vector<Sample> curve(double amplitude, double frequency, int count = 500);
std::vector<Sample> referenceCurve();
std::vector<Sample> comparisonCurve();
double meanSquare(std::stop_token stop, int count = 2000000);

// The owner supplies elapsed time, so the generator also works without a GUI.
class SignalGenerator {
  bool active = false;

public:
  Event<> changed;
  Event<> cleared;
  Event<std::span<const Sample>> samples;

  bool running() const { return active; }
  bool idle() const { return !active; }
  void start();
  void stop();
  void clear();
  void tick(double seconds) const;
};
} // namespace showcase::backend
