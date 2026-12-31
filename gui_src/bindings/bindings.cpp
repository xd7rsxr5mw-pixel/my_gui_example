#include "bindings.hpp"
#include "calculator.hpp"
#include "project.hpp"
#include "sample_data.hpp"
#include "signal.hpp"
#include <chrono>
#include <stop_token>
#include <vector>

namespace showcase {
namespace {
gui::Record record(const sample::Item &item) {
  gui::Record result;
  result.id = item.id;
  result.title = item.title;
  result.description = item.description;
  result.descriptorValue = item.priority;
  if (item.duration)
    result.fields.push_back({"duration", {}, "number", *item.duration, {}});
  return result;
}

std::vector<gui::Point> points(const std::vector<backend::Sample> &samples) {
  std::vector<gui::Point> result;
  result.reserve(samples.size());
  for (const auto &sample : samples)
    result.push_back({sample.x, sample.y});
  return result;
}
} // namespace

std::vector<gui::Record> Bindings::catalogueItems() {
  std::vector<gui::Record> items;
  for (const auto &item : sample::catalogue)
    items.push_back(record(item));
  return items;
}

std::vector<gui::Record> Bindings::chosenItems() {
  auto introduction = record(sample::introduction);
  introduction.fixed = true;
  auto group = record(sample::group);
  group.fields.push_back({"label", {}, "text", std::string(sample::groupLabel), {}});
  group.copies = sample::groupCopies;
  return {introduction, group};
}

// Capture handles by value. Reading them inside the callback uses the latest inputs.
gui::Action Bindings::add() const {
  return [a = first, b = second, result = sum] { result.set(backend::add(a.get(), b.get())); };
}

gui::Action Bindings::updateMessage() const {
  return [project = name, mode = choice, output = message] {
    output.set(backend::greeting(project.get(), mode.get()));
  };
}

gui::Action Bindings::createItem() const {
  return [items = catalogue] { items.append(record(sample::newItem)); };
}

std::vector<gui::Point> Bindings::referenceCurve() { return points(backend::referenceCurve()); }

std::vector<gui::Point> Bindings::comparisonCurve() { return points(backend::comparisonCurve()); }

gui::Timer Bindings::streamTimer() const {
  return app.timer(std::chrono::milliseconds(16), [series = live](double time) {
    const auto sample = backend::sample(time);
    series.append({sample.x, sample.y});
  });
}

gui::Action Bindings::startStream() const {
  auto start = [series = live, timer = timer_] {
    series.clear();
    timer.start();
  };
  return {start, [timer = timer_] { return !timer.running(); }};
}

gui::Action Bindings::stopStream() const {
  return {[timer = timer_] { timer.stop(); }, [timer = timer_] { return timer.running(); }};
}

gui::Action Bindings::clearPlot() const {
  return [series = live] { series.clear(); };
}

gui::Action Bindings::calculateMeanSquare() const {
  return [&owner = app, result = meanSquare] {
    owner.background([](std::stop_token stop) { return backend::meanSquare(stop); }, result);
  };
}
} // namespace showcase
