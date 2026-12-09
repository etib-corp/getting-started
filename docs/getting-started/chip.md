# Chip

A `Chip` is a compact, 32 dp high pill with a label and optional icons. It is
a small action or a token: something the user presses, filters with, removes
or accepts without leaving the page. The variant says which of those it is:
`Assist` for an action, `Filter` for a toggle, `Input` for a value already
entered and `Suggestion` for a proposal. When the action is the main one on a
page, use a `Button`; a chip is meant to sit next to content.

## Minimal example

```cpp
// src/scenes/widgets/ChipExamplePage.cpp (excerpt)
auto press = [](Chip *chip, const std::string &name) {
    return [chip, name]() {
        gallery::logger(
            name + " chip: "
            + (chip->isSelected() ? "selected" : "unselected"))();
    };
};
auto filter = builder.makeChip(row, Chip::Variant::Filter, "Filter", "",
                               false);
filter->setOnPress(press(filter.get(), "Filter"));
```

`makeChip(parent, variant, label, iconGlyph, selected)` builds the pill, its
icon and label children, attaches it to `parent` and registers it. The chip
owns those children, so do not add children to it. The builder takes the
component registry and the entity registry of the parent, and the same parent
is the first argument of `makeChip()`. In the scene the parent is a row of the
page (`beginRow()`); in an application scene it is the view the chip belongs
to. The builder is back to its defaults after each call, so one builder can
create several chips in a row.

## Variants

`Variant` is `entities::Chip::Variant`:

| Variant | Children | A press | Use it for |
| --- | --- | --- | --- |
| `Assist` | a leading icon and the label; `event` when no glyph is given | calls the press handler, selection unchanged | an action offered next to content, such as "Add to calendar" |
| `Filter` | the label, an optional leading icon, and a `check` icon while selected | toggles `selected`, then calls the press handler | turning a filter on and off |
| `Input` | the label, an optional leading icon, and a trailing `close` icon | the body calls the press handler; the close icon calls the close handler | a value already entered, such as an e-mail address |
| `Suggestion` | the label and an optional leading icon | calls the press handler, selection unchanged | proposing a query or a filter before the user types it |

An empty `iconGlyph` means no leading icon, except on an `Assist` chip, which
then shows its default `event` glyph. While a `Filter` chip is selected, the
check icon takes the place of the leading icon in the layout; when it is
deselected the leading icon comes back.

## `makeChip()` arguments

| Argument | Type | Meaning |
| --- | --- | --- |
| `parent` | `std::shared_ptr<ecs::Entity>` | The entity the chip is attached to; the chip owns its icon and label children. |
| `variant` | `Chip::Variant` | `Assist`, `Filter`, `Input` or `Suggestion`. |
| `label` | `std::string` | The text of the pill, also used as its accessibility label. |
| `iconGlyph` | `std::string` | The leading glyph name; empty for none (with the `Assist` fallback above). |
| `selected` | `bool` | The selected state the chip starts in. |

## Selection

A `Filter` chip is the variant that uses the selected state: a press toggles
it before the press handler runs, so `isSelected()` already returns the new
value inside the handler. The other variants keep the selection they were
built with, and a press never selects them.

`setSelected(bool)` changes the flag from code, on any variant and also on a
disabled chip. It restyles at once and does **not** call the press handler.
That is how a scene restores filters saved in an earlier session: build the
chip unselected, then select it, as the `Restored` row of the example does.

`setOnPress(handler)` stores the body handler. `setOnClose(handler)` stores
the close handler of an `Input` chip; setting it on another variant adds no
close icon, because only an `Input` chip has one. Closing does not remove the
chip: the handler decides what closing means.

The other setters also restyle at once: `setVariant()`, `setLabel()`,
`setMode()`, `setDisabled()`, `setCompact()` and `setElevated()`. A disabled
chip ignores the press and the close icon and is drawn with the disabled
colors.

## Mode

`Mode` is `entities::Chip::Mode`:

| Mode | Unselected | Selected |
| --- | --- | --- |
| `Flat` (the default) | filled with the secondary container color | filled the same way, with the check when the variant is `Filter` |
| `Outlined` | transparent, with a 1 dp outline | filled like a flat chip |

