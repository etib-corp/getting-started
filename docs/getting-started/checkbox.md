# Checkbox

A `Checkbox` is a box the user checks, unchecks or leaves indeterminate, with
an optional label next to it. It holds an independent choice: several
checkboxes of a page can be on at once, and none of them is required. Use a
`Checkbox` for lists of options and for a single consent; use a `RadioGroup`
when exactly one option applies, and a `Switch` for a setting that takes
effect at once.

## Minimal example

```cpp
// src/scenes/widgets/CheckboxExamplePage.cpp (excerpt)
using Checkbox = entities::Checkbox;
auto &registry = getComponentRegistry();
Checkbox::Builder builder(registry, *row);
auto checked =
    builder.makeCheckbox(row, Checkbox::State::Checked,
                         Checkbox::Variant::Enabled, "Checked");
checked->setOnValueChange([](Checkbox::State state) {
    gallery::logger("Checkbox state: "
                    + std::to_string(static_cast<int>(state)))();
});
```

`makeCheckbox(parent, state, variant, label)` creates the box, its check glyph
and, when the label is not empty, its label child; it then attaches the
checkbox to `parent` and registers it. The checkbox owns those children, so do
not add children to it.

The builder takes the component registry and the entity registry of the
parent, and the same parent is the first argument of `makeCheckbox()`. In the
scene the parent is a row of the page (`beginRow()`); in an application scene
it is the view the checkbox belongs to. The builder is back to its defaults
after each call, so one builder can create several checkboxes in a row.

## States

`State` is `entities::Checkbox::State`:

| State | The box | A press on it |
| --- | --- | --- |
| `Unchecked` | transparent, with a 2 dp outline | becomes `Checked` |
| `Checked` | filled, with a `check` glyph | becomes `Unchecked` |
| `Indeterminate` | filled, with a 2 dp horizontal dash | becomes `Checked` |

`Indeterminate` is a state, not a third variant: a checkbox with a variant
still holds one of these three states. A press never produces it: an
indeterminate box that the user presses becomes checked. Set it when the box
is created (`withState()` or `makeCheckbox()`), or from code with
`Checkbox::setState()`; that call restyles at once and leaves the
value-change handler alone.

The box is an 18 dp square, with a 2 dp corner radius, that answers input on a
centred 40 dp `TouchTarget`. The label follows the touch target after a 4 dp
`LabelGap`.

## Variants

`Variant` is `entities::Checkbox::Variant`:

| Variant | What changes | Input |
| --- | --- | --- |
| `Enabled` | the regular look, from the active theme | toggles |
| `Error` | the box and the label use the error color | toggles |
| `Disabled` | the box and the label use the disabled color | ignored |

`Error` changes the colors only, so it still toggles and still calls the
value-change handler. `Disabled` ignores presses, shows no hover or press
tint, and is the only variant that cannot be toggled by the user.

## The value-change handler

`setOnValueChange(handler)` stores a function that receives the new `State`.
A user press calls it after the box has been redrawn, so `getState()` and
`isChecked()` already return the new value inside the handler.
`Checkbox::toggle()` calls it too. `setState()` does not: a change made from
code never runs the handler.

The handler runs on the frame's thread, inside the scene: keep it short.

## Builder options

Every `with...` method returns the builder, so they chain, and
`registerEntity(parent)` builds and attaches the box.

| Call | Effect | Default |
| --- | --- | --- |
| `withState(state)` | the state the box starts in | `Unchecked` |
| `withVariant(variant)` | `Enabled`, `Disabled` or `Error` | `Enabled` |
| `withLabel(label)` | the text to the right of the box, also its accessibility label; empty builds no label child | empty |
| `withPose(pose)` | the `Transform` of the box | a default pose |

`makeCheckbox()` is the shortcut that sets the state, the variant and the
label, then calls `registerEntity()`; a pose set with `withPose()` before the
call also applies.

The rows of a page are laid out every frame, and the layout system writes the
position of each child, so inside a row the position given to `withPose()` is
replaced. Use it where the checkbox is placed and moved by hand, outside a
container that arranges its children.

