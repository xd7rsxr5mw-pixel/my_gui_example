#include "calculator.hpp"
#include <cmath>
#include <stdexcept>

namespace showcase::backend {
double Calculator::add(double a, double b) const {
  if (!std::isfinite(a) || !std::isfinite(b))
    throw std::invalid_argument("Enter two finite numbers.");
  const double sum = a + b;
  if (!std::isfinite(sum))
    throw std::overflow_error("The sum is outside the numeric range.");
  return sum;
}
} // namespace showcase::backend
