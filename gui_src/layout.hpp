#pragma once

#include <mygui/gui.hpp>
#include <tuple>

namespace showcase::layout {
namespace ui = gui::ui;

// Member names preserve the layout paths in existing projects.
struct Workflows {
  const ui::WorkflowNavigator &navigator;
  ui::MainWindow controls = navigator.mainWindow();
  ui::MainWindow lists = navigator.mainWindow();
  ui::MainWindow charts = navigator.mainWindow();
  ui::MainWindow workspace = navigator.mainWindow();
};

struct Controls {
  const ui::MainWindow &page;
  ui::SubWindow inputs = page.subWindow();
  ui::SubWindow feedback = page.subWindow();
};

struct Lists {
  const ui::MainWindow &page;
  ui::SubWindow compose = page.subWindow();
  ui::SubWindow listHelp = page.subWindow();
};

struct Charts {
  const ui::MainWindow &page;
  ui::SubWindow curves = page.subWindow();
  ui::SubWindow stream = page.subWindow();
  ui::SubWindow actions = page.subWindow();

  // The original project used a C++ keyword as its saved panel name.
  static constexpr auto storedNames = std::tuple{gui::StoredName{&Charts::curves, "static"}};
};

struct Workspace {
  const ui::MainWindow &page;
  ui::SubWindow dialogs = page.subWindow();
  ui::SubWindow edit = page.subWindow();
  ui::SubWindowRow layoutRow = page.subWindowRow();
  ui::SubWindow layout = layoutRow.subWindow();
  ui::SubWindow split = layoutRow.subWindow();
};

struct Explorer {
  const ui::Explorer &explorer;
  ui::ExplorerCategory projects = explorer.category();
  ui::ExplorerItem current = projects.item();
  ui::ExplorerItem example = projects.item();
  ui::ExplorerCategory datasets = explorer.category();
  ui::ExplorerItem curves = datasets.item();
  ui::ExplorerItem stream = datasets.item();
  ui::ExplorerCategory items = explorer.category();
  ui::ExplorerItem catalogue = items.item();
};
} // namespace showcase::layout
