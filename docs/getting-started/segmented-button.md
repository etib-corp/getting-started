# SegmentedButton

A `SegmentedButton` is a row of joined toggle buttons that offers a small set
of options, typically two to five, of which the user picks one
(`SelectionMode::Single`) or several (`SelectionMode::Multi`). Use it in place
of a group of radio buttons or checkboxes when the options are short, belong
together and apply immediately, such as a period, an alignment or a layout.

It is not a navigation control: it selects a value in the current scene. For
moving between pages, use a `NavigationBar`, a `NavigationDrawer` or a scene
transition (`goToScene<...>()`), as the gallery does.

## Minimal example

```cpp
// src/scenes/widgets/SegmentedButtonExamplePage.cpp (excerpt)
using Segmented = entities::SegmentedButton;
auto row        = beginRow();
auto &registry  = getComponentRegistry();
Segmented::Builder builder(registry, *row);
auto period = builder.makeSegmentedButton(
    row, { "Day", "Week", "Month" }, Segmented::SelectionMode::Single,
    [](std::size_t index) {
        logger("Segment selected: " + std::to_string(index))();
    });
```

`makeSegmentedButton(parent, labels, selectionMode, onChange)` creates one
segment per label, attaches the row to `parent` and registers it. The builder
is back to its defaults afterwards, so the next call on the same builder
starts from scratch.

The builder takes the component registry and the entity registry of the
parent, and the same parent is the first argument of `makeSegmentedButton()`.
Here the parent is the row of the gallery page (`beginRow()`); in an
application scene it is usually the root column
(`entities::View::Builder::makeColorView()` with a `nullptr` parent).

No segment is selected at first. Each segment is a `Button` child with
`Button::Color::Segmented`, owned by the segmented button.

## Selection modes

`SelectionMode` is `entities::SegmentedButton::SelectionMode`, with two
values:

| Mode | A press on a segment | `onChange(index)` |
| --- | --- | --- |
| `Single` | Selects it and deselects the others. Pressing the selected segment keeps it selected. | The index of the pressed segment |
| `Multi` | Toggles that segment, and leaves the others as they are | The index of the pressed segment |

The index is the position of the segment in the label list, starting at 0,
so `: 0` means the first segment (`Day`, `Bold`, `Left`, `Grid`).

In both modes the handler runs after the selection was updated and only for a
user press: `select()`, `deselect()` and a selection restored from code never
call it.

- In `Single` mode the pressed segment is selected while the handler runs.
- In `Multi` mode the pressed segment has already been toggled, so
  `isSelected(index)` inside the handler returns the new state.

`isSelected(index)` and `getSelectedIndices()` read the selection at any
time; the indices are returned in ascending order, and there is at most one
in `Single` mode.

## Options

Every `with...` method returns the builder, so they chain, and
`registerEntity(parent)` builds the widget from them. `makeSegmentedButton()`
is the shortcut that sets the labels, the mode and the handler, then calls
`registerEntity()`.

| Call | Effect | Default |
| --- | --- | --- |
| `withLabels(labels)` | One enabled, icon-less segment per label | empty |
| `withSegments(segments)` | One segment per `Segment { label, icon, disabled, accessibilityLabel }`; wins over `withLabels()` | empty |
| `withSelectionMode(mode)` | `Single` or `Multi` | `Single` |
| `withOnChange(handler)` | Handler called with the pressed index | none |

A segment described with `withSegments()` can carry:

- an icon, drawn before the label while the segment is not selected;
- `disabled`, which disables it from the start;
- an accessibility label, announced instead of the visible one.

The segments are fixed at creation: there is no way to add or remove one
afterwards, and the layout system rewrites the row's children each frame, so
do not add children to a `SegmentedButton`.

## Disabled segments and width

`setSegmentDisabled(index, disabled)` is a method of the widget, not of the
builder, so call it on the result of `makeSegmentedButton()` (or use
`disabled` in a `Segment`). A disabled segment ignores presses and keeps its
current selection; an index out of range does nothing. The call restyles the
segment at once.

Every segment takes the width of the widest one, and never less than
`MinSegmentWidth`, which is **76 dp** (the minimum in Material's
segmented-button specification). A short label next to a long one therefore
fills the same width, and the widths are recomputed every frame. Only the
outer corners of the row are rounded, so the segments read as one control,
and a selected segment shows the `check` glyph in place of its own icon.

## In-app example