## In-app example

- Scene: `CheckboxExamplePage` in
  `src/scenes/widgets/CheckboxExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Selection** ->
  **Checkbox page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=checkbox ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/CheckboxExamplePage.cpp
void CheckboxExamplePage::onEnter(void)
{
    using Checkbox = entities::Checkbox;
    auto &registry = getComponentRegistry();

    beginPage("Checkbox");

    // The three states. Each box prints the state it is toggled to.
    {
        auto row = beginRow();
        Checkbox::Builder builder(registry, *row);
        gallery::Entities widgets;
        auto onChange = [](Checkbox::State state) {
            gallery::logger("Checkbox state: "
                            + std::to_string(static_cast<int>(state)))();
        };
        auto unchecked =
            builder.makeCheckbox(row, Checkbox::State::Unchecked,
                                 Checkbox::Variant::Enabled, "Unchecked");
        unchecked->setOnValueChange(onChange);
        auto checked =
            builder.makeCheckbox(row, Checkbox::State::Checked,
                                 Checkbox::Variant::Enabled, "Checked");
        checked->setOnValueChange(onChange);
        auto mixed = builder.makeCheckbox(
            row, Checkbox::State::Indeterminate, Checkbox::Variant::Enabled,
            "Indeterminate");
        mixed->setOnValueChange(onChange);
        widgets.push_back(unchecked);
        widgets.push_back(checked);
        widgets.push_back(mixed);
        endRow(row, "State", widgets);
    }

    // The Error and Disabled variants. Error still toggles and prints
    // nothing; Disabled ignores the press.
    {
        auto row = beginRow();
        Checkbox::Builder builder(registry, *row);
        gallery::Entities widgets;
        widgets.push_back(
            builder.makeCheckbox(row, Checkbox::State::Checked,
                                 Checkbox::Variant::Error, "Error"));
        widgets.push_back(
            builder.makeCheckbox(row, Checkbox::State::Checked,
                                 Checkbox::Variant::Disabled, "Disabled"));
        endRow(row, "Variant", widgets);
    }

    // The with... options: state, variant and label, then
    // registerEntity() attaches the box to the row.
    {
        auto row = beginRow();
        Checkbox::Builder builder(registry, *row);
        auto widget = builder.withState(Checkbox::State::Checked)
                          .withVariant(Checkbox::Variant::Enabled)
                          .withLabel("Accept the terms")
                          .registerEntity(row);
        widget->setOnValueChange([](Checkbox::State state) {
            gallery::logger("Terms: "
                            + std::to_string(static_cast<int>(state)))();
        });
        endRow(row, "withState", { widget });
    }

    endPageWithBack("Selection page", [this]() {
        goToScene<gallery::SelectionPage>();
    });
}
```

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Unchecked` | `[gallery] Checkbox state: 1` | The box becomes checked: filled, with the `check` glyph. Clicking it again prints `: 0` and clears it. |
| `Checked` | `[gallery] Checkbox state: 0` | The box becomes unchecked: transparent, with an outline. |
| `Indeterminate` | `[gallery] Checkbox state: 1` | The dash is replaced by the check glyph. The box cannot be returned to `Indeterminate` by a press. |
| `Error` | nothing | The box toggles, drawn in the error color. The scene sets no handler on it. |
| `Disabled` | nothing | The press is ignored and the box does not change. |
| `Accept the terms` | `[gallery] Terms: 0` or `: 1` | Built with `withState()`, `withVariant()` and `withLabel()` instead of `makeCheckbox()`. |
| `Selection page` | nothing | Returns to the family page; `Home` on that page returns to the start-up scene. |

## See also

- [guillaume `checkbox.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/checkbox.hpp):
  the widget and its builder.
- [guillaume `components/checkbox.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/checkbox.hpp):
  `State`, `Variant`, `TouchTarget` and `LabelGap`.
- [guillaume `systems/checkbox.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/checkbox.hpp):
  the drawn states, the toggle and the label placement.
- Family page: [`SelectionPage`](../../src/scenes/gallery/SelectionPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
