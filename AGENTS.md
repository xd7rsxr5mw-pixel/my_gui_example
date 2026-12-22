# my_gui_example development notes

This is the four-workflow Windows and Linux showcase for [my_gui_engine 1.1.0](gui_engine/CHANGELOG.md). Use C++23 and Qt 6.9+. Work in the example project. The sibling Tindeq UI project is a read-only reference.

## Responsibilities

- [showcase.cpp](gui_src/showcase.cpp) declares the workspace, workflows and dialog. Keep one function per page and one command per element. Use each handle's `.opt`, `.bind` and `.skills`. Let the engine generate control IDs. Keep workflow routes, layout keys and record identities stable.
- [Bindings](gui_src/bindings/) own the connection between application state, models and callbacks. Capture handles by value and read their current values when an action runs. Keep calculations in the Qt-free [backend](backend/).
- [Styling](gui_src/styling/) supplies the four JSON files. Keep production QML, rendering, reusable behavior and generic tests inside the independent [engine](gui_engine/AGENTS.md).
- Preserve the `my_gui.showcase` application ID and existing storage keys. Use isolated data roots for automated runs.

## Edit and verify

- Inspect the public headers first and use `apply_patch` on source files. Leave generated QML and deployed copies alone.
- Keep the engine checkout and pin unchanged during ordinary example work. Never fetch dependencies during configure or build. For an explicit engine update, follow [the integration guide](docs/GIT_INTEGRATION.md).
- Follow the [build](README.md#build-and-run) and [test](README.md#test-and-edit) instructions. Verify application startup, saved projects and editor diagnostics after API or styling changes.
- Keep Release executables and runtime assets in `build/`, development builds in `.generated/` and [example test](gui_testing/) output in `gui_testing/.artifacts/`.
