# GUI source best practices

The screen declares **what to display**. Bindings connect it to application behavior. The backend owns the data and calculations. The engine provides reusable interactions.

## Where code belongs

| Location | Responsibility |
| --- | --- |
| [Screen declaration](showcase.cpp) | Workflows, dialogs, explicit layout, controls, captions, visual role choices and connections. |
| [Bindings](bindings/) | Adapt backend data to GUI values, records and series. Expose application callbacks and availability conditions. |
| [Styling](styling/) | Colors, dimensions, typography and interaction settings. |
| [Backend](../backend/) | Calculations, business rules and sample data independent of GUI types. |
| [Engine](../gui_engine/BEST_PRACTICES.md) | Common behavior such as editing, list transfer, navigation, validation and cancellation. |

## Writing a screen

- Use short functions solely to group declarations. Keep custom types, callback bodies, Qt code and business logic out of the screen file.
- Declare each element separately. Configure it through `.set`, read properties through `.get` and use `.act` for GUI commands. Keep application callbacks and data on `bind`.
- Connect commands directly. For example, `remove.set.onClick(list.act.remove())` enables the button when the list has a selection and removes those rows on click. Use `calculate.set.onClick(bind.add())` for a backend calculation.
- Call `.execute()` only to run a command immediately, for example `field.act.focus().execute()` inside a callback.
- Let the engine generate widget IDs. Keep workflow routes, layout keys, saved value keys and record IDs stable.

## Writing bindings

- Initialize shared values and models once per application. Capture handles by value and read their current values when an action runs.
- Translate application data and invoke backend operations. Keep rendering, style choices and reusable widget behavior out of bindings.
- If the same interaction would help another app, check the engine API first. Add the missing reusable capability there.

## Review a change

1. Can you understand the screen by reading the declarations alone?
2. Can you follow an application action from its control through a binding to the backend?
3. Do [application tests](../gui_testing/) cover the mapping and saved data with isolated settings, leaving generic behavior to engine tests?

Ask the user before changing or extending these practices.
