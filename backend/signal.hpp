#pragma once

#include "event.hpp"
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
inline constexpr int defaultSampleCount = 2'000'000;
double meanSquare(std::stop_token stop, int count = defaultSampleCount);

// The owner supplies elapsed time, so the generator also works without a GUI.
class SignalGenerator {
  bool active = false;

public:
  Event<> changed;
  Event<> cleared;
  Event<const std::vector<Sample> &> samples;

  bool running() const { return active; }
  bool idle() const { return !active; }
  void start();
  void stop();
  void clear();
  void tick(double seconds) const;
};
} // namespace showcase::backend
