#include "backend.hpp"
#include "project.hpp"
#include "sample_data.hpp"
#include <chrono>
#include <stop_token>

namespace showcase {
namespace {
gui::Record record(const sample::Item &item) {
  gui::Record result;
  result.id = item.id;
  result.title = item.title;
  result.description = item.description;
  result.display.descriptorValue = item.priority;
  if (item.duration)
    result.fields.emplace_back(fields::duration, *item.duration);
  return result;
}

gui::Point point(const backend::Sample &sample) { return {sample.x, sample.y}; }

std::vector<gui::Point> points(const std::vector<backend::Sample> &samples) {
  std::vector<gui::Point> result;
  result.reserve(samples.size());
  for (const auto &sample : samples)
    result.push_back(point(sample));
  return result;
}
} // namespace

std::vector<gui::Record> SavedValues::catalogueItems() {
  std::vector<gui::Record> items;
  for (const auto &item : sample::catalogue)
    items.push_back(record(item));
  return items;
}

std::vector<gui::Record> SavedValues::chosenItems() {
  auto introduction = record(sample::introduction);
  introduction.fixed = true;
  auto group = record(sample::group);
  group.fields.emplace_back(fields::label, std::string(sample::groupLabel));
  group.copies = sample::groupCopies;
  return {introduction, group};
}

Project::Project(const SavedValues &saved)
    : message(saved.app.value("Ready to explore")),
      updateMessage([name = saved.name, mode = saved.choice, output = message] {
        output.set(backend::greeting(name.get(), mode.get()));
      }),
      createItem([items = saved.catalogue] { items.append(record(sample::newItem)); }) {}

Charts::Charts(gui::Application &app)
    : clock(app.timer(std::chrono::milliseconds(16), gui::call(generator, &backend::SignalGenerator::tick))),
      reference(app.plotSeries(points(backend::referenceCurve()))),
      comparison(app.plotSeries(points(backend::comparisonCurve()))),
      live(gui::stream(samples, point)),
      meanSquare(app.value(0.0)),
      calculateMeanSquare([&app, output = meanSquare] {
        app.background([](std::stop_token stop) { return backend::meanSquare(stop); }, output);
      }) {
  start.set.enabledWhen(generator, &backend::SignalGenerator::idle, generator.changed);
  stop.set.enabledWhen(running);
  generator.changed.subscribe([this] {
    if (generator.running())
      clock.start();
    else
      clock.stop();
  });
}
} // namespace showcase
