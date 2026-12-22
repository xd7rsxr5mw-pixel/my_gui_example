#include "bindings/bindings.hpp"
#include <mygui/gui.hpp>
#include <string>
#include <vector>

namespace {
namespace ui = gui::ui;

const std::vector<std::string> modes{"Standard", "Detailed", "Compact"};

struct Pages {
  ui::MainWindow controls, lists, charts, workspace;
};

// 01 — Share the same project fields with the editor in workflow 04.
void controlsPage(const ui::MainWindow &page, const showcase::Bindings &data) {
  const auto &project = data.project;
  const auto &calculator = data.calculator;
  auto inputs = page.subWindow("INPUTS & ACTIONS");
  inputs.opt.persistenceKey("inputs");
  auto columns = inputs.columns();
  auto form = columns.column();
  form.textInput("Project name", project.name);
  form.dropdown("Mode", project.mode, modes);
  form.checkbox("Show additional information", project.showDetails);

  auto right = columns.column();
  auto calculation = right.highlightField();
  calculation.opt.title("Calculator");
  calculation.numberInput("First number", calculator.first);
  calculation.numberInput("Second number", calculator.second);
  auto add = calculation.button("Add numbers", calculator.add);
  add.opt.primary();
  calculation.readout("Result", calculator.sum);

  auto feedback = page.subWindow("VALUES & CONDITIONAL CONTENT");
  feedback.opt.persistenceKey("feedback");
  feedback.readout("Application message", project.message);
  auto help = feedback.text("Click Add numbers to calculate the sum. The two inputs are saved between sessions. "
                            "The result is temporary. Invalid input turns red and returns to its last valid value.");
  help.opt.visible(project.showDetails);
  feedback.textArea("Project notes", project.notes);
  feedback.button("Update message", project.greet);
}

// 02 — Lists with matching record kinds support drag and drop between them.
void listsPage(const ui::MainWindow &page, const showcase::ListBindings &lists) {
  auto compose = page.subWindow("CATALOGUE & SELECTED ITEMS");
  compose.opt.persistenceKey("compose");
  auto columns = compose.columns();
  auto left = columns.column();
  auto available = left.standardList("AVAILABLE ITEMS", lists.catalogue);
  available.opt.searchable();
  available.opt.multiSelect();
  available.opt.draggable();
  available.opt.rightDescriptor("Priority:", "priority", "", "Normal");
  available.opt.onAdd(lists.create);
  left.button("Add selected →", lists.transfer);

  auto right = columns.column();
  auto chosen = right.superList("SELECTED ITEMS", lists.chosen);
  chosen.opt.addable(false);
  chosen.opt.deletable();
  chosen.opt.confirmRemove();
  right.button("Remove selected", lists.remove);

  auto help = page.subWindow("LIST INTERACTIONS");
  help.opt.persistenceKey("listHelp");
  help.text("Use Ctrl or Shift to select multiple items, Ctrl+A to select all, and Ctrl+C/V to copy and paste. "
            "Drag cards to reorder or copy from the catalogue. Right-click a card for more actions.");
  help.text("Remove selected deletes cards immediately. Drag a card outside the list to preview removal "
            "and confirm or cancel.");
  help.button("Duplicate selected cards", lists.duplicate);
}

// 03 — The declaration chooses the series and colors. The bindings supply the samples.
void chartsPage(const ui::MainWindow &page, gui::Application &app) {
  auto reference = app.series("reference", "textBright");
  auto comparison = app.series("comparison", "neonViolet");
  auto live = app.series("live", "textBright");
  auto charts = showcase::bindCharts(app, reference, comparison, live);

  auto curves = page.subWindow("STATIC DATA · TWO SERIES");
  curves.opt.persistenceKey("static");
  auto plot = curves.plot("Reference curves", {reference, comparison});
  plot.opt.yLabel("Amplitude");

  auto stream = page.subWindow("STREAMING DATA");
  stream.opt.persistenceKey("stream");
  auto signal = stream.plot("Live generated signal", {live});
  signal.opt.rolling();
  signal.opt.xLabel("Time (s)");
  signal.opt.yLabel("Amplitude");

  auto actions = page.subWindow("DATA ACTIONS");
  actions.opt.persistenceKey("actions");
  auto buttons = actions.row();
  buttons.button("Start stream", charts.start);
  buttons.button("Stop stream", charts.stop);
  buttons.button("Clear plot", charts.clear);
  actions.readout("Backend mean square", charts.meanSquare);
  actions.button("Calculate in background", charts.calculate);
}

// 04 — The engine supplies Cancel and restores the dialog's values and list on cancellation.
ui::OverlappingWindow projectDialog(const ui::Workspace &workspace, gui::Application &app,
                                    const showcase::Bindings &data) {
  const auto &project = data.project;
  auto dialog = workspace.overlappingWindow("Edit project");
  dialog.textInput("Project name", project.name);
  dialog.textArea("Notes", project.notes);
  dialog.dropdown("Mode", project.mode, modes);
  auto items = dialog.standardList("ITEMS", data.lists.catalogue);
  items.opt.importantSelection();
  items.opt.onAdd(data.lists.create);
  dialog.button("Save", [&app, dialog] {
    dialog.skills.close();
    app.saveSettings();
  });
  return dialog;
}

void workspacePage(const ui::MainWindow &page, gui::Application &app, const showcase::ProjectBindings &project,
                   ui::OverlappingWindow dialog) {
  auto dialogs = page.subWindow("OVERLAPPING WINDOWS");
  dialogs.opt.persistenceKey("dialogs");
  dialogs.text("Edit the same project as in workflow 01. Add an item to the shared catalogue, "
               "then try Cancel to restore the previous values and items.");
  dialogs.button("Open editor", [dialog] { dialog.skills.open(); });

  auto edit = page.subWindow("EDIT SPOTLIGHT");
  edit.opt.persistenceKey("edit");
  auto fields = edit.highlightField();
  fields.opt.title("Editable project settings");
  fields.textInput("Name", project.name);
  fields.dropdown("Mode", project.mode, modes);
  auto save = edit.button("Save settings", [&app] { app.saveSettings(); });
  edit.button("Highlight editable area", [&app, fields, save] { app.spotlight({fields, save}); });

  auto row = page.subWindowRow();
  row.opt.persistenceKey("layoutRow");
  auto layout = row.subWindow("LAYOUT & PERSISTENCE");
  layout.opt.persistenceKey("layout");
  layout.text("Resize either sidebar, drag the gaps between subwindows, or close a subwindow "
              "with its chevron. Settings can change the data folder or reset saved preferences.");
  layout.button("Save now", [&app] { app.saveSettings(); });
  auto split = row.subWindow("HORIZONTAL PANELS");
  split.opt.persistenceKey("split");
  split.text("This row has two panels. Drag the gap to resize them horizontally. "
             "Narrow layouts keep their contents usable with internal scrolling.");
}

void explorerItems(const ui::Explorer &explorer, const Pages &pages, ui::OverlappingWindow dialog) {
  auto projects = explorer.category("projects", "Projects");
  auto project = projects.item("current", "Current project");
  project.action("select", "Open controls", [page = pages.controls] { page.skills.activate(); });
  project.action("edit", "Edit project", [dialog] { dialog.skills.open(); });
  auto example = projects.item("example", "Example project");
  example.action("view", "View workspace", [page = pages.workspace] { page.skills.activate(); });

  auto datasets = explorer.category("datasets", "Datasets");
  auto curves = datasets.item("curves", "Reference curves");
  curves.action("view", "View charts", [page = pages.charts] { page.skills.activate(); });
  auto stream = datasets.item("stream", "Generated signal");
  stream.action("view", "Open streaming view", [page = pages.charts] { page.skills.activate(); });

  auto items = explorer.category("items", "Items");
  auto catalogue = items.item("catalogue", "Item catalogue");
  catalogue.action("select", "Open lists", [page = pages.lists] { page.skills.activate(); });
}
} // namespace

int main(int argc, char **argv) {
  gui::Application app("my_gui.showcase", "My GUI · Engine Showcase");
  app.styling(MYGUI_STYLE_DIRECTORY);
  const auto data = showcase::bindings(app);

  ui::Workspace workspace(app);
  auto navigator = workspace.workflowNavigator();
  navigator.button("Settings", navigator.bind.settings);
  navigator.button("Exit", navigator.bind.exit);
  const Pages pages{
      .controls = navigator.mainWindow("controls", "Controls & Calculations"),
      .lists = navigator.mainWindow("lists", "Lists & Composition"),
      .charts = navigator.mainWindow("charts", "Charts & Data"),
      .workspace = navigator.mainWindow("workspace", "Dialogs & Workspace"),
  };

  controlsPage(pages.controls, data);
  listsPage(pages.lists, data.lists);
  chartsPage(pages.charts, app);
  auto dialog = projectDialog(workspace, app, data);
  workspacePage(pages.workspace, app, data.project, dialog);
  explorerItems(workspace.explorer(), pages, dialog);
  app.status("Welcome · four workflows, one reusable engine");
  return app.run(argc, argv);
}
