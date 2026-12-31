#include "project.hpp"

namespace showcase::backend {
std::string greeting(const std::string &name, const std::string &mode) {
  return "Hello, " + name + " · " + mode;
}
} // namespace showcase::backend
