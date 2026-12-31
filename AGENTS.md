# my_gui_example development notes

This four-workflow Windows and Linux showcase uses the [engine submodule](gui_engine/README.md). Use C++23, Qt 6.9+ and Python 3.8+ for the build helpers. Work in the example project. The sibling Tindeq UI project is a read-only reference.

## Required practices

Read and follow the [GUI source practices](gui_src/BEST_PRACTICES.md) when developing or reviewing the application. For engine work, follow the [engine instructions](gui_engine/AGENTS.md) and [engine practices](gui_engine/BEST_PRACTICES.md). Check changes against the relevant guide before finishing.

Keep both guides stable. Never update or extend them automatically. If a practice needs to change, explain why and ask the user for approval before editing the guide. Continue independent work under the current practices.

## Responsibilities

- [showcase.cpp](gui_src/showcase.cpp) declares the workspace, workflows and dialogs. Group related declarations in short functions. Create each element on its parent with no arguments. Use `.set` for configuration, `.get` for live properties and `.act` for GUI commands. Reserve `.execute()` for immediate operations. See [condition rules](gui_engine/README.md#react-to-a-change) for actions triggered by changes.
- Share one [Bindings](gui_src/bindings/bindings.hpp) instance as `bind`. Fields hold data and methods return callbacks. Capture handles by value and read their current values when an action runs. Keep calculations in the Qt-free [backend](backend/).
- [Styling](gui_src/styling/) supplies the four JSON files. Keep production QML, rendering, reusable behavior and generic tests inside the independent [engine](gui_engine/AGENTS.md).
- Preserve the `my_gui.showcase` application ID, record identities and [saved keys](README.md#styling-and-saved-data). Let the engine generate control IDs. Use isolated data roots for automated runs.

## Edit and verify

- Inspect the public headers first and use `apply_patch` on source files. Leave generated QML and deployed copies alone.
- Keep engine sources and the pin unchanged during application-only work. Make reusable engine changes when requested. Never fetch dependencies during configure or build. For an explicit engine update, follow [the integration guide](docs/GIT_INTEGRATION.md).
- Follow the [build](README.md#build-and-run) and [test](README.md#test-and-edit) instructions. Verify application startup, saved projects and editor diagnostics after API or styling changes.
- Keep Release executables and runtime assets in `build/`, development builds in `.generated/` and [example test](gui_testing/) output in `gui_testing/.artifacts/`.
