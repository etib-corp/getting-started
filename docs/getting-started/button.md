# Button

A `Button` is a Material 3 common button: a clickable container with a text
label and an optional icon, in one of six color styles. It is the widget for
an action a person triggers by name; when the action has no room for a label,
[`IconButton`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/icon_button.hpp)
shows an icon alone.

`Button` is not `IconButton`: the two are separate entities with separate
builders. The icon-and-label button is `makeIconButton()` on the `Button`
builder — an icon added to a `Button`, not an `IconButton`. The `Button` and
the icon-only `IconButton` share their state through
[`button_base.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/button_base.hpp).

## Minimal example

`Button::Builder` takes the component registry and the entity the button
becomes a child of; `makeButton()` registers the button in that entity's
registry, then resets the builder for the next call:

```cpp
// src/scenes/widgets/ButtonExamplePage.cpp (excerpt)
auto row       = beginRow();
auto &registry = getComponentRegistry();
Button::Builder builder(registry, *row);
auto smallest = builder.makeButton(
    row, "Smallest", logger("Smallest button clicked"), Button::Color::Text,
    Button::Shape::Round, Button::Size::ExtraSmall, false);
```

The arguments after the click handler are the color style, the corner shape,
the size step and the morph flag:

```cpp
makeButton(parent, label, onClick, color, shape, size, morph)
makeIconButton(parent, label, icon, glyphStyle, onClick, color, shape, size,
               morph)
```

`makeIconButton()` takes the label before the icon; it puts the icon before
the label, or after it when `withTrailingIcon(true)` was set first. An option
that must apply to the call — `withDisabled(true)`, `withIcon(...)`,
`withToggle(true)` — goes on the builder first:

```cpp
auto disabled = builder.withDisabled(true).makeButton(
    row, "Disabled", []() { /* never called while disabled */ },
    Button::Color::Filled, Button::Shape::Round, Button::Size::Small, false);
```

The button owns its icon and label children: they are registered in its own
entity registry.

### Color, shape and size

`Button::Color` has six styles. They change the container, the content and the
outline, nothing else:

| Color | Container |
| --- | --- |
| `Elevated` | Filled with `SurfaceContainerLow`, at elevation level 1 (level 2 on hover) |
| `Filled` | Filled with `Primary` |
| `Tonal` | Filled with `SecondaryContainer` |
| `Outlined` | Transparent, with an outline |
| `Text` | Transparent, no outline |
| `Segmented` | Outlined, and filled with `SecondaryContainer` while selected: the style of one segment, which is what `SegmentedButton` sets on its children |

`Button::Shape` has two values: `Round` (fully rounded ends) and `Square` (the
rounded rectangle of the size step). `Button::Size` has five:
`ExtraSmall`, `Small`, `Medium`, `Large` and `ExtraLarge`. The size step sets
the padding, the icon size, the gap between the icon and the label and the
corner radius; the label always uses the label-large type role.

### Options

Every `with...` method returns the builder, so they chain. An option applies
to the next `makeButton()` or `makeIconButton()` call, which resets it:

| Option | Effect | Default |
| --- | --- | --- |
| `withIcon(name)` | Glyph shown next to the label | none |
| `withIconStyle(style)` | Glyph style, such as `Glyph::Style::Outlined` | `Outlined` |
| `withLabel(text)` | Label text, for the `registerEntity()` path | empty |
| `withOnClick(handler)` | Handler called on a user click | none |
| `withToggle(isToggle)` | Each click flips the selected state | `false` |
| `withMorph(isMorph)` | A selected toggle swaps `Round` and `Square` | `false` |
| `withDisabled(isDisabled)` | The button ignores input | `false` |
| `withTrailingIcon(isTrailing)` | Icon after the label instead of before | `false` |
| `withAccessibilityLabel(text)` | Label read by assistive technology | the label text |
| `withColorStyle`, `withShape`, `withSize` | Same as the `makeButton()` arguments | `Text`, `Round`, `Small` |

### Behavior

- The size is computed from the content and its `Bound` is rewritten every
  frame, so a size set by hand on the `Bound` is overwritten.
- `setSelected()` does not call the click handler; only a user click does.
  For a toggle, `isSelected()` already returns the new state when the handler
  runs.

## In-app example

- Scene: `ButtonExamplePage` in
  `src/scenes/widgets/ButtonExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Buttons** -> **Button page**.
- By name: `GETTING_STARTED_WIDGET=button ./build/bin/getting_started`, or
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=button
  ./build/bin/getting_started` to close the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/ButtonExamplePage.cpp
void ButtonExamplePage::onEnter(void)
{
    using Button   = entities::Button;
    auto &registry = getComponentRegistry();

    beginPage("Button");

    // The smallest button: a label, a color, a shape, a size and the
    // handler called on a user click.
    {
        auto row = beginRow();
        Button::Builder builder(registry, *row);
        Entities widgets;
        widgets.push_back(builder.makeButton(
            row, "Smallest", logger("Smallest button clicked"),
            Button::Color::Text, Button::Shape::Round,
            Button::Size::ExtraSmall, false));
        endRow(row, "Smallest", widgets);
    }

    // One button per color style: only the container, the content and
    // the outline change.
    {
        auto row = beginRow();
        Button::Builder builder(registry, *row);
        Entities widgets;
        const std::vector<std::pair<std::string, Button::Color>> styles {
            { "Elevated", Button::Color::Elevated },
            { "Filled", Button::Color::Filled },
            { "Tonal", Button::Color::Tonal },
            { "Outlined", Button::Color::Outlined },
            { "Text", Button::Color::Text },
            { "Segmented", Button::Color::Segmented },
        };
        for (const auto &[label, style]: styles) {
            widgets.push_back(builder.makeButton(
                row, label, logger(label + " button clicked"), style,
                Button::Shape::Round, Button::Size::Small, false));
        }
        endRow(row, "Color", widgets);
    }

    // A disabled button ignores input: its handler prints a bug line, so
    // a click that prints it would be a bug.
    {
        auto row = beginRow();
        Button::Builder builder(registry, *row);
        Entities widgets;
        widgets.push_back(builder.withDisabled(true).makeButton(
            row, "Disabled", logger("BUG: a disabled button was clicked"),
            Button::Color::Filled, Button::Shape::Round,
            Button::Size::Small, false));
        endRow(row, "Disabled", widgets);
    }

    // An icon and a label: the icon leads the label, and
    // withTrailingIcon() places it after.
    {
        auto row = beginRow();
        Button::Builder builder(registry, *row);
        Entities widgets;
        widgets.push_back(builder.makeIconButton(
            row, "Leading", "add",
            guillaume::components::Glyph::Style::Outlined,
            logger("Icon + label button clicked"), Button::Color::Filled,
            Button::Shape::Square, Button::Size::Small, false));
        widgets.push_back(builder.withTrailingIcon(true).makeIconButton(
            row, "Trailing", "add",
            guillaume::components::Glyph::Style::Outlined,
            logger("Label + icon button clicked"), Button::Color::Tonal,
            Button::Shape::Round, Button::Size::Small, false));
        endRow(row, "Icon and label", widgets);
    }

    // A toggle: each user click flips the selection, morphs the shape and
    // calls the handler, which reads the new state.
    {
        auto row = beginRow();
        Button::Builder builder(registry, *row);
        Entities widgets;
        _toggle = builder.withToggle(true).withMorph(true).makeButton(
            row, "Toggle",
            [this]() {
                logger(_toggle->isSelected() ? "toggle: selected"
                                             : "toggle: unselected")();
            },
            Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
            false);
        widgets.push_back(_toggle);
        endRow(row, "Toggle", widgets);
    }

    endPageWithBack("Buttons", [this]() {
        goToScene<gallery::ButtonsPage>();
    });
}
```

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Smallest` (Text, Round, ExtraSmall) | `[gallery] Smallest button clicked` | nothing changes |
| `Elevated` … `Text` | `[gallery] Elevated button clicked` … `[gallery] Text button clicked` | nothing changes |
| `Segmented` | `[gallery] Segmented button clicked` | nothing changes; the style is filled only while selected |
| `Disabled` | nothing | nothing: the handler would print `[gallery] BUG: a disabled button was clicked` |
| Leading (`add` icon, label) | `[gallery] Icon + label button clicked` | nothing changes |
| Trailing (`add` icon after the label) | `[gallery] Label + icon button clicked` | nothing changes |
| `Toggle` | `[gallery] toggle: selected`, then `[gallery] toggle: unselected` | the button is filled while selected and swaps `Round` for `Square` (morph) |

`Buttons` returns to the family page and `Home` to the start-up scene; the two
transitions print nothing.

In the gallery the click handler is `gallery::logger()` from
`src/scenes/gallery/Page.cpp`. In an application scene it can be anything: the
start-up scene (`src/scenes/HomeScene.cpp`) only increments a counter in
`app::Context` (`++context().scripting.frame.clicks`), and `scripts/app.py`
reads that value in its next `on_update()` to rewrite the status line. No
scene calls the script directly: the click writes the shared state, the host
loop lets the script react.

## See also

- [guillaume `button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/button.hpp)
- [guillaume `button_base.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/button_base.hpp)
- [guillaume `common_button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/common_button.hpp)
- Family page: [`ButtonsPage`](../../src/scenes/gallery/ButtonsPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
