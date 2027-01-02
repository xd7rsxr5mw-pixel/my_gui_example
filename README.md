# my_gui_example

**[Showcase 1.2.1](CHANGELOG.md)** · Built with [my_gui_engine 3.1.0](gui_engine/CHANGELOG.md#upgrading-from-30).

Start in [showcase.cpp](gui_src/showcase.cpp). `main` sets the title and theme and calls `app.run(argc, argv, defineShowcase)`. The engine infers `showcase::Backend` from the second parameter of `defineShowcase`, creates it once and passes it to the screen. See the [GUI source best practices](gui_src/BEST_PRACTICES.md) when adding controls or connecting services.

| Where | Responsibility |
| --- | --- |
| [showcase.cpp](gui_src/showcase.cpp) | Declare the four workflows, controls, dialogs and actions. |
| [layout.hpp](gui_src/layout.hpp) | Group the persistent workflow, panel and Explorer handles by parent. |
| [GUI integrations](gui_src/backend/backend.hpp) | Connect the calculator, project and charts to the screen. Declare shared saved values and lists. |
| [backend](backend/) | Calculate results and generate samples in ordinary C++23. |
| [gui_engine](gui_engine/README.md#api-map) | Render controls, manage interaction, run commands and store settings. |

| Workflow | Function | Try it |
| --- | --- | --- |
| 01 Controls & Calculations | `controlsPage` | Edit the numbers, press **Add numbers** and toggle the help text. |
| 02 Lists & Composition | `listsPage`, `itemDialog` | Right-click an item to edit it. Select several items with Ctrl or Shift, drag them into Selected Items and expand the grouped card. |
| 03 Charts & Data | `chartsPage` | Compare two curves, start the live signal and calculate the mean square of a sample signal in the background. |
| 04 Dialogs & Workspace | `workspacePage`, `projectDialog` | Change the project shared with 01, try Cancel, then highlight the editable area. In Horizontal Panels, opt in to exiting on collapse. |

Press 1–4 to navigate. Activating the current workflow again restores its initial panel layout. Drag the gaps to resize panels and sidebars. The Explorer opens workflows and the project editor.

## Build and run

Use CMake 3.30+, Ninja, GCC 16.1+ with matching libstdc++ and Qt 6.9+ with QML, Quick and Quick Controls 2. CMake checks C++26 reflection support and enables it for the GUI. Building the application needs no Python generators.

For a Git checkout, initialize the [engine submodule](docs/GIT_INTEGRATION.md). This version requires engine 3.1.0 or later in the 3.x series. To run the Windows release, open `my_gui_showcase.exe` and keep the runtime DLLs, Qt folders and `styling/` beside it.

### Windows

The presets use MSYS2 UCRT64 at `C:\msys64\ucrt64`. Install GCC 16.1 or later, CMake, Ninja, Qt Base, Qt Declarative and Qt Tools from that toolchain. From the project root in PowerShell, run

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

For live warnings in VS Code **Problems**, install [MyGui Diagnostics 0.2.3 or later](gui_engine/tools/vscode/README.md). Older analyzers can flag valid rolling plots and input defaults. **CMake: Build** checks saved declarations in Debug and Release. Look in **Output → CMake/Build** for build warnings. For interaction warnings, launch **Showcase (Terminal)** with F5 using `windows-dev`.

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

In workflow 01 the inputs share `saved.first` and `saved.second`. The [calculator integration](gui_src/backend/backend.hpp) connects them to [Calculator::add](backend/calculator.cpp). The same calculation handle provides the click action and the result.

```cpp
auto first = calculation.numberInput();
first.set.title("First number");
first.set.value(saved.first);

auto second = calculation.numberInput();
second.set.title("Second number");
second.set.value(saved.second);

auto add = calculation.button();
add.set.title("Add numbers");
add.set.onClick(backend.calculator.sum);

auto result = calculation.readout();
result.set.title("Result");
result.set.value(backend.calculator.sum);
```

The first click reads the current numbers, calls the backend and publishes the sum. Changing an input leaves the last result visible until the next click. Only the inputs are saved.

### Add a backend operation

1. Implement and test the operation in [backend](backend/). Keep this library independent of Qt and MyGui.
2. In [gui_src/backend](gui_src/backend/backend.hpp), expose a function as `BackendOperation<void>` for an action or `BackendOperation<T>` for a result of type `T`. Add each integration to `Backend` as a public member by value.
3. Pass the operation to `.set.onClick(...)` in [showcase.cpp](gui_src/showcase.cpp). For a result, pass the same handle to the readout's `.set.value(...)`.

In workflow 03, the [integration](gui_src/backend/backend.cpp) calls `meanSquare.set.asynchronous()` so **Calculate in background** runs on a worker. The button is disabled while it runs. The readout shows the last successful result.

The [signal generator](backend/signal.cpp) sends sample batches and clear notifications through `BackendEvent`. A `BackendReading<bool>` follows its running state. The [rolling plot](gui_engine/README.md#live-plots) connects each input separately.

```cpp
signal.set.data(charts.samples, showcase::toPoint);
signal.set.running(charts.running);
signal.set.resetOn(charts.cleared);
```

**Stop stream** freezes the trace. **Clear plot** removes its history. **Start stream** begins a fresh trace. See the [backend capability guide](gui_engine/README.md#choose-a-backend-capability) for other ways to connect a service.

## Declare a control

Create the control on its parent. The returned handle exposes the settings, live properties and commands it supports. In workflow 02, a button can follow a list's selection and reveal the selected row on demand.

```cpp
auto available = left.standardList();
available.set.title("AVAILABLE ITEMS");
available.set.model(saved.catalogue);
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
app.set.onTrue(split.get.collapsed() && exitOnCollapse.get.value(), app.act.exit());
```

Read the [engine guide](gui_engine/README.md#set-get-and-act) for live properties and [event rules](gui_engine/README.md#react-to-a-change). The [list guide](gui_engine/LISTS.md#editing-local-records) explains record identity, saving an edit and rolling back changes inside a parent dialog.

New items start with Normal priority and a duration of 7. Both lists use the same [typed fields](gui_src/backend/backend.hpp) and record kind `items`. `available.act.copyTo(chosen)` copies records with fresh IDs. The button stays disabled until a row is selected. The count readout follows `chosen.get.selectedCount()` automatically.

Right-click a catalogue item and choose **Remove** to request deletion. Confirming removes the originals and leaves existing copies intact. Dragging a card outside also asks for confirmation. **Remove selected** removes selected cards immediately.

## Styling and saved data

Edit [the four JSON files](gui_src/styling/) for colors, layout, typography and interaction timing. Debug watches that folder. Release watches `styling/` beside the executable. Invalid edits leave the last valid theme active.

The [build configuration](CMakeLists.txt) keeps the application ID `my_gui.showcase` independent of `app.set.title(...)`. By default, `app.ini` lives in `%APPDATA%\MyGui\my_gui.showcase` on Windows or `$XDG_DATA_HOME/MyGui/my_gui.showcase` on Linux. Settings can move the data folder. The original location keeps a `settings-location.ini` pointer.

Declare persistent fields in [SavedValues](gui_src/backend/backend.hpp). The backend group calls `app.saved<SavedValues>()` once. The engine reflects the member names into `Values/` and `Models/` in the INI file. For example, `first = app.savedValue(2.0)` uses 2 only when no value has been saved. Enter 222 and reopen the project to see 222 again.

Use `field.set.value(saved.name)` for a shared value or `field.set.defaultValue(saved.name)` for an independent draft. The latter requires an explicit save action. See [saved fields](gui_engine/README.md#saved-fields).

Settings resets layout, preferences and project data independently. **Reset preferences** restores the help checkbox. **Reset saved data** asks for confirmation before replacing the project fields, calculator inputs and both lists with their defaults. If another instance has changed the file, the engine refuses to overwrite it. Reopen the project to load the latest version.

The engine saves window sizes, panel positions and Explorer sections. Keep the parents and member names in [layout.hpp](gui_src/layout.hpp) stable. The old panel name `static` is a C++ keyword, so `Charts::storedNames` maps `curves` to that saved name. See [layout identity](gui_engine/README.md#identity-and-test-lookups).

Use `--data-root <folder>` for isolated data, `--no-persist` to skip settings reads and writes, `--styles <folder>` to try another theme, and `--quit-after <milliseconds>` for startup checks.

## Test and edit

Install Qt Test and Qt Quick Test. Build the matching test preset once to generate test imports and compiler flags.

```sh
cmake --preset windows-tests
cmake --build --preset windows-tests
ctest --preset windows --output-on-failure
```

Add `-L quick` to CTest for the short suite. On Linux substitute `linux-tests` and `linux`. The [example tests](gui_testing/) cover calculations, backend integrations, startup and saved projects. The [engine tests](gui_engine/gui_testing/) cover reusable behavior. Add `-R '^mygui\.example\.'` to CTest to run only the example checks.

[clangd](.clangd) reads the application commands from `.generated/` and the test commands from `gui_testing/.artifacts/`. [VS Code](.vscode/settings.json) points qmlls at the Windows build directories. On Linux, adjust the qmlls executable and import paths for the Linux presets. With clangd on your path, check completions using `python -B gui_engine/gui_testing/check_completion.py gui_src/showcase.cpp`.
