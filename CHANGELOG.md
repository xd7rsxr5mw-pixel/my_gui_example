# Showcase changelog

The showcase and [GUI engine](gui_engine/CHANGELOG.md) have independent versions.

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
