#include "bindings/bindings.hpp"
#include <mygui/gui.hpp>
#include <string>
#include <vector>

namespace {
namespace ui = gui::ui;

const std::vector<std::string> modes{"Standard", "Detailed", "Compact"};

// 01 — Share the same project fields with the editor in workflow 04.
void inputsPanel(const ui::MainWindow &page, const showcase::Bindings &bind) {
  auto inputs = page.subWindow();
  inputs.set.title("INPUTS & ACTIONS");

  auto columns = inputs.columns();
  auto form = columns.column();

  auto name = form.textInput();
  name.set.title("Project name");
  name.set.value(bind.name);

  auto mode = form.dropdown();
  mode.set.title("Mode");
  mode.set.choices(modes);
  mode.set.value(bind.choice);

  auto details = form.checkbox();
  details.set.title("Show additional information");
  details.set.value(bind.details);

  auto right = columns.column();
  auto calculation = right.highlightField();
  calculation.set.title("Calculator");

  auto first = calculation.numberInput();
  first.set.title("First number");
  first.set.value(bind.first);

  auto second = calculation.numberInput();
  second.set.title("Second number");
  second.set.value(bind.second);

  auto add = calculation.button();
  add.set.title("Add numbers");
  add.set.onClick(bind.add());
  add.set.primary();

  auto result = calculation.readout();
  result.set.title("Result");
  result.set.value(bind.sum);
  result.set.precision(6);
}

void feedbackPanel(const ui::MainWindow &page, const showcase::Bindings &bind) {
  auto feedback = page.subWindow();
  feedback.set.title("VALUES & CONDITIONAL CONTENT");

  auto message = feedback.readout();
  message.set.title("Application message");
  message.set.value(bind.message);

  auto help = feedback.text();
  help.set.value("Click Add numbers to calculate the sum. The two inputs are saved between sessions. "
                 "The result is temporary. Invalid input turns red and returns to its last valid value.");
  help.set.visible(bind.details);

  auto notes = feedback.textArea();
  notes.set.title("Project notes");
  notes.set.value(bind.notes);

  auto update = feedback.button();
  update.set.title("Update message");
  update.set.onClick(bind.updateMessage());
}

void controlsPage(const ui::MainWindow &page, const showcase::Bindings &bind) {
  inputsPanel(page, bind);
  feedbackPanel(page, bind);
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

ui::SuperList cataloguePanel(const ui::MainWindow &page, const showcase::Bindings &bind,
                             const ui::RecordEditor &editor) {
  auto compose = page.subWindow();
  compose.set.title("CATALOGUE & SELECTED ITEMS");

  auto columns = compose.columns();
  auto left = columns.column();

  auto available = left.standardList();
  available.set.title("AVAILABLE ITEMS");
  available.set.model(bind.catalogue);
  available.set.searchable();
  available.set.multiSelect();
  available.set.draggable();
  available.set.deletable();
  available.set.confirmRemoval();
  available.set.rightDescriptor({.label = "Priority:", .key = "descriptorValue", .suffix = "", .fallback = "Normal"});
  available.set.onAdd(bind.createItem());
  available.set.onEdit(editor);

  auto right = columns.column();

  auto chosen = right.superList();
  chosen.set.title("SELECTED ITEMS");
  chosen.set.model(bind.chosen);
  chosen.set.rightDescriptor({.label = "Priority:", .key = "descriptorValue"});
  chosen.set.fieldTitles({{"duration", "Duration"}, {"label", "Label"}});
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

void listsPage(const ui::MainWindow &page, const showcase::Bindings &bind, const ui::RecordEditor &editor) {
  auto chosen = cataloguePanel(page, bind, editor);

  auto help = page.subWindow();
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

// 03 — Static curves and a live stream share the same application bindings.
void chartPanels(const ui::MainWindow &page, const showcase::Bindings &bind) {
  auto curves = page.subWindow();
  curves.set.title("STATIC DATA · TWO SERIES");

  auto plot = curves.plot();
  plot.set.title("Reference curves");
  plot.set.model({{bind.reference, "textBright"}, {bind.comparison, "neonViolet"}});
  plot.set.yLabel("Amplitude");

  auto stream = page.subWindow();
  stream.set.title("STREAMING DATA");

  auto signal = stream.plot();
  signal.set.title("Live generated signal");
  signal.set.model({{bind.live, "textBright"}});
  signal.set.rolling();
  signal.set.xLabel("Time (s)");
  signal.set.yLabel("Amplitude");
}

void chartsPage(const ui::MainWindow &page, const showcase::Bindings &bind) {
  chartPanels(page, bind);

  auto actions = page.subWindow();
  actions.set.title("DATA ACTIONS");

  auto buttons = actions.row();

  auto start = buttons.button();
  start.set.title("Start stream");
  start.set.onClick(bind.startStream());

  auto stop = buttons.button();
  stop.set.title("Stop stream");
  stop.set.onClick(bind.stopStream());

  auto clear = buttons.button();
  clear.set.title("Clear plot");
  clear.set.onClick(bind.clearPlot());

  auto meanSquare = actions.readout();
  meanSquare.set.title("Backend mean square");
  meanSquare.set.value(bind.meanSquare);

  auto calculate = actions.button();
  calculate.set.title("Calculate in background");
  calculate.set.onClick(bind.calculateMeanSquare());
}

// 04 — The engine supplies Cancel and restores the dialog's values and list on cancellation.
ui::OverlappingWindow projectDialog(const ui::Workspace &workspace, const showcase::Bindings &bind,
                                    const ui::RecordEditor &editor) {
  auto dialog = workspace.overlappingWindow();
  dialog.set.title("Edit project");

  auto name = dialog.textInput();
  name.set.title("Project name");
  name.set.value(bind.name);

  auto notes = dialog.textArea();
  notes.set.title("Notes");
  notes.set.value(bind.notes);

  auto mode = dialog.dropdown();
  mode.set.title("Mode");
  mode.set.choices(modes);
  mode.set.value(bind.choice);

  auto items = dialog.standardList();
  items.set.title("ITEMS");
  items.set.model(bind.catalogue);
  items.set.retainSelection();
  items.set.rightDescriptor({.label = "Priority:", .key = "descriptorValue"});
  items.set.deletable();
  items.set.confirmRemoval();
  items.set.draggable(false);
  items.set.onAdd(bind.createItem());
  items.set.onEdit(editor);

  auto save = dialog.button();
  save.set.title("Save");
  save.set.onClick(dialog.act.saveAndClose());

  return dialog;
}

void dialogsPanel(const ui::MainWindow &page, const ui::OverlappingWindow &dialog) {
  auto dialogs = page.subWindow();
  dialogs.set.title("OVERLAPPING WINDOWS");

  auto intro = dialogs.text();
  intro.set.value("Edit the same project as in workflow 01. Add an item to the shared catalogue, "
                  "then try Cancel to restore the previous values and items.");

  auto open = dialogs.button();
  open.set.title("Open editor");
  open.set.onClick(dialog.act.open());
}

void spotlightPanel(const ui::MainWindow &page, gui::Application &app, const showcase::Bindings &bind) {
  auto edit = page.subWindow();
  edit.set.title("EDIT SPOTLIGHT");

  auto fields = edit.highlightField();
  fields.set.title("Editable project settings");

  auto name = fields.textInput();
  name.set.title("Name");
  name.set.value(bind.name);

  auto mode = fields.dropdown();
  mode.set.title("Mode");
  mode.set.choices(modes);
  mode.set.value(bind.choice);

  auto save = edit.button();
  save.set.title("Save settings");
  save.set.onClick(app.act.saveSettings());

  auto highlight = edit.button();
  highlight.set.title("Highlight editable area");
  highlight.set.onClick(app.act.spotlight({fields, save}));
}

void workspacePage(const ui::MainWindow &page, gui::Application &app, const showcase::Bindings &bind,
                   const ui::OverlappingWindow &dialog, const ui::WorkflowNavigator &navigator) {
  dialogsPanel(page, dialog);
  spotlightPanel(page, app, bind);

  auto row = page.subWindowRow();

  auto layout = row.subWindow();
  layout.set.title("LAYOUT & PERSISTENCE");

  auto layoutTips = layout.text();
  layoutTips.set.value("Resize either sidebar, drag the gaps between subwindows, or close a subwindow "
                       "with its chevron. Settings lets you reset the layout separately from saved project data.");

  auto saveNow = layout.button();
  saveNow.set.title("Save now");
  saveNow.set.onClick(app.act.saveSettings());

  auto split = row.subWindow();
  split.set.title("HORIZONTAL PANELS");

  auto splitTips = split.text();
  splitTips.set.value("This row has two panels. Drag the gap to resize them horizontally. "
                      "Narrow layouts keep their contents usable with internal scrolling.");

  auto exitOnCollapse = split.checkbox();
  exitOnCollapse.set.title("Exit when this panel collapses");
  exitOnCollapse.set.value(app.value(false));
  app.set.onTrue(split.get.collapsed() && exitOnCollapse.get.value(), navigator.act.exit());
}

void explorerItems(const ui::Explorer &explorer, const ui::OverlappingWindow &dialog, const ui::MainWindow &controls,
                   const ui::MainWindow &lists, const ui::MainWindow &charts, const ui::MainWindow &workspace) {
  auto projects = explorer.category();
  projects.set.title("Projects");

  auto project = projects.item();
  project.set.title("Current project");

  auto openControls = project.action();
  openControls.set.title("Open controls");
  openControls.set.onClick(controls.act.activate());

  auto editProject = project.action();
  editProject.set.title("Edit project");
  editProject.set.onClick(dialog.act.open());

  auto example = projects.item();
  example.set.title("Example project");

  auto viewWorkspace = example.action();
  viewWorkspace.set.title("View workspace");
  viewWorkspace.set.onClick(workspace.act.activate());

  auto datasets = explorer.category();
  datasets.set.title("Datasets");

  auto curves = datasets.item();
  curves.set.title("Reference curves");

  auto viewCharts = curves.action();
  viewCharts.set.title("View charts");
  viewCharts.set.onClick(charts.act.activate());

  auto stream = datasets.item();
  stream.set.title("Generated signal");

  auto openStream = stream.action();
  openStream.set.title("Open streaming view");
  openStream.set.onClick(charts.act.activate());

  auto items = explorer.category();
  items.set.title("Items");

  auto catalogue = items.item();
  catalogue.set.title("Item catalogue");

  auto openLists = catalogue.action();
  openLists.set.title("Open lists");
  openLists.set.onClick(lists.act.activate());
}
} // namespace

int main(int argc, char **argv) {
  gui::Application app;
  app.set.title("My GUI · Engine Showcase");
  app.set.styling(MYGUI_STYLE_DIRECTORY);

  const showcase::Bindings bind(app);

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
  exitButton.set.onClick(navigator.act.exit());

  auto controls = navigator.mainWindow();
  controls.set.title("Controls & Calculations");

  auto lists = navigator.mainWindow();
  lists.set.title("Lists & Composition");

  auto charts = navigator.mainWindow();
  charts.set.title("Charts & Data");

  auto dialogs = navigator.mainWindow();
  dialogs.set.title("Dialogs & Workspace");

  auto editor = itemDialog(workspace);
  auto dialog = projectDialog(workspace, bind, editor);
  controlsPage(controls, bind);
  listsPage(lists, bind, editor);
  chartsPage(charts, bind);
  workspacePage(dialogs, app, bind, dialog, navigator);
  explorerItems(explorer, dialog, controls, lists, charts, dialogs);
  app.set.status("Welcome · four workflows, one reusable engine");
  return app.run(argc, argv);
}
