# GUI source best practices

Start in [showcase.cpp](showcase.cpp). Launch with `return app.run(argc, argv, defineShowcase);`. The engine infers [Backend](backend/backend.hpp) from the second parameter of `defineShowcase`, creates it once and calls `defineShowcase(app, backend)`.

## Where code belongs

| Location | Responsibility |
| --- | --- |
| [showcase.cpp](showcase.cpp) | Declare workflows, dialogs, controls, captions and their connections. |
| [layout.hpp](layout.hpp) | Group persistent workflows, panels and Explorer items by parent. |
| [gui_src/backend](backend/) | Connect services to typed GUI handles and declare shared saved values. |
| [backend](../backend/) | Implement calculations, sample generation and business rules independently of Qt and MyGui. |
| [styling](styling/) | Define colors, dimensions, typography and interaction timing. |
| [Engine](../gui_engine/BEST_PRACTICES.md) | Render controls and share behavior such as navigation, list editing and cancellation. |

## Declare a screen

Use short functions to group declarations. Create each control on its parent with no arguments. Give each handle and each `.set` call its own line. Keep callback bodies, Qt code and algorithms out of the screen.

| Intent | Example |
| --- | --- |
| Follow a widget property | `count.set.value(chosen.get.selectedCount());` |
| Run a GUI command on click | `remove.set.onClick(chosen.act.remove());` |
| Run a backend operation on click | `start.set.onClick(charts.start);` |

Pass `charts.start` to defer execution until the click. Calling `charts.start()` runs it immediately. For GUI commands, `.act.remove()` creates the command and `.execute()` runs it immediately.

## Connect a backend service

Implement and test the service in the independent [backend](../backend/). Connect it in [gui_src/backend](backend/backend.hpp) through a `gui::Backend` integration. Add the integration to `showcase::Backend` as a public member by value so reflection can discover it. Configure handles in the [integration constructor](backend/backend.cpp) before registration.

Choose a [capability](../gui_engine/README.md#choose-a-backend-capability) by what the control needs.

| Intent | Handle |
| --- | --- |
| Call a function on demand | `BackendOperation<void>` for an action or `BackendOperation<T>` for a result |
| Follow a value maintained by the service | `BackendReading<T>` |
| Read and edit a service value | `BackendProperty<T>` |
| Receive notifications or sample batches | `BackendEvent<Args...>`, or `BackendEvent<>` without a payload |

Use the same operation for the button and its readout. Each click reads the current inputs, calls [Calculator::add](../backend/calculator.cpp) and publishes the result.

```cpp
add.set.onClick(backend.calculator.sum);
result.set.value(backend.calculator.sum);
```

For slow work, configure `meanSquare.set.asynchronous()` in the integration. Pass the handle to follow updates. Call `.get()` for a one-time snapshot.

Give a [rolling plot](../gui_engine/README.md#live-plots) an event carrying a vector of samples. Keep sample conversion in the integration. Connect running state and reset events when the screen needs playback controls.

```cpp
signal.set.data(charts.samples, showcase::toPoint);
signal.set.running(charts.running);
signal.set.resetOn(charts.cleared);
```

## Preserve saved projects

- Declare persistent values and lists in `SavedValues`. Register the group once with `app.saved<SavedValues>()`. In `app.savedValue(2.0)`, the number is a fallback. The engine restores a saved value after setup and before rendering.
- Use `app.savedList()` for local project lists. For [external catalogues and sequences](../gui_engine/README.md#updates-and-models), add a `gui::Models` group alongside the service integrations.
- Use `name.set.value(saved.name);` for shared edits. Use `name.set.defaultValue(saved.name);` for an independent draft and `save.set.onClick(app.act.assign(saved.name, name.get.value()));` to accept it.
- Use `gui::layout<T>(parent)` for persistent layouts. Keep parent relationships and member names stable. Map renamed members with `storedNames`. Navigate by handle and let the engine generate widget IDs.
- Keep record IDs stable and share typed fields across views. Verify changes with [isolated project tests](../gui_testing/).

Ask the user before changing or extending these practices.
