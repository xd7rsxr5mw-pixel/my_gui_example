# my_gui_example

**[Showcase 1.1.0](CHANGELOG.md)** · Built with [my_gui_engine 2.0.0](gui_engine/CHANGELOG.md)

A four-workflow C++23 application built with [my_gui_engine](gui_engine/README.md). Start in [showcase.cpp](gui_src/showcase.cpp). Its `main` creates the application, shares one `const showcase::Bindings bind(app)` across the screens and starts the event loop.

| Where | Responsibility |
| --- | --- |
| [showcase.cpp](gui_src/showcase.cpp) | Declare the hierarchy, captions, layout and behavior of each screen. |
| [Bindings](gui_src/bindings/bindings.hpp) | Expose live values and return [callbacks](gui_src/bindings/bindings.cpp) that connect the GUI to the backend. |
| [backend](backend/) | Calculate results and supply sample data in ordinary C++. |
| [gui_engine](gui_engine/README.md#api-map) | Render controls, manage interaction, run commands and store settings. |

For development and review, follow the [GUI source practices](gui_src/BEST_PRACTICES.md) and [engine practices](gui_engine/BEST_PRACTICES.md).

| Workflow | Function | Try it |
| --- | --- | --- |
| 01 Controls & Calculations | `controlsPage` | Edit the numbers, press **Add numbers** and toggle the help text. |
| 02 Lists & Composition | `listsPage`, `itemDialog` | Right-click an item to edit it. Select several items with Ctrl or Shift, drag them into Selected Items and expand the grouped card. |
| 03 Charts & Data | `chartsPage` | Compare two curves, start the live signal and calculate the mean square of a sample signal in the background. |
| 04 Dialogs & Workspace | `workspacePage`, `projectDialog` | Change the project shared with 01, try Cancel, then highlight the editable area. In Horizontal Panels, opt in to exiting on collapse. |

Press 1–4 to navigate. Activating the current workflow again restores its initial panel layout. Drag the gaps to resize panels and sidebars. The Explorer opens workflows and the project editor.

## Build and run

Use CMake 3.24+, Ninja, Python 3.8+, a C++23 compiler and Qt 6.9+ with QML, Quick and Quick Controls 2. Python generates the bindings constructor and layout names at build time using only its standard library.

For a Git checkout, initialize the [engine submodule](docs/GIT_INTEGRATION.md). The showcase source ZIP includes the matching engine. For the Windows binary ZIP, extract the entire folder and run `my_gui_showcase.exe`.

### Windows

The presets use MSYS2 UCRT64 at `C:\msys64\ucrt64`. Install GCC, CMake, Ninja, Python 3.8+, Qt Base, Qt Declarative and Qt Tools from that toolchain. From the project root in PowerShell, run

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
cmake --preset windows
cmake --build --preset windows
.\build\windows\my_gui_showcase.exe
```

Keep the entire `build/windows/` folder together. Release checks the executable’s DLL imports, engine QML and deployed runtime after linking. A screen edit normally reuses the existing Qt bundle.

For the fastest edit cycle, configure once with `cmake --preset windows-dev`. With UCRT64 on `Path`, repeat these commands from the project root after saving a change.

```powershell
cmake --build --preset windows-dev
.\.generated\cmake\windows-debug\app\my_gui_showcase.exe
```

For live warnings in VS Code **Problems** install [MyGui Diagnostics](gui_engine/tools/vscode/README.md). **CMake: Build** checks saved declarations in Debug and Release. Look in **Output → CMake/Build** for build warnings. For interaction warnings, launch **Showcase (Terminal)** with F5 using `windows-dev`.

The first build precompiles the engine header. MinGW uses LLVM’s `ld.lld` if available and compatible. To use the default linker, add `-DMYGUI_EXAMPLE_USE_LLD=OFF` when configuring.

### Linux

With Qt available to CMake, run

```sh
cmake --preset linux
cmake --build --preset linux
./build/linux/my_gui_showcase
```

The Linux build uses the installed Qt runtime. Use `linux-dev` for Debug and run `.generated/cmake/linux-debug/app/my_gui_showcase`.

## Follow a button click

The two number inputs share `bind.first` and `bind.second` with the calculator. Calling `bind.add()` creates a callback. Clicking the button runs it.

```cpp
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
```

[`Bindings::add()`](gui_src/bindings/bindings.cpp) captures the handles by value. Each click reads the latest numbers, calls the [plain C++ calculator](backend/calculator.cpp) and writes its result to the readout.

```cpp
gui::Action Bindings::add() const {
  return [a = first, b = second, result = sum] { result.set(backend::add(a.get(), b.get())); };
}
```

The defaults are 2 and 3. If you enter 222 in the first field and reopen the saved project, Add uses 222. The readout is temporary and changes only when you click Add.

### Add a new operation

1. Implement the calculation in [backend](backend/calculator.hpp) and test it independently.
2. Add any shared data to `Bindings`. Return a `gui::Action` from a method. Capture handles by value and read their current contents inside the callback.
3. Connect the button with `button.set.onClick(bind.operation())`. Check that creating the callback leaves state untouched and that a click after editing uses the new input.

For examples of conditional availability and long operations, see `startStream()` and `calculateMeanSquare()` in [bindings.cpp](gui_src/bindings/bindings.cpp). The stream uses a timer. The worker calculates a separate sample signal and returns the result to the GUI thread.

## Declare a control

Create the control on its parent. The returned handle exposes the settings, live properties and commands it supports. In workflow 02, a button can follow a list's selection and reveal the selected row on demand.

```cpp
auto available = left.standardList();
available.set.title("AVAILABLE ITEMS");
available.set.model(bind.catalogue);
available.set.multiSelect();
available.set.onEdit(editor);

auto reveal = left.button();
reveal.set.title("Show selection");
reveal.set.enabled(available.get.selection());
reveal.set.onClick(available.act.revealSelection());
```

- **`.set`** configures the element. Call each setter once.
- **`.get`** reads GUI data. Pass `available.get.selection()` directly to `enabled` so the button updates as selection changes.
- **`.act`** creates a GUI command. Pass it to a handler or call `available.act.revealSelection().execute()` to run it immediately from a callback.

In workflow 04, the **Horizontal Panels** checkbox enables an [event-driven condition](gui_engine/README.md#react-to-a-change). It starts unchecked on every launch. Checking it and then collapsing this panel exits the showcase.

```cpp
app.set.onTrue(split.get.collapsed() && exitOnCollapse.get.value(), navigator.act.exit());
```

Read the [engine guide](gui_engine/README.md#set-get-and-act) for live properties and [event rules](gui_engine/README.md#react-to-a-change). The [list guide](gui_engine/LISTS.md#editing-local-records) explains record identity, saving an edit and rolling back changes inside a parent dialog.

New items start with Normal priority and a duration of 7. The two lists in 02 share the record kind `items`. `available.act.copyTo(chosen)` copies records with fresh IDs. The button stays disabled until a row is selected. The count readout follows `chosen.get.selectedCount()` automatically.

Right-click a catalogue item and choose **Remove** to request deletion. Confirming removes the originals and leaves existing copies intact. Dragging a card outside also asks for confirmation. **Remove selected** removes selected cards immediately.

## Styling and saved data

Edit [the four JSON files](gui_src/styling/) for colors, layout, typography and interaction timing. Debug watches that folder. Release watches `styling/` beside the executable. Invalid edits leave the last valid theme active.

The [build configuration](CMakeLists.txt) keeps the application ID `my_gui.showcase` independent of `app.set.title(...)`. By default, `app.ini` lives in `%APPDATA%\MyGui\my_gui.showcase` on Windows or `$XDG_DATA_HOME/MyGui/my_gui.showcase` on Linux. Settings can move the data folder. The original location keeps a `settings-location.ini` pointer.

Add a field directly to [Bindings](gui_src/bindings/bindings.hpp). The factory determines whether it survives a restart.

```cpp
gui::Value<double> first = app.savedValue(2.0);
gui::Value<double> sum = app.value(0.0);
gui::ListModel chosen = app.savedList(chosenItems(), itemKind);
```

[CMake](gui_src/CMakeLists.txt) generates the constructor from the header. Keep `gui::Application &app;` first. The constructor registers saved fields after all members have initialized. The fields above save as `Values/first` and `Models/chosen`. The default for `first` is `2.0`. A saved number replaces it during startup. The sum is temporary. To rename a member without changing its INI key, use [SAVED_NAMES](gui_engine/README.md#saved-fields).

Settings resets layout, preferences and project data independently. **Reset preferences** restores the help checkbox. **Reset saved data** asks for confirmation before replacing the project fields, calculator inputs and both lists with their defaults. If another instance has changed the file, the engine refuses to overwrite it. Reopen the project to load the latest version.

The engine saves window sizes, panel positions and Explorer sections. Use stable local names such as `auto inputs = page.subWindow();`. See [layout identity](gui_engine/README.md#identity-and-test-lookups) for safe renaming.

Use `--data-root <folder>` for isolated data, `--no-persist` to skip settings reads and writes, `--styles <folder>` to try another theme, and `--quit-after <milliseconds>` for startup checks.

## Test and edit

Install Qt Test and Qt Quick Test. Build the matching test preset once to generate test imports and compiler flags.

```sh
cmake --preset windows-tests
cmake --build --preset windows-tests
ctest --preset windows --output-on-failure
```

Add `-L quick` to CTest for the short suite. On Linux substitute `linux-tests` and `linux`. The [example tests](gui_testing/) cover calculations, bindings, startup and saved projects. The [engine tests](gui_engine/gui_testing/) cover reusable behavior. Add `-R '^mygui\.example\.'` to CTest to run only the example checks.

[clangd](.clangd) reads the application commands from `.generated/` and the test commands from `gui_testing/.artifacts/`. [VS Code](.vscode/settings.json) points qmlls at the Windows build directories. On Linux, adjust the qmlls executable and import paths for the Linux presets. With clangd on your path, check completions using `python -B gui_engine/gui_testing/check_completion.py gui_src/showcase.cpp`.
