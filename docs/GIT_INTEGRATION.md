# Using the engine submodule

[my_gui_example](../README.md) owns its workflows, backend integrations, styling, backend and application tests. [my_gui_engine](../gui_engine/README.md) owns the C++ API, QML, reusable controls and generic tests. Each consuming project records its own engine commit.

## Get the example

A new checkout needs read access to both repositories.

```sh
git clone --recurse-submodules git@github.com:xd7rsxr5mw-pixel/my_gui_example.git
cd my_gui_example
```

After pulling changes to the parent, inspect the engine working tree first. Preserve any local work before restoring the recorded revision.

```sh
git -C gui_engine status --short
git submodule update --init --recursive
git submodule status
```

[.gitmodules](../.gitmodules) declares the SSH URL and the branch used for deliberate updates. A normal submodule update checks out the recorded commit, often in detached HEAD state. The [CI workflow](../.github/workflows/ci.yml) also needs read access to the engine.

## Adopt an engine update

1. Review the [engine changelog](../gui_engine/CHANGELOG.md) and [CMake helpers](../gui_engine/cmake/MyGuiApplication.cmake). The showcase uses `my_gui_add_application` and `my_gui_enable_fast_build`. The GUI requires C++26 reflection and engine 3.1.0 or later in the 3.x series.
2. With a clean submodule, fetch and check out the intended revision. For example, `git -C gui_engine fetch origin` followed by `git -C gui_engine switch --detach origin/main` selects the fetched main branch tip.
3. Build the app and run the [integration tests](../README.md#test-and-edit). Check the saved-project test before adopting changes to data keys or layout persistence.
4. Review `git diff --submodule=log`. Record the tested `gui_engine` pointer together with any necessary example updates. Make sure that engine revision is available to other developers before sharing the parent change.

To roll back, restore the previous application revision and its recorded submodule together. Keep local changes safe before switching revisions.

## Prepare a showcase release

1. Set the showcase version in the root [CMakeLists.txt](../CMakeLists.txt). This also sets the Windows file and product versions. Update the [showcase changelog](../CHANGELOG.md) and [README](../README.md) with the tested engine version.
2. Run the [application and engine tests](../README.md#test-and-edit) and verify that the packaged application launches with isolated settings.
3. Check `git submodule status` before publishing. A leading `+` means the checked-out engine differs from the recorded revision. Include the tested engine pointer in the showcase commit.
4. Include the matching `gui_engine/` sources when distributing a standalone source ZIP. A Git archive of the parent alone omits submodule files.

## Try another checkout without changing the pin

Use a separate build directory from the application root. In PowerShell with UCRT64 first on `Path`, run

```powershell
cmake --preset windows-tests -B gui_testing/.artifacts/cmake/local-engine -DMYGUI_ENGINE_SOURCE_DIR=C:/path/to/gui_engine
cmake --build gui_testing/.artifacts/cmake/local-engine --parallel 4
ctest --test-dir gui_testing/.artifacts/cmake/local-engine --output-on-failure
```

Rebuild the regular test preset afterward to refresh the editor's test compilation database.

## Reuse the engine

Add the engine directly to each new application with `git submodule add git@github.com:xd7rsxr5mw-pixel/my_gui_engine.git gui_engine`. Follow [the CMake example](../gui_engine/README.md#add-the-engine-to-an-application) and keep the application's own declarations, styling and backend in its repository.

The parent tracks `.gitmodules` and the engine commit. Generated output stays in `.generated/`, `gui_testing/.artifacts/` and `build/`. Keep local presets and application data outside version control.
