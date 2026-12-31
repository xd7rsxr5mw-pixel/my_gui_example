#pragma once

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
} // namespace showcase::backend
