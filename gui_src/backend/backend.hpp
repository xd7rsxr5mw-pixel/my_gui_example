#pragma once

#include "calculator.hpp"
#include "signal.hpp"
#include <mygui/backend/backend.hpp>
#include <mygui/models/plot_series.hpp>

namespace showcase {
// The same local fields are used by both lists and by saved cards.
namespace fields {
inline const gui::Field<std::string> priority{"descriptorValue"};
inline const gui::Field<double> duration{"duration"};
inline const gui::Field<std::string> label{"label"};
} // namespace fields

// These member names are the existing app.ini schema.
struct SavedValues {
  gui::Application &app;
  gui::Value<double> first = app.savedValue(2.0);
  gui::Value<double> second = app.savedValue(3.0);
  gui::Value<std::string> name = app.savedValue("My project");
  gui::Value<std::string> notes = app.savedValue("Edit these notes. Only opted-in values are saved.");
  gui::Value<std::string> choice = app.savedValue("Standard");
  gui::Value<bool> details = app.savedValue(true, gui::SaveAs::Preference);
  gui::ListModel catalogue = app.savedList(catalogueItems(), "items");
  gui::ListModel chosen = app.savedList(chosenItems(), "items");

  static std::vector<gui::Record> catalogueItems();
  static std::vector<gui::Record> chosenItems();
};

struct Calculator final : gui::Backend {
  explicit Calculator(const SavedValues &saved)
      : sum(service, &backend::Calculator::add, saved.first, saved.second) {}

  backend::Calculator service;
  BackendOperation<double> sum;
};

struct Project final : gui::Backend {
  explicit Project(const SavedValues &saved);

  gui::Value<std::string> message;
  BackendOperation<void> updateMessage;
  BackendOperation<void> createItem;
};

gui::Point toPoint(const backend::Sample &sample);

class Charts final : public gui::Backend {
  backend::SignalGenerator generator;
  gui::Timer clock;

public:
  explicit Charts(gui::Application &app);
  ~Charts() { clock.stop(); }

  gui::PlotSeries reference;
  gui::PlotSeries comparison;
  BackendReading<bool> running{generator, &backend::SignalGenerator::running, generator.changed};
  BackendEvent<std::vector<backend::Sample>> samples{generator.samples};
  BackendEvent<> cleared{generator.cleared};
  BackendOperation<void> start{generator, &backend::SignalGenerator::start};
  BackendOperation<void> stop{generator, &backend::SignalGenerator::stop};
  BackendOperation<void> clear{generator, &backend::SignalGenerator::clear};
  BackendOperation<double> meanSquare{backend::meanSquare, backend::defaultSampleCount};
};

struct Backend {
  explicit Backend(gui::Application &app) : saved(app.saved<SavedValues>()), charts(app) {}

  SavedValues saved;
  Calculator calculator{saved};
  Project project{saved};
  Charts charts;
};
} // namespace showcase
