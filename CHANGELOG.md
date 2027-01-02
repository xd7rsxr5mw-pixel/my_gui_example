# Showcase changelog

The showcase and [GUI engine](gui_engine/CHANGELOG.md) have independent versions.

## 1.2.1 — 2027-01-02

Built with **[my_gui_engine 3.1.0](gui_engine/CHANGELOG.md#upgrading-from-30)** (`769dfb4`).

- The calculator and background mean square each use one `BackendOperation<double>` for the button and its readout. **Calculate in background** stays disabled while the worker runs.
- The live plot connects sample batches, running state and resets separately. The saved-project test now starts, stops and clears the rendered plot.
- Existing project values, lists and panel layouts keep their saved keys. No data migration is needed.

## 1.2.0 — 2027-01-02

Built with **my_gui_engine 3.0.0** (`61d1538`).

- Watch the generated signal in a rolling plot in **Charts & Data**. The time window follows the styling settings.
- Reopen 1.1.0 projects with saved inputs, list entries and panel preferences intact.
- Follow each control from [showcase.cpp](gui_src/showcase.cpp) to the typed [calculator, project and chart integrations](gui_src/backend/backend.hpp). One calculation handle connects the Add button and its readout.
- Use C++26 reflection to register saved values and layouts. The build no longer runs Python registration scripts.

Building from source requires CMake 3.30+, Qt 6.9+ and a compiler with C++26 reflection, such as GCC 16.1 with matching libstdc++. The independent backend remains C++23. Use MyGui Diagnostics 0.2.3 or later for live checks in VS Code.

## 1.1.0 — 2026-12-31

Built with **my_gui_engine 2.0.0** (`43ec716`).

- Edit catalogue items and selected cards in the same editor. Canceling the project dialog also rolls back edits made inside it.
- See the selected card count, duplicate cards and confirm catalogue removals. Copies keep their own identity.
- Try a condition in **Dialogs & Workspace** that exits the app when the horizontal panel collapses. It starts disabled.
- Follow each control from its `.set`, `.get` and `.act` declarations through one `Bindings` class to the C++ backend.
- Build with generated bindings, incremental compilation and declaration checks. The Windows executable reports its showcase version in File Properties.

The application still uses `my_gui.showcase` for storage. Existing project values, lists and saved layout names are preserved. Explorer sizes now follow category IDs. Returning to 1.0.0 may reset those proportions.

Building from source requires Python 3.8+ for the engine's generators.

## 1.0.0

Initial four-workflow showcase with calculations, lists, live plots, dialogs, Explorer and saved settings.
