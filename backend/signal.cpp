#include "signal.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>

namespace showcase::backend {
Sample sample(double time, double amplitude, double frequency) {
  return {time, amplitude * std::sin(2.0 * std::numbers::pi * frequency * time)};
}

std::vector<Sample> curve(double amplitude, double frequency, int count) {
  count = std::clamp(count, 2, 100000);
  std::vector<Sample> points;
  points.reserve(count);
  for (int index = 0; index < count; ++index)
    points.push_back(sample(10.0 * index / (count - 1), amplitude, frequency));
  return points;
}

std::vector<Sample> referenceCurve() {
  return curve(1.0, 0.5);
}

std::vector<Sample> comparisonCurve() {
  return curve(0.65, 0.75);
}

double meanSquare(std::stop_token stop, int count) {
  if (count <= 0)
    throw std::invalid_argument("The sample count must be positive.");
  double sum = 0;
  for (int index = 0; index < count; ++index) {
    if (index % 1024 == 0 && stop.stop_requested())
      return 0;
    const double value = sample(static_cast<double>(index) / count * 10).y;
    sum += value * value;
  }
  return sum / count;
}

void SignalGenerator::start() {
  if (active)
    return;
  clear();
  active = true;
  changed.notify();
}

void SignalGenerator::stop() {
  if (!active)
    return;
  active = false;
  changed.notify();
}

void SignalGenerator::clear() { cleared.notify(); }

void SignalGenerator::tick(double seconds) const {
  if (active) {
    const auto point = sample(seconds);
    samples.notify({&point, 1});
  }
}
} // namespace showcase::backend
