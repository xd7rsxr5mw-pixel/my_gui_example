#pragma once

#include <functional>
#include <mygui/gui.hpp>
#include <string>

namespace showcase {
struct CalculatorBindings {
  gui::Value<double> first, second, sum;
  std::function<void()> add;
};

struct ProjectBindings {
  gui::Value<std::string> name, notes, mode, message;
  gui::Value<bool> showDetails;
  std::function<void()> greet;
};

struct ListBindings {
  gui::ListModel catalogue, chosen;
  std::function<void()> create, transfer, remove, duplicate;
};

struct ChartBindings {
  gui::Value<double> meanSquare;
  gui::Action start, stop;
  std::function<void()> clear, calculate;
};

struct Bindings {
  CalculatorBindings calculator;
  ProjectBindings project;
  ListBindings lists;
};

Bindings bindings(gui::Application &app);
ChartBindings bindCharts(gui::Application &app, gui::PlotSeries reference, gui::PlotSeries comparison,
                         gui::PlotSeries live);
} // namespace showcase
