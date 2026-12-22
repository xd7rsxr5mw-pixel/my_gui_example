#include "bindings.hpp"
#include "calculator.hpp"
#include <chrono>
#include <stop_token>
#include <utility>
#include <vector>

namespace showcase {
namespace {
// Capture handles by value. Reading them inside the callback uses the latest inputs.
CalculatorBindings bindCalculator(gui::Application &app) {
  const Calculator backend;
  auto first = app.state("first", 2.0);
  auto second = app.state("second", 3.0);
  auto sum = app.state("sum", 0.0);
  first.persist();
  second.persist();

  auto add = [=] { sum.set(backend.add(first.get(), second.get())); };
  return {.first = first, .second = second, .sum = sum, .add = add};
}

ProjectBindings bindProject(gui::Application &app) {
  auto name = app.state("name", "My project");
  auto notes = app.state("notes", "Edit these notes. Only opted-in values are saved.");
  auto mode = app.state("choice", "Standard");
  auto message = app.state("message", "Ready to explore");
  auto showDetails = app.state("details", true);
  name.persist();
  notes.persist();
  mode.persist();
  showDetails.persist();

  auto greet = [=] { message.set("Hello, " + name.get() + " · " + mode.get()); };
  return {.name = name, .notes = notes, .mode = mode, .message = message, .showDetails = showDetails, .greet = greet};
}

gui::Record item(std::string id, std::string title, std::string description, std::string priority, double duration) {
  return {.id = std::move(id),
          .title = std::move(title),
          .description = std::move(description),
          .descriptorLabel = "Priority:",
          .descriptorValue = std::move(priority),
          .fields = {{"duration", "Duration", "number", duration}}};
}

ListBindings bindLists(gui::Application &app) {
  const std::vector<gui::Record> items{
      item("alpha", "Alpha item", "A short, editable work item", "High", 7),
      item("beta", "Beta item", "A reusable item with a right descriptor", "Normal", 12),
      item("gamma", "Gamma item", "Select with Ctrl or Shift, then drag", "Low", 3)};
  const gui::Record introduction{.id = "intro",
                                 .title = "Pinned introduction",
                                 .description = "Fixed rows cannot be removed or dragged",
                                 .fixed = true};
  const gui::Record group{
      .id = "example",
      .title = "Grouped example",
      .description = "Expand the copied cards or edit their fields",
      .fields = {{"duration", "Duration", "number", 7.0}, {"label", "Label", "text", std::string("Editable")}},
      .copies = 3};
  auto catalogue = app.listModel("catalogue", items, "items");
  auto chosen = app.listModel("chosen", {introduction, group}, "items");
  catalogue.persist();
  chosen.persist();

  auto create = [catalogue] {
    catalogue.append({.title = "New item", .description = "Created through a one-line callback"});
  };
  return {.catalogue = catalogue,
          .chosen = chosen,
          .create = create,
          .transfer = [=] { catalogue.transferSelectedTo(chosen); },
          .remove = [chosen] { chosen.removeSelected(); },
          .duplicate = [chosen] { chosen.duplicateSelected(); }};
}

std::vector<gui::Point> points(const std::vector<Sample> &samples) {
  std::vector<gui::Point> result;
  result.reserve(samples.size());
  for (const auto &sample : samples)
    result.push_back({sample.x, sample.y});
  return result;
}
} // namespace

Bindings bindings(gui::Application &app) {
  return {.calculator = bindCalculator(app), .project = bindProject(app), .lists = bindLists(app)};
}

ChartBindings bindCharts(gui::Application &app, gui::PlotSeries reference, gui::PlotSeries comparison,
                         gui::PlotSeries live) {
  using namespace std::chrono_literals;
  const Calculator backend;
  reference.setPoints(points(backend.curve(1.0, 0.5)));
  comparison.setPoints(points(backend.curve(0.65, 0.75)));

  auto timer = app.timer("signal", 16ms, [=](double time) {
    const auto sample = backend.sample(time);
    live.append({sample.x, sample.y});
  });
  auto start = [=] {
    live.clear();
    timer.start();
  };
  auto meanSquare = app.state("meanSquare", 0.0);
  auto calculate = [&app, backend, meanSquare] {
    app.background([backend](std::stop_token token) { return backend.meanSquare(token); }, meanSquare);
  };

  return {.meanSquare = meanSquare,
          .start = {start, [timer] { return !timer.running(); }},
          .stop = {[timer] { timer.stop(); }, [timer] { return timer.running(); }},
          .clear = [live] { live.clear(); },
          .calculate = calculate};
}
} // namespace showcase
