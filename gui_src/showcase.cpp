#include "backend/backend.hpp"
#include "layout.hpp"
#include <mygui/gui.hpp>
#include <string>
#include <vector>

namespace {
namespace ui = gui::ui;
namespace layout = showcase::layout;
namespace fields = showcase::fields;
using showcase::Backend;

const std::vector<std::string> modes{"Standard", "Detailed", "Compact"};

// 01 — Share the same project fields with the editor in workflow 04.
void inputsPanel(const ui::SubWindow &inputs, const Backend &backend) {
  const auto &saved = backend.saved;
  inputs.set.title("INPUTS & ACTIONS");

  auto columns = inputs.columns();
  auto form = columns.column();

  auto name = form.textInput();
  name.set.title("Project name");
  name.set.value(saved.name);

  auto mode = form.dropdown();
  mode.set.title("Mode");
  mode.set.choices(modes);
  mode.set.value(saved.choice);

  auto details = form.checkbox();
  details.set.title("Show additional information");
  details.set.value(saved.details);

  auto right = columns.column();
  auto calculation = right.highlightField();
  calculation.set.title("Calculator");

  auto first = calculation.numberInput();
  first.set.title("First number");
  first.set.value(saved.first);

  auto second = calculation.numberInput();
  second.set.title("Second number");
  second.set.value(saved.second);

  auto add = calculation.button();
  add.set.title("Add numbers");
  add.set.onClick(backend.calculator.sum);
  add.set.primary();

  auto result = calculation.readout();
  result.set.title("Result");
  result.set.value(backend.calculator.sum);
  result.set.precision(6);
}

void feedbackPanel(const ui::SubWindow &feedback, const Backend &backend) {
  const auto &saved = backend.saved;
  feedback.set.title("VALUES & CONDITIONAL CONTENT");

  auto message = feedback.readout();
  message.set.title("Application message");
  message.set.value(backend.project.message);

  auto help = feedback.text();
  help.set.value("Click Add numbers to calculate the sum. The two inputs are saved between sessions. "
                 "The result is temporary. Invalid input turns red and returns to its last valid value.");
  help.set.visible(saved.details);

  auto notes = feedback.textArea();
  notes.set.title("Project notes");
  notes.set.value(saved.notes);

  auto update = feedback.button();
  update.set.title("Update message");
  update.set.onClick(backend.project.updateMessage);
}

void controlsPage(const ui::MainWindow &page, const Backend &backend) {
  const auto panels = gui::layout<layout::Controls>(page);
  inputsPanel(panels.inputs, backend);
  feedbackPanel(panels.feedback, backend);
}

// 02 — Both catalogue views and the selected cards use the same editor.
ui::RecordEditor itemDialog(const ui::Workspace &workspace) {
  auto editor = workspace.recordEditor();
  editor.set.title("Edit item");
  auto item = editor.get.value();

  auto name = editor.textInput();
  name.set.title("Title");
  name.set.value(item.title);

  auto description = editor.textArea();
  description.set.title("Description");
  description.set.value(item.description);

  auto save = editor.button();
  save.set.title("Save");
  save.set.onClick(editor.act.save());

  auto cancel = editor.button();
  cancel.set.title("Cancel");
  cancel.set.onClick(editor.act.cancel());

  return editor;
}

ui::SuperList cataloguePanel(const ui::SubWindow &compose, const Backend &backend, const ui::RecordEditor &editor) {
  const auto &saved = backend.saved;
  compose.set.title("CATALOGUE & SELECTED ITEMS");

  auto columns = compose.columns();
  auto left = columns.column();

  auto available = left.standardList();
  available.set.title("AVAILABLE ITEMS");
  available.set.model(saved.catalogue);
  available.set.searchable();
  available.set.multiSelect();
  available.set.draggable();
  available.set.deletable();
  available.set.confirmRemoval();
  available.set.rightDescriptor(gui::descriptor("Priority:", fields::priority, {}, "Normal"));
  available.set.onAdd(backend.project.createItem);
  available.set.onEdit(editor);

  auto right = columns.column();

  auto chosen = right.superList();
  chosen.set.title("SELECTED ITEMS");
  chosen.set.model(saved.chosen);
  chosen.set.rightDescriptor(gui::descriptor("Priority:", fields::priority));
  chosen.set.fieldTitles({{fields::duration.name, "Duration"}, {fields::label.name, "Label"}});
  chosen.set.addable(false);
  chosen.set.deletable();
  chosen.set.confirmRemoval();
  chosen.set.onEdit(editor);

  auto add = left.button();
  add.set.title("Add selected →");
  add.set.onClick(available.act.copyTo(chosen));

  auto remove = right.button();
  remove.set.title("Remove selected");
  remove.set.onClick(chosen.act.remove());

  return chosen;
}

void listsPage(const ui::MainWindow &page, const Backend &backend, const ui::RecordEditor &editor) {
  const auto panels = gui::layout<layout::Lists>(page);
  auto chosen = cataloguePanel(panels.compose, backend, editor);

  const auto &help = panels.listHelp;
  help.set.title("LIST INTERACTIONS");
  help.set.collapsed(false);

  auto count = help.readout();
  count.set.title("Selected cards");
  count.set.value(chosen.get.selectedCount());
  count.set.precision(0);

  auto shortcuts = help.text();
  shortcuts.set.value("Use Ctrl or Shift to select multiple items, Ctrl+A to select all, and Ctrl+C/V to copy "
                      "and paste. Drag cards to reorder or copy from the catalogue. "
                      "Right-click a card for more actions.");

  auto removal = help.text();
  removal.set.value("Remove selected deletes cards immediately. Drag a card outside the list to preview removal "
                    "and confirm or cancel.");

  auto duplicate = help.button();
  duplicate.set.title("Duplicate selected cards");
  duplicate.set.onClick(chosen.act.duplicate());
}

// 03 — Compare static curves with batches from the live generator.
void chartPanels(const layout::Charts &panels, const showcase::Charts &charts) {
  const auto &curves = panels.curves;
  curves.set.title("STATIC DATA · TWO SERIES");

  auto plot = curves.plot();
  plot.set.title("Reference curves");
  plot.set.model({{charts.reference, "textBright"}, {charts.comparison, "neonViolet"}});
  plot.set.yLabel("Amplitude");

  const auto &stream = panels.stream;
  stream.set.title("STREAMING DATA");

  auto signal = stream.rollingPlot();
  signal.set.title("Live generated signal");
  signal.set.data(charts.samples, showcase::toPoint);
  signal.set.running(charts.running);
  signal.set.resetOn(charts.cleared);
  signal.set.minimumSpan(2);
  signal.set.xLabel("Time (s)");
  signal.set.yLabel("Amplitude");
}

void chartsPage(const ui::MainWindow &page, const showcase::Charts &charts) {
  const auto panels = gui::layout<layout::Charts>(page);
  chartPanels(panels, charts);

  const auto &actions = panels.actions;
  actions.set.title("DATA ACTIONS");

  auto buttons = actions.row();

  auto start = buttons.button();
  start.set.title("Start stream");
  start.set.onClick(charts.start);

  auto stop = buttons.button();
  stop.set.title("Stop stream");
  stop.set.onClick(charts.stop);

  auto clear = buttons.button();
  clear.set.title("Clear plot");
  clear.set.onClick(charts.clear);

  auto meanSquare = actions.readout();
  meanSquare.set.title("Backend mean square");
  meanSquare.set.value(charts.meanSquare);

  auto calculate = actions.button();
  calculate.set.title("Calculate in background");
  calculate.set.onClick(charts.meanSquare);
}

// 04 — The engine supplies Cancel and restores the dialog's values and list on cancellation.
ui::OverlappingWindow projectDialog(const ui::Workspace &workspace, const Backend &backend,
                                    const ui::RecordEditor &editor) {
  const auto &saved = backend.saved;
  auto dialog = workspace.overlappingWindow();
  dialog.set.title("Edit project");

  auto name = dialog.textInput();
  name.set.title("Project name");
  name.set.value(saved.name);

  auto notes = dialog.textArea();
  notes.set.title("Notes");
  notes.set.value(saved.notes);

  auto mode = dialog.dropdown();
  mode.set.title("Mode");
  mode.set.choices(modes);
  mode.set.value(saved.choice);

  auto items = dialog.standardList();
  items.set.title("ITEMS");
  items.set.model(saved.catalogue);
  items.set.retainSelection();
  items.set.rightDescriptor(gui::descriptor("Priority:", fields::priority));
  items.set.deletable();
  items.set.confirmRemoval();
  items.set.draggable(false);
  items.set.onAdd(backend.project.createItem);
  items.set.onEdit(editor);

  auto save = dialog.button();
  save.set.title("Save");
  save.set.onClick(dialog.act.saveAndClose());

  return dialog;
}

void dialogsPanel(const ui::SubWindow &dialogs, const ui::OverlappingWindow &dialog) {
  dialogs.set.title("OVERLAPPING WINDOWS");

  auto intro = dialogs.text();
  intro.set.value("Edit the same project as in workflow 01. Add an item to the shared catalogue, "
                  "then try Cancel to restore the previous values and items.");

  auto open = dialogs.button();
  open.set.title("Open editor");
  open.set.onClick(dialog.act.open());
}

void spotlightPanel(const ui::SubWindow &edit, gui::Application &app, const showcase::SavedValues &saved) {
  edit.set.title("EDIT SPOTLIGHT");

  auto fields = edit.highlightField();
  fields.set.title("Editable project settings");

  auto name = fields.textInput();
  name.set.title("Name");
  name.set.value(saved.name);

  auto mode = fields.dropdown();
  mode.set.title("Mode");
  mode.set.choices(modes);
  mode.set.value(saved.choice);

  auto save = edit.button();
  save.set.title("Save settings");
  save.set.onClick(app.act.saveSettings());

  auto highlight = edit.button();
  highlight.set.title("Highlight editable area");
  highlight.set.onClick(app.act.spotlight({fields, save}));
}

void workspacePage(const ui::MainWindow &page, gui::Application &app, const showcase::SavedValues &saved,
                   const ui::OverlappingWindow &dialog) {
  const auto panels = gui::layout<layout::Workspace>(page);
  dialogsPanel(panels.dialogs, dialog);
  spotlightPanel(panels.edit, app, saved);

  const auto &layout = panels.layout;
  layout.set.title("LAYOUT & PERSISTENCE");

  auto layoutTips = layout.text();
  layoutTips.set.value("Resize either sidebar, drag the gaps between subwindows, or close a subwindow "
                       "with its chevron. Settings lets you reset the layout separately from saved project data.");

  auto saveNow = layout.button();
  saveNow.set.title("Save now");
  saveNow.set.onClick(app.act.saveSettings());

  const auto &split = panels.split;
  split.set.title("HORIZONTAL PANELS");

  auto splitTips = split.text();
  splitTips.set.value("This row has two panels. Drag the gap to resize them horizontally. "
                      "Narrow layouts keep their contents usable with internal scrolling.");

  auto exitOnCollapse = split.checkbox();
  exitOnCollapse.set.title("Exit when this panel collapses");
  exitOnCollapse.set.defaultValue(false);
  app.set.onTrue(split.get.collapsed() && exitOnCollapse.get.value(), app.act.exit());
}

void explorerItems(const ui::Explorer &explorer, const ui::OverlappingWindow &dialog, const layout::Workflows &pages) {
  const auto tree = gui::layout<layout::Explorer>(explorer);
  tree.projects.set.title("Projects");

  tree.current.set.title("Current project");

  auto openControls = tree.current.action();
  openControls.set.title("Open controls");
  openControls.set.onClick(pages.controls.act.activate());

  auto editProject = tree.current.action();
  editProject.set.title("Edit project");
  editProject.set.onClick(dialog.act.open());

  tree.example.set.title("Example project");

  auto viewWorkspace = tree.example.action();
  viewWorkspace.set.title("View workspace");
  viewWorkspace.set.onClick(pages.workspace.act.activate());

  tree.datasets.set.title("Datasets");

  tree.curves.set.title("Reference curves");

  auto viewCharts = tree.curves.action();
  viewCharts.set.title("View charts");
  viewCharts.set.onClick(pages.charts.act.activate());

  tree.stream.set.title("Generated signal");

  auto openStream = tree.stream.action();
  openStream.set.title("Open streaming view");
  openStream.set.onClick(pages.charts.act.activate());

  tree.items.set.title("Items");

  tree.catalogue.set.title("Item catalogue");

  auto openLists = tree.catalogue.action();
  openLists.set.title("Open lists");
  openLists.set.onClick(pages.lists.act.activate());
}

void defineShowcase(gui::Application &app, Backend &backend) {
  ui::Workspace workspace(app);
  auto navigator = workspace.workflowNavigator();
  navigator.set.title("Workflow Navigator");

  auto explorer = workspace.explorer();
  explorer.set.title("Explorer");

  auto settings = navigator.button();
  settings.set.title("Settings");
  settings.set.onClick(navigator.act.openSettings());

  auto exitButton = navigator.button();
  exitButton.set.title("Exit");
  exitButton.set.onClick(app.act.exit());

  const auto pages = gui::layout<layout::Workflows>(navigator);
  pages.controls.set.title("Controls & Calculations");
  pages.lists.set.title("Lists & Composition");
  pages.charts.set.title("Charts & Data");
  pages.workspace.set.title("Dialogs & Workspace");

  auto editor = itemDialog(workspace);
  auto dialog = projectDialog(workspace, backend, editor);
  controlsPage(pages.controls, backend);
  listsPage(pages.lists, backend, editor);
  chartsPage(pages.charts, backend.charts);
  workspacePage(pages.workspace, app, backend.saved, dialog);
  explorerItems(explorer, dialog, pages);
  app.set.status("Welcome · four workflows, one reusable engine");
}
} // namespace

int main(int argc, char **argv) {
  gui::Application app;
  app.set.title("My GUI · Engine Showcase");
  app.set.styling(MYGUI_STYLE_DIRECTORY);
  return app.run(argc, argv, defineShowcase);
}
