#pragma once

#include <mygui/core/application.hpp>
#include <string>
#include <vector>

namespace showcase {
// Fields share live GUI state. Methods return callbacks for the next user interaction.
class Bindings {
  gui::Application &app;

public:
  explicit Bindings(gui::Application &owner);

  // Calculator
  gui::Value<double> first = app.savedValue(2.0);
  gui::Value<double> second = app.savedValue(3.0);
  gui::Value<double> sum = app.value(0.0);
  [[nodiscard]] gui::Action add() const;

  // Project
  gui::Value<std::string> name = app.savedValue("My project");
  gui::Value<std::string> notes = app.savedValue("Edit these notes. Only opted-in values are saved.");
  gui::Value<std::string> choice = app.savedValue("Standard");
  gui::Value<bool> details = app.savedValue(true, gui::SaveAs::Preference);
  gui::Value<std::string> message = app.value("Ready to explore");
  [[nodiscard]] gui::Action updateMessage() const;

  // Lists
  gui::ListModel catalogue = app.savedList(catalogueItems(), itemKind);
  gui::ListModel chosen = app.savedList(chosenItems(), itemKind);
  [[nodiscard]] gui::Action createItem() const;

  // Charts
  gui::PlotSeries reference = app.plotSeries(referenceCurve());
  gui::PlotSeries comparison = app.plotSeries(comparisonCurve());
  gui::PlotSeries live = app.plotSeries();
  gui::Value<double> meanSquare = app.value(0.0);
  [[nodiscard]] gui::Action startStream() const;
  [[nodiscard]] gui::Action stopStream() const;
  [[nodiscard]] gui::Action clearPlot() const;
  [[nodiscard]] gui::Action calculateMeanSquare() const;

private:
  static constexpr auto itemKind = "items";
  static std::vector<gui::Record> catalogueItems();
  static std::vector<gui::Record> chosenItems();

  static std::vector<gui::Point> referenceCurve();
  static std::vector<gui::Point> comparisonCurve();
  gui::Timer streamTimer() const;
  gui::Timer timer_ = streamTimer();
};
} // namespace showcase