`setMode(Chip::Mode::Outlined)` changes it at once; the `Mode` row of the
example shows an unselected and a selected outlined chip next to a flat one.

## Builder options

Every `with...` method returns the builder, so they chain, and
`registerEntity(parent)` builds and attaches the chip.

| Call | Effect | Default |
| --- | --- | --- |
| `withVariant(variant)` | `Assist`, `Filter`, `Input` or `Suggestion` | `Assist` |
| `withLabel(label)` | the label text, also its accessibility label | empty |
| `withIcon(iconGlyph)` | the leading glyph name | empty |
| `withSelected(selected)` | the selected state the chip starts in | `false` |
| `withPose(pose)` | the `Transform` of the pill | a default pose |

`makeChip()` is the shortcut that sets the variant, the label, the glyph and
the selected state, then calls `registerEntity()`; a pose set with
`withPose()` before the call also applies.

The rows of a page are laid out every frame, and the layout system writes the
position of each child, so inside a row the position given to `withPose()` is
replaced. Use it where the chip is placed and moved by hand, outside a
container that arranges its children.

## In-app example

- Scene: `ChipExamplePage` in `src/scenes/widgets/ChipExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Selection** -> **Chip page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=chip ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/ChipExamplePage.cpp
void ChipExamplePage::onEnter(void)
{
    using Chip = entities::Chip;
    auto &registry = getComponentRegistry();

    // A press on a Filter chip toggles its selection before the handler
    // runs; the other variants keep the selection they were built with.
    auto press = [](Chip *chip, const std::string &name) {
        return [chip, name]() {
            gallery::logger(
                name + " chip: "
                + (chip->isSelected() ? "selected" : "unselected"))();
        };
    };

    beginPage("Chip");

    // The four variants, unselected. The Assist chip falls back to the
    // "event" glyph, the Filter chip shows its check when selected, the
    // Input chip has a leading "mail" icon and a trailing close icon, and
    // the Suggestion chip has a leading "search" icon.
    {
        auto row = beginRow();
        Chip::Builder builder(registry, *row);
        gallery::Entities widgets;

        auto assist = builder.makeChip(row, Chip::Variant::Assist, "Assist",
                                       "event", false);
        assist->setOnPress(press(assist.get(), "Assist"));
        widgets.push_back(assist);

        auto filter = builder.makeChip(row, Chip::Variant::Filter, "Filter",
                                       "", false);
        filter->setOnPress(press(filter.get(), "Filter"));
        widgets.push_back(filter);

        auto input = builder.makeChip(row, Chip::Variant::Input, "Input",
                                      "mail", false);
        input->setOnPress(press(input.get(), "Input"));
        input->setOnClose(gallery::logger("Input chip closed"));
        widgets.push_back(input);

        auto suggestion = builder.makeChip(row, Chip::Variant::Suggestion,
                                           "Suggestion", "search", false);
        suggestion->setOnPress(press(suggestion.get(), "Suggestion"));
        widgets.push_back(suggestion);

        endRow(row, "Variant", widgets);
    }

    // The same four variants, built selected: the "selected" argument of
    // makeChip().
    {
        auto row = beginRow();
        Chip::Builder builder(registry, *row);
        gallery::Entities widgets;

        auto assist = builder.makeChip(row, Chip::Variant::Assist, "Assist",
                                       "event", true);
        assist->setOnPress(press(assist.get(), "Assist"));
        widgets.push_back(assist);

        auto filter = builder.makeChip(row, Chip::Variant::Filter, "Filter",
                                       "", true);
        filter->setOnPress(press(filter.get(), "Filter"));
        widgets.push_back(filter);

        auto input = builder.makeChip(row, Chip::Variant::Input, "Input",
                                      "mail", true);
        input->setOnPress(press(input.get(), "Input"));
        input->setOnClose(gallery::logger("Input chip closed"));
        widgets.push_back(input);

        auto suggestion = builder.makeChip(row, Chip::Variant::Suggestion,
                                           "Suggestion", "search", true);
        suggestion->setOnPress(press(suggestion.get(), "Suggestion"));
        widgets.push_back(suggestion);

        endRow(row, "Selected", widgets);
    }

    // Flat (the default) and Outlined, the latter unselected and selected:
    // an unselected Outlined chip is transparent with an outline.
    {
        auto row = beginRow();
        Chip::Builder builder(registry, *row);
        gallery::Entities widgets;

        auto flat =
            builder.makeChip(row, Chip::Variant::Filter, "Flat", "", false);
        flat->setOnPress(press(flat.get(), "Flat"));
        widgets.push_back(flat);

        auto outlined = builder.makeChip(row, Chip::Variant::Filter,
                                         "Outlined", "", false);
        outlined->setMode(Chip::Mode::Outlined);
        outlined->setOnPress(press(outlined.get(), "Outlined"));
        widgets.push_back(outlined);

        auto outlinedSelected = builder.makeChip(
            row, Chip::Variant::Filter, "Outlined selected", "", true);
        outlinedSelected->setMode(Chip::Mode::Outlined);
        outlinedSelected->setOnPress(
            press(outlinedSelected.get(), "Outlined selected"));
        widgets.push_back(outlinedSelected);

        endRow(row, "Mode", widgets);
    }

    // setSelected() selects from code without calling the press handler,
    // which is how a scene restores saved filters.
    {
        auto row = beginRow();
        Chip::Builder builder(registry, *row);
        gallery::Entities widgets;

        auto restored = builder.makeChip(row, Chip::Variant::Filter,
                                         "Restored", "", false);
        restored->setSelected(true);
        restored->setOnPress(press(restored.get(), "Restored"));
        widgets.push_back(restored);

        endRow(row, "setSelected", widgets);
    }

    // The with... options set the same fields, then registerEntity()
    // attaches the chip to the row.
    {
        auto row = beginRow();
        Chip::Builder builder(registry, *row);
        auto widget = builder.withVariant(Chip::Variant::Filter)
                          .withLabel("With options")
                          .withIcon("favorite")
                          .withSelected(true)
                          .registerEntity(row);
        widget->setOnPress(press(widget.get(), "With options"));
        endRow(row, "withVariant", { widget });
    }

    endPageWithBack("Selection page", [this]() {
        goToScene<gallery::SelectionPage>();
    });
}
```

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Assist` (Variant row) | `[gallery] Assist chip: unselected` | Nothing changes: a press never selects an `Assist` chip. |
| `Filter` (Variant row) | `[gallery] Filter chip: selected`, then `unselected` | The check icon appears while selected; the flat fill stays the same. |
| `Input` body (Variant row) | `[gallery] Input chip: unselected` | Nothing changes: only a `Filter` chip toggles on a press. |
| `Input` close icon | `[gallery] Input chip closed` | The chip stays; the handler only prints. |
| `Suggestion` (Variant row) | `[gallery] Suggestion chip: unselected` | Nothing changes. |
| `Assist`, `Input` or `Suggestion` (Selected row) | `[gallery] Assist chip: selected`, and likewise for the other two | Built selected; their leading icon uses the content color instead of `Primary`. |
| `Filter` (Selected row) | `[gallery] Filter chip: unselected`, then `selected` | Starts with the check; a press clears it. |
| `Flat` | `[gallery] Flat chip: unselected`, then `selected` | Tonal fill, no outline; the check toggles. |
| `Outlined` | `[gallery] Outlined chip: unselected`, then `selected` | Transparent with an outline, then filled when selected. |
| `Outlined selected` | `[gallery] Outlined selected chip: unselected` | Starts selected and filled; a press empties it and draws the outline. |
| `Restored` | `[gallery] Restored chip: unselected` on the first press | Built unselected, then selected with `setSelected(true)`: it starts with the check. |
| `With options` | `[gallery] With options chip: unselected` on the first press | Built with the `with...` chain; starts selected with the check, and a press swaps the check for the `favorite` icon. |
| `Selection page` | nothing | Returns to the family page; `Home` on that page returns to the start-up scene. |

## See also

- [guillaume `chip.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/chip.hpp):
  the widget and its builder.
- [guillaume `components/chip.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/chip.hpp):
  `Variant`, `Mode`, the glyph names and the padding.
- [guillaume `systems/chip.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/chip.hpp):
  the press, selection, coloring and layout rules.
- Family page: [`SelectionPage`](../../src/scenes/gallery/SelectionPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