- Scene: `SegmentedButtonExamplePage` in
  `src/scenes/widgets/SegmentedButtonExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Buttons** ->
  **SegmentedButton page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=segmented-button ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/SegmentedButtonExamplePage.cpp
void SegmentedButtonExamplePage::onEnter(void)
{
    using Segmented = entities::SegmentedButton;
    auto &registry    = getComponentRegistry();

    beginPage("SegmentedButton");

    // Single selection: a small set of periods, one at a time.
    {
        auto row = beginRow();
        Segmented::Builder builder(registry, *row);
        Entities widgets;
        widgets.push_back(builder.makeSegmentedButton(
            row, { "Day", "Week", "Month" },
            Segmented::SelectionMode::Single, [](std::size_t index) {
                logger("Segment selected: " + std::to_string(index))();
            }));
        endRow(row, "Single", widgets);
    }

    // Multi selection: each segment toggles on its own, and the third
    // one ignores input.
    {
        auto row = beginRow();
        Segmented::Builder builder(registry, *row);
        Entities widgets;
        auto multi = builder.makeSegmentedButton(
            row, { "Bold", "Italic", "Underline" },
            Segmented::SelectionMode::Multi, [](std::size_t index) {
                logger("Segment toggled: " + std::to_string(index))();
            });
        multi->setSegmentDisabled(2, true);
        widgets.push_back(multi);
        endRow(row, "Multi", widgets);
    }

    // The with... options: the labels, the mode and the handler are
    // given to the builder, then registerEntity() attaches the widget.
    {
        auto row = beginRow();
        Segmented::Builder builder(registry, *row);
        auto widget =
            builder.withLabels({ "Left", "Center", "Right" })
                .withSelectionMode(Segmented::SelectionMode::Single)
                .withOnChange([](std::size_t index) {
                    logger("Alignment selected: "
                           + std::to_string(index))();
                })
                .registerEntity(row);
        endRow(row, "withLabels", { widget });
    }

    // One configuration per segment: an icon, a disabled segment and the
    // accessibility label.
    {
        auto row = beginRow();
        Segmented::Builder builder(registry, *row);
        const std::vector<Segmented::Segment> segments {
            { "Grid", "grid_view", false, "Grid layout" },
            { "List", "view_list", false, "List layout" },
            { "Map", "map", true, "Map layout" },
        };
        auto widget =
            builder.withSegments(segments)
                .withSelectionMode(Segmented::SelectionMode::Single)
                .withOnChange([](std::size_t index) {
                    logger("Layout selected: " + std::to_string(index))();
                })
                .registerEntity(row);
        endRow(row, "withSegments", { widget });
    }

    endPageWithBack("Buttons page", [this]() {
        goToScene<gallery::ButtonsPage>();
    });
}
```

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Day`, `Week` or `Month` | `[gallery] Segment selected: 0`, `: 1` or `: 2` | The pressed segment is filled and shows `check`; the previous one loses both. Pressing the selected segment prints again and changes nothing. |
| `Bold` or `Italic` | `[gallery] Segment toggled: 0` or `: 1` | That segment toggles, so pressing it again clears it; the other keeps its state, and both can be selected at once. |
| `Underline` | nothing | It is the disabled segment (`setSegmentDisabled(2, true)`): it ignores the press, so a tap cannot select it. |
| `Left`, `Center` or `Right` | `[gallery] Alignment selected: 0`, `: 1` or `: 2` | Single selection built with `withLabels()`, `withSelectionMode()` and `withOnChange()`. |
| `Grid` or `List` | `[gallery] Layout selected: 0` or `: 1` | Single selection built with `withSegments()`; the selected segment replaces its icon (`grid_view`, `view_list`) with `check`. |
| `Map` | nothing | The third segment of `withSegments()` is created disabled. |
| `Buttons page` | nothing | Returns to the family page; `Home` on that page returns to the start-up scene. |

The widths show `MinSegmentWidth`: the segments of a row are as wide as the
widest one, and the short labels of the second row are as wide as
`Underline`.

## See also

- [guillaume `segmented_button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/segmented_button.hpp):
  the widget and its builder.
- [guillaume `components/segmented_button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/segmented_button.hpp):
  `SelectionMode`, `Segment` and `MinSegmentWidth`.
- [guillaume `systems/segmented_button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/segmented_button.hpp):
  the equal widths, the `check` glyph and the joined corners.
- Family page: [`ButtonsPage`](../../src/scenes/gallery/ButtonsPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
