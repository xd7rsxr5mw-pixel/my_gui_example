# my_gui_example

A four-workflow C++23 showcase for [my_gui_engine 1.1.0](gui_engine/CHANGELOG.md). Start in [showcase.cpp](gui_src/showcase.cpp). `main` creates one `gui::ui::Workspace`, declares the four pages in display order and connects the Explorer. Each page has a short function with explicit rows, columns and controls.

| Workflow | Function | Try it |
| --- | --- | --- |
| 01 Controls & Calculations | `controlsPage` | Edit the numbers, press **Add numbers** and toggle the help text. |
| 02 Lists & Composition | `listsPage` | Select several items with Ctrl or Shift, drag them into Selected Items and expand the grouped card. |
| 03 Charts & Data | `chartsPage` | Compare two curves, start the live signal and calculate its mean square in the background. |
| 04 Dialogs & Workspace | `workspacePage`, `projectDialog` | Change the project shared with 01, try Cancel, then highlight the editable area. |

Press 1–4 to navigate. Activating the current workflow again restores its initial panel layout. Drag the gaps to resize panels and sidebars. The Explorer opens workflows and the project editor.

## Build and run

Use CMake 3.24+, Ninja, a C++23 compiler and Qt 6.9+ with QML, Quick and Quick Controls 2. A fresh checkout needs the [engine submodule](docs/GIT_INTEGRATION.md). CMake uses the checkout on disk.

### Windows

The presets use MSYS2 UCRT64 at `C:\msys64\ucrt64`. Install GCC, CMake, Ninja, Qt Base, Qt Declarative and Qt Tools from that toolchain. From the project root in PowerShell, run

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
cmake --preset windows
cmake --build --preset windows
.\build\windows\my_gui_showcase.exe
```

Keep the entire `build/windows/` folder together. It contains the executable, Qt plugins, runtime DLLs and styling. For development, configure and build `windows-dev` and run `.generated/cmake/windows-debug/app/my_gui_showcase.exe` with UCRT64 on `Path`.

### Linux

With Qt available to CMake, run

```sh
cmake --preset linux
cmake --build --preset linux
./build/linux/my_gui_showcase
```

The Linux build uses the installed Qt runtime. Use `linux-dev` for Debug and run `.generated/cmake/linux-debug/app/my_gui_showcase`.

## Follow a button click

[showcase.cpp](gui_src/showcase.cpp) calls `showcase::bindings(app)` once. In `controlsPage`, the calculator uses the returned values and callback.

```cpp
calculation.numberInput("First number", calculator.first);
calculation.numberInput("Second number", calculator.second);
auto add = calculation.button("Add numbers", calculator.add);
add.opt.primary();
calculation.readout("Result", calculator.sum);
```

[`bindCalculator`](gui_src/bindings/bindings.cpp) captures the value handles by value. It reads them when the user clicks, calls the [plain C++ calculator](backend/calculator.cpp) and writes the result back to the readout.

```cpp
auto add = [=] { sum.set(backend.add(first.get(), second.get())); };
```

On a fresh project the first click gives 5. The inputs persist across sessions. The result is temporary.

## Declare a control

Include [`<mygui/gui.hpp>`](gui_engine/include/mygui/gui.hpp). Each factory returns a concrete handle. Type `available.opt.` in the editor to see just the settings for this list.

```cpp
auto available = left.standardList("AVAILABLE ITEMS", lists.catalogue);
available.opt.searchable();
available.opt.multiSelect();
available.opt.draggable();
available.opt.rightDescriptor("Priority:", "priority", "", "Normal");
available.opt.onAdd(lists.create);
```

- **`.opt`** configures the handle. Call each setting once. For example, `help.opt.visible(project.showDetails)` tracks the checkbox.
- **`.bind`** supplies actions and values owned by a particular container. `navigator.button("Settings", navigator.bind.settings)` uses the built-in settings action.
- **`.skills`** acts on an element at runtime. Explorer actions capture a page and call `page.skills.activate()`. The project editor uses `dialog.skills.open()` and `dialog.skills.close()`. The engine provides Cancel and restores the dialog's values and list.

The two lists in 02 share the record kind `items`. A transfer copies the selected records with fresh IDs. Dragging a card outside asks for confirmation. **Remove selected** calls the model directly and removes the selection immediately.

See the [engine guide](gui_engine/README.md) for service-backed panels and [list recipes](gui_engine/LISTS.md) for other list and Explorer configurations.

## Styling and saved data

Edit [the four JSON files](gui_src/styling/) for colors, layout, typography and interaction timing. Debug watches that folder. Release watches `styling/` beside the executable. Invalid edits leave the last valid theme active.

The application ID remains `my_gui.showcase`. By default, `app.ini` lives in `%APPDATA%\MyGui\my_gui.showcase` on Windows or `$XDG_DATA_HOME/MyGui/my_gui.showcase` on Linux. Settings can move the data folder. The original location keeps a `settings-location.ini` pointer.

The window and panel layout saves automatically. Only values and models marked with `.persist()` are saved. Workflow routes and `.opt.persistenceKey(...)` keep layout entries stable across caption changes. When upgrading an older project, panel proportions or collapsed states may reset once. The existing project fields and grouped cards keep their storage keys.

Use `--data-root <folder>` for isolated data, `--no-persist` to skip settings reads and writes, `--styles <folder>` to try another theme, and `--quit-after <milliseconds>` for startup checks.

## Test and edit

Install Qt Test and Qt Quick Test. Build the matching test preset once to generate test imports and compiler flags.

```sh
cmake --preset windows-tests
cmake --build --preset windows-tests
ctest --preset windows --output-on-failure
```

On Linux substitute `linux-tests` and `linux`. The [example tests](gui_testing/) cover calculations, bindings, startup and saved projects. The [engine tests](gui_engine/gui_testing/) cover reusable behavior. Add `-R '^mygui\.example\.'` to CTest to run only the example checks.

[clangd](.clangd) reads the application commands from `.generated/` and the test commands from `gui_testing/.artifacts/`. [VS Code](.vscode/settings.json) points qmlls at the Windows build directories. On Linux, adjust the qmlls executable and import paths for the Linux presets. With clangd on your path, check completions using `python -B gui_engine/gui_testing/check_completion.py gui_src/showcase.cpp`.
