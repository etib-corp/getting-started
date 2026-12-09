# RadioButton

A `RadioButton` is one option of a mutually exclusive set: a ring, filled with
a dot while selected, and an optional label next to it. It is the widget for a
choice between a few named options.

A radio button on its own only ever selects itself. A press never clears
another radio button, so two radios of a scene can show their dot at the same
time. When the options share one value, use a
[`RadioGroup`](radio-group.md): it builds one radio per option and keeps at
most one selected. Use a `Checkbox` when several choices can be on at once,
and a `Switch` for a setting that takes effect at once.

## Minimal example

```cpp
// src/scenes/widgets/RadioButtonExamplePage.cpp (excerpt)
using Radio = entities::RadioButton;
auto &registry = getComponentRegistry();
Radio::Builder builder(registry, *row);
auto enabled =
    builder.makeRadioButton(row, Radio::Variant::Enabled, "Enabled");
enabled->setOnPress(gallery::logger("Radio pressed"));
```

`makeRadioButton(parent, variant, label)` creates the ring, its dot child and,
when the label is not empty, its label child; it then attaches the radio to
`parent` and registers it. The radio button owns those children, so do not add
children to it.

The builder takes the component registry and the entity registry of the
parent, and the same parent is the first argument of `makeRadioButton()`. In
the scene the parent is a row of the page (`beginRow()`); in an application
scene it is the view the radio belongs to. The builder is back to its defaults
after each call, so one builder can create several radios in a row.

The ring is a 20 dp circle that answers input on a centred 40 dp
`TouchTarget`. The dot drawn while selected is 10 dp, and the label follows
the touch target after a 4 dp `LabelGap`.

## Variants

`Variant` is `entities::RadioButton::Variant`:

| Variant | What changes | Input |
| --- | --- | --- |
| `Enabled` | the regular look, from the active theme | a press selects the radio and calls the handler |
| `Error` | the ring, the dot and the label use the error color | a press selects the radio and calls the handler |
| `Disabled` | the ring and the label use the disabled color | ignored: no selection, no handler, no hover or press tint |

`Error` changes the colors only, so it still selects and still calls the press
handler when one is set. `Disabled` is the only variant that refuses a user
press; `RadioButton::select()` still selects it from code.

## The press handler

`setOnPress(handler)` stores a function that is called after the press has
selected the radio. It runs on every press of an enabled radio, including a
press on a radio that is already selected, and `isSelected()` already returns
true inside it. Selecting from code with `RadioButton::select()` does not call
the handler, and a radio button inside a `RadioGroup` has its handler replaced
by the group's.

The handler runs on the frame's thread, inside the scene: keep it short.

## Builder options

Every `with...` method returns the builder, so they chain, and
`registerEntity(parent)` builds and attaches the radio.

| Call | Effect | Default |
| --- | --- | --- |
| `withVariant(variant)` | `Enabled`, `Disabled` or `Error` | `Enabled` |
| `withLabel(label)` | the text to the right of the ring, also its accessibility label; empty builds no label child | empty |
| `withPose(pose)` | the `Transform` of the ring | a default pose |

`makeRadioButton()` is the shortcut that sets the variant and the label, then
calls `registerEntity()`; a pose set with `withPose()` before the call also
applies.

The rows of a page are laid out every frame, and the layout system writes the
position of each child, so inside a row the position given to `withPose()` is
replaced. Use it where the radio is placed and moved by hand, outside a
container that arranges its children.

## In-app example

- Scene: `RadioButtonExamplePage` in
  `src/scenes/widgets/RadioButtonExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Selection** ->
  **RadioButton page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=radio-button ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/RadioButtonExamplePage.cpp
void RadioButtonExamplePage::onEnter(void)
{
    using Radio    = entities::RadioButton;
    auto &registry = getComponentRegistry();

    beginPage("RadioButton");

    // The three variants. Only the Enabled radio prints: Disabled ignores
    // the press, and the Error radio has no handler.
    {
        auto row = beginRow();
        Radio::Builder builder(registry, *row);
        gallery::Entities widgets;
        auto enabled = builder.makeRadioButton(row, Radio::Variant::Enabled,
                                               "Enabled");
        enabled->setOnPress(gallery::logger("Radio pressed"));
        widgets.push_back(enabled);
        widgets.push_back(
            builder.makeRadioButton(row, Radio::Variant::Error, "Error"));
        widgets.push_back(builder.makeRadioButton(
            row, Radio::Variant::Disabled, "Disabled"));
        endRow(row, "Variant", widgets);
    }

    // Two radios that are not in a group: a press selects its radio and
    // leaves the other one selected.
    {
        auto row = beginRow();
        Radio::Builder builder(registry, *row);
        gallery::Entities widgets;
        auto first = builder.makeRadioButton(row, Radio::Variant::Enabled,
                                             "Choice A");
        first->setOnPress(gallery::logger("Choice A pressed"));
        widgets.push_back(first);
        auto second = builder.makeRadioButton(row, Radio::Variant::Enabled,
                                              "Choice B");
        second->setOnPress(gallery::logger("Choice B pressed"));
        widgets.push_back(second);
        endRow(row, "Selection", widgets);
    }

    // The with... options: variant and label, then registerEntity()
    // attaches the radio to the row.
    {
        auto row = beginRow();
        Radio::Builder builder(registry, *row);
        auto widget = builder.withVariant(Radio::Variant::Enabled)
                          .withLabel("Standard delivery")
                          .registerEntity(row);
        widget->setOnPress(gallery::logger("Standard delivery pressed"));
        endRow(row, "withLabel", { widget });
    }

    endPageWithBack("Selection page", [this]() {
        goToScene<gallery::SelectionPage>();
    });
}
```

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Enabled` | `[gallery] Radio pressed` | The dot appears in the ring. Pressing it again keeps it selected and prints again. |
| `Error` | nothing | The dot appears, with the ring, the dot and the label in the error color. The scene sets no handler on it. |
| `Disabled` | nothing | The press is ignored: no dot, no tint, no handler. |
| `Choice A` | `[gallery] Choice A pressed` | A's dot appears. B keeps its dot if it was selected: the two are not a group. |
| `Choice B` | `[gallery] Choice B pressed` | B's dot appears, and A keeps its dot. |
| `Standard delivery` | `[gallery] Standard delivery pressed` | The dot appears. The radio is built with `withVariant()` and `withLabel()` instead of `makeRadioButton()`. |
| `Selection page` | nothing | Returns to the family page; `Home` on that page returns to the start-up scene. |

## See also

- [guillaume `radio_button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/radio_button.hpp):
  the widget and its builder.
- [guillaume `components/radio_button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/radio_button.hpp):
  `Variant`, `DotSize`, `TouchTarget` and `LabelGap`.
- [guillaume `systems/radio_button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/radio_button.hpp):
  the selection, the drawing and the label placement.
- [RadioGroup](radio-group.md): one value for a set of options.
- Family page: [`SelectionPage`](../../src/scenes/gallery/SelectionPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
